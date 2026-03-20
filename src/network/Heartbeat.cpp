#include "network/NetworkManager.h"

const int heartbeatIntervalMs = 250;

uint32_t lastHeartbeatTime = 0;
uint16_t currentSequence = 0;

uint8_t data[6]; // 2 bytes for sequence, 4 bytes for uptime

void HeartbeatUpdate();

void HeartbeatUpdate() {  
    uint32_t uptimeMs = millis();

    if (uptimeMs - lastHeartbeatTime <= heartbeatIntervalMs) {
        return;
    }

    data[0] = currentSequence & 0xFF;         // LSB
    data[1] = (currentSequence >> 8) & 0xFF;  // MSB

    // Uptime (4 bytes, little-endian)
    data[2] = uptimeMs & 0xFF;
    data[3] = (uptimeMs >> 8) & 0xFF;
    data[4] = (uptimeMs >> 16) & 0xFF;
    data[5] = (uptimeMs >> 24) & 0xFF;

    SendHeartbeatPacket(data);
    currentSequence++;
    lastHeartbeatTime = uptimeMs;
}