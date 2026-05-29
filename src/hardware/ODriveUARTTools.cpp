#include "Arduino.h"

#include "ODriveUARTTools.h"

String readLine(Stream& serial, unsigned long timeout_ms) {
    String str = "";
    unsigned long timeout_start = millis();
    for (;;) {
        while (!serial.available()) {
            if (millis() - timeout_start >= timeout_ms) {
                return str;
            }
        }
        char c = serial.read();
        if (c == '\n')
            break;
        str += c;
    }
    return str;
}

String getParameterAsString(const String& path, Stream& serial) {
    serial << F("r ") << path << F("\n");
    return readLine(serial);
}

long getParameterAsInt(const String& path, Stream& serial) { 
    return getParameterAsString(path, serial).toInt(); 
}

float getParameterAsFloat(const String& path, Stream& serial) { 
    return getParameterAsString(path, serial).toFloat(); 
}

void setParameter(const String& path, const String& value, Stream& serial) {
    serial << F("w ") << path << F(" ") << value << F("\n");
}

void setParameter(const String& path, long value, Stream& serial) { 
    setParameter(path, String(value), serial); 
}