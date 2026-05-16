#pragma once

constexpr char WIFI_SSID[]     = "Gyra";
constexpr char WIFI_PASSWORD[] = ""; //Blank for no password

constexpr int TELEMETRY_INTERVAL = 100; // Send telemetry every 100ms
constexpr int TELEMETRY_MAX_ENTRIES = 32; // Max number of telemetry entries that can be sent (limited by packet size and processing time)