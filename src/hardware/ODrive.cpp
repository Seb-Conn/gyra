#include <Arduino.h>

#include "hardware/ODrive.h"

#include "ODriveCAN.h"
#include "constants/Constants.h"
#include "driver/twai.h"
#include "ODriveESP32TWAI.hpp"
#include "Updatable.h"

#define IS_ESP32_TWAI // ESP32 boards with built-in TWAI (CAN) interface. Directly uses the ESP-IDF TWAI driver.

#if CAN_HOWMANY > 0 || CANFD_HOWMANY > 0
#error "cannot guess hardware version"
#endif

void onHeartbeat(Heartbeat_msg_t& msg, void* user_data);
void onFeedback(Get_Encoder_Estimates_msg_t& msg, void* user_data);
void debugPositionSin(float dt);

ESP32TWAIIntf can_intf;

ODriveCAN odrv0(wrap_can_intf(can_intf), ODRIVE_AXIS0_CAN_ID); // Standard CAN message ID
ODriveCAN odrv1(wrap_can_intf(can_intf), ODRIVE_AXIS1_CAN_ID); // Standard CAN message ID
ODriveCAN* odrives[] = {&odrv0, &odrv1}; // Make sure all ODriveCAN instances are accounted for here

/* ESP32 boards with built-in TWAI (CAN) */

struct ODriveUserData {
  Heartbeat_msg_t last_heartbeat;
  bool received_heartbeat = false;
  Get_Encoder_Estimates_msg_t last_feedback;
  bool received_feedback = false;
};

// Keep some application-specific user data for every ODrive.
ODriveUserData odrv0_user_data;
ODriveUserData odrv1_user_data;

bool setupCan() {
    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(
        (gpio_num_t)TWAI_TX_PIN,
        (gpio_num_t)TWAI_RX_PIN,
        TWAI_MODE_NORMAL
    );

    twai_timing_config_t t_config;
    switch (CAN_BAUD_RATE) {
        case 1000000: t_config = TWAI_TIMING_CONFIG_1MBITS(); break;
        case 800000:  t_config = TWAI_TIMING_CONFIG_800KBITS(); break;
        case 500000:  t_config = TWAI_TIMING_CONFIG_500KBITS(); break;
        case 250000:  t_config = TWAI_TIMING_CONFIG_250KBITS(); break;
        case 125000:  t_config = TWAI_TIMING_CONFIG_125KBITS(); break;
        case 100000:  t_config = TWAI_TIMING_CONFIG_100KBITS(); break;
        case 50000:   t_config = TWAI_TIMING_CONFIG_50KBITS(); break;
        case 25000:   t_config = TWAI_TIMING_CONFIG_25KBITS(); break;
        default:      t_config = TWAI_TIMING_CONFIG_250KBITS(); break;
    }

    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    if (twai_driver_install(&g_config, &t_config, &f_config) != ESP_OK) {
        return false;
    }

    if (twai_start() != ESP_OK) {
        twai_driver_uninstall();
        return false;
    }

    return true;
}

