#include "Arduino.h"

// Print with stream operator
// clang-format off
template<class T> inline Print& operator <<(Print &obj,     T arg) { obj.print(arg);    return obj; }
template<>        inline Print& operator <<(Print &obj, float arg) { obj.print(arg, 4); return obj; }
// clang-format on

String readLine(Stream& serial, unsigned long timeout_ms = 10);
String getParameterAsString(const String& path, Stream& serial);

long getParameterAsInt(const String& path, Stream& serial);
float getParameterAsFloat(const String& path, Stream& serial);

void setParameter(const String& path, const String& value, Stream& serial);
void setParameter(const String& path, long value, Stream& serial);