#include "hardware/ODrive.h"
#include "hardware/ODriveAxis.h"
#include "Arduino.h"
#include "constants/Constants.h"
#include "network/Telemetry.h"
#include "ODriveUARTTools.h"

HardwareSerial oDriveSerial(1);

ODriveAxis axis0 = ODriveAxis(oDriveSerial, 0);
ODriveAxis axis1 = ODriveAxis(oDriveSerial, 1);

void initODrive() {
    oDriveSerial.begin(ODRIVE_BAUD_RATE, SERIAL_8N1, ODRIVE_PIN_RX, ODRIVE_PIN_TX); // Use the appropriate pins for your board (RX, TX)

    Serial.println("Waiting for ODrive...");
    SendLog("Waiting for ODrive...");

    while (axis0.getState() == AXIS_STATE_UNDEFINED || axis1.getState() == AXIS_STATE_UNDEFINED) {
        delay(100);
    }

    Serial.println("Found ODrive");
    SendLog("Found ODrive");

    Serial.print("DC Bus voltage: " + getParameterAsString("vbus_voltage", oDriveSerial));
    SendLog("DC Bus voltage: " + getParameterAsString("vbus_voltage", oDriveSerial));
}

void ODriveEnable() {
    while (axis0.getState() != AXIS_STATE_CLOSED_LOOP_CONTROL || axis1.getState() != AXIS_STATE_CLOSED_LOOP_CONTROL) {
        clearODriveErrors();
        axis0.setState(AXIS_STATE_CLOSED_LOOP_CONTROL);
        axis1.setState(AXIS_STATE_CLOSED_LOOP_CONTROL);
        delay(10);
    }

    Serial.println("ODrive succesfully enabled into closed loop control");
}

void ODriveDisable() {
        while (axis0.getState() != AXIS_STATE_IDLE || axis1.getState() != AXIS_STATE_IDLE) {
        clearODriveErrors();
        axis0.setState(AXIS_STATE_IDLE);
        axis1.setState(AXIS_STATE_IDLE);
        delay(10);
    }
}

void clearODriveErrors() {
    oDriveSerial << F("sc\n");
}

void rebootODrive() {
    oDriveSerial << F("sr\n");
}

ODriveAxis& getODriveAxis(bool axisNumber) {
    return axisNumber ? axis1 : axis0;
}
