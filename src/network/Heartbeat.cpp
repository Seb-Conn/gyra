#include <Updatable.h>

#include "network/NetworkManager.h"
#include "constants/NetworkConstants.h"

uint32_t currentSequence = 0;

uint8_t data[6]; // 2 bytes for sequence, 4 bytes for uptime

void HeartbeatUpdate();
void HeartbeatInit();

void HeartbeatInit() {
    Updatable::registerFunction([](float dt) { HeartbeatUpdate(); }, HEARTBEAT_INTERVAL);
}

void HeartbeatUpdate() {  
    data[0] = currentSequence & 0xFF;         // LSB
    data[1] = (currentSequence >> 8) & 0xFF;  // MSB

    uint32_t uptimeMs = millis();
    // Uptime (4 bytes, little-endian)
    data[2] = uptimeMs & 0xFF;
    data[3] = (uptimeMs >> 8) & 0xFF;
    data[4] = (uptimeMs >> 16) & 0xFF;
    data[5] = (uptimeMs >> 24) & 0xFF;

    //SendHeartbeatPacket(data);
    currentSequence++;
}