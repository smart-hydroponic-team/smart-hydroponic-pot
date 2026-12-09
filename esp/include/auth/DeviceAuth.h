#pragma once

#include <Arduino.h>

namespace DeviceAuth
{
    bool begin();
    bool hasToken();
    String getToken();
    bool setToken(const String& token);
    bool clearToken();
}
