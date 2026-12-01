#pragma once

constexpr char WIFI_SSID[]     = "Gyra";
constexpr char WIFI_PASSWORD[] = ""; //Blank for no password

constexpr int ESP_BAUD_RATE = 115200;

constexpr int TELEMETRY_INTERVAL = 100; // Send telemetry every 100ms
constexpr int TELEMETRY_MAX_ENTRIES = 32; // Max number of telemetry entries that can be sent (limited by packet size and processing time)

constexpr int ODRIVE_PIN_RX = 16; // Pin connected to ODrive TX
constexpr int ODRIVE_PIN_TX = 17; // Pin connected to ODrive RX
constexpr int ODRIVE_BAUD_RATE = 115200;