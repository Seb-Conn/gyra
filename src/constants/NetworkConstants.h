#pragma once

constexpr char WIFI_SSID[]     = "Gyra";
constexpr char WIFI_PASSWORD[] = ""; //Blank for no password

constexpr int PORT_CONFIG    = 8888; // Unity → ESP32
constexpr int PORT_INPUT     = 8889; // Unity → ESP32
constexpr int PORT_TELEMETRY = 8890; // ESP32 → Unity
constexpr int PORT_LOGS      = 8891; // ESP32 → Unity
constexpr int PORT_CONFIG_REQUEST = 8892; // ESP32 → Unity
constexpr int PORT_HEARTBEAT_SEND = 8894; // ESP32 → Unity

constexpr int TELEMETRY_INTERVAL = 100; // Send telemetry every 100ms
constexpr int HEARTBEAT_INTERVAL = 250; // Send heartbeat every 250ms

constexpr int NETWORK_RECV_INTERVAL = 10; // Check for packets every 10ms