void initODrive () {
    odrv0.onStatus(onHeartbeat, &odrv0_user_data);
    odrv0.onFeedback(onFeedback, &odrv0_user_data);
    odrv1.onStatus(onHeartbeat, &odrv1_user_data);
    odrv1.onFeedback(onFeedback, &odrv1_user_data);

    if (!setupCan()) {
        Serial.println("CAN failed to initialize: reset required");
        while (true); // spin indefinitely
    }

    Serial.println("Waiting for ODrive...");
    while (!odrv0_user_data.received_heartbeat) {
        pumpEvents(can_intf);
    }

    Serial.println("Found ODrive with CAN ID " + String(ODRIVE_AXIS0_CAN_ID));

      // request bus voltage and current (1sec timeout)
    Serial.println("attempting to read bus voltage and current");
    Get_Bus_Voltage_Current_msg_t vbus;
    if (!odrv0.request(vbus, 1000)) {
        Serial.println("vbus request failed!");
        while (true); // spin indefinitely
    }

    Serial.println("Bus Voltage: " + String(vbus.Bus_Voltage) + " V");
    Serial.println("Bus Current: " + String(vbus.Bus_Current) + " A");

    Serial.println("Enabling Closed-Loop Control on ODrive...");

    while (odrv0_user_data.last_heartbeat.Axis_State != ODriveAxisState::AXIS_STATE_CLOSED_LOOP_CONTROL && odrv1_user_data.last_heartbeat.Axis_State != ODriveAxisState::AXIS_STATE_CLOSED_LOOP_CONTROL) {
        odrv0.setState(ODriveAxisState::AXIS_STATE_CLOSED_LOOP_CONTROL);
        odrv1.setState(ODriveAxisState::AXIS_STATE_CLOSED_LOOP_CONTROL);
        pumpEvents(can_intf);

        // Pump events for 150ms. This delay is needed for two reasons;
        // 1. If there is an error condition, such as missing DC power, the ODrive might
        //    briefly attempt to enter CLOSED_LOOP_CONTROL state, so we can't rely
        //    on the first heartbeat response, so we want to receive at least two
        //    heartbeats (100ms default interval).
        // 2. If the bus is congested, the setState command won't get through
        //    immediately but can be delayed.
        for (int i = 0; i < 15; ++i) {
        delay(10);
            pumpEvents(can_intf);
        }
    }

    Serial.println("ODrive is now in CLOSED_LOOP_CONTROL mode");

    Updatable::registerFunction(debugPositionSin, 20);
}

// Called every time a Heartbeat message arrives from the ODrive
void onHeartbeat(Heartbeat_msg_t& msg, void* user_data) {
  ODriveUserData* odrv_user_data = static_cast<ODriveUserData*>(user_data);
  odrv_user_data->last_heartbeat = msg;
  odrv_user_data->received_heartbeat = true;
}

// Called every time a feedback message arrives from the ODrive
void onFeedback(Get_Encoder_Estimates_msg_t& msg, void* user_data) {
  ODriveUserData* odrv_user_data = static_cast<ODriveUserData*>(user_data);
  odrv_user_data->last_feedback = msg;
  odrv_user_data->received_feedback = true;
}

// Called for every message that arrives on the CAN bus
void onCanMessage(const CanMsg& msg) {
  for (auto odrive: odrives) {
    onReceive(msg, *odrive);
  }
}

void debugPositionSin(float dt) {
    pumpEvents(can_intf); // This is required on some platforms to handle incoming feedback CAN messages
                        // Note that on MCP2515-based platforms, this will delay for a fixed 10ms.
                        //
                        // This has been found to reduce the number of dropped messages, however it can be removed
                        // for applications requiring loop times over 100Hz.

  float SINE_PERIOD = 2.0f; // Period of the position command sine wave in seconds

  float t = 0.001 * millis();
  
  float phase = t * (TWO_PI / SINE_PERIOD);

  odrv0.setPosition(
    sin(phase), // position
    cos(phase) * (TWO_PI / SINE_PERIOD) // velocity feedforward (optional)
  );

  odrv1.setVelocity(
    sin(phase * 0.5) // velocity
  );

  // print position and velocity for Serial Plotter
  if (odrv0_user_data.received_feedback) {
    Get_Encoder_Estimates_msg_t axis0Feedback = odrv0_user_data.last_feedback;
    Get_Encoder_Estimates_msg_t axis1Feedback = odrv1_user_data.last_feedback;

    odrv0_user_data.received_feedback = false;
    Serial.print("odrv0-pos:");
    Serial.print(axis0Feedback.Pos_Estimate);
    Serial.print(",");
    Serial.print("odrv0-vel:");
    Serial.println(axis0Feedback.Vel_Estimate);

    Serial.print("odrv1-pos:");
    Serial.print(axis1Feedback.Pos_Estimate);
    Serial.print(",");
    Serial.print("odrv1-vel:");
    Serial.println(axis1Feedback.Vel_Estimate);
  }
}