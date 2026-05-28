#pragma once

constexpr char WIFI_SSID[]     = "Gyra";
constexpr char WIFI_PASSWORD[] = ""; //Blank for no password

constexpr int TELEMETRY_INTERVAL = 100; // Send telemetry every 100ms
constexpr int TELEMETRY_MAX_ENTRIES = 32; // Max number of telemetry entries that can be sent (limited by packet size and processing time)

constexpr int CAN_BAUD_RATE = 500000; // 500 kbps for CAN bus communication
constexpr int ODRIVE_AXIS0_CAN_ID = 0x01; // CAN ID for ODrive axis 0
constexpr int ODRIVE_AXIS1_CAN_ID = 0x02; // CAN ID for ODrive axis 1

constexpr int TWAI_TX_PIN = 26; // GPIO pin for TWAI (CAN) TX
constexpr int TWAI_RX_PIN = 25; // GPIO pin for TWAI (CAN) RX