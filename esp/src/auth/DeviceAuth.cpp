#include "auth/DeviceAuth.h"

#include <Arduino.h>
#include <LittleFS.h>

namespace DeviceAuth
{
    namespace
    {
        constexpr const char* DEVICE_TOKEN_FILE = "/device-token.txt";

        String deviceToken;
    }

    bool begin()
    {
        deviceToken = "";

        if (!LittleFS.exists(DEVICE_TOKEN_FILE))
        {
            return true;
        }

        File file = LittleFS.open(DEVICE_TOKEN_FILE, "r");
        if (!file)
        {
            return false;
        }

        String storedToken = file.readString();
        file.close();
        storedToken.trim();

        if (!storedToken.isEmpty())
        {
            deviceToken = storedToken;
        }

        return true;
    }

    bool hasToken()
    {
        return !deviceToken.isEmpty();
    }

    String getToken()
    {
        return deviceToken;
    }

    bool setToken(const String& token)
    {
        String trimmedToken = token;
        trimmedToken.trim();

        if (trimmedToken.isEmpty())
        {
            return false;
        }

        File file = LittleFS.open(DEVICE_TOKEN_FILE, "w");
        if (!file)
        {
            return false;
        }

        size_t bytesWritten = file.print(trimmedToken);
        file.close();

        if (bytesWritten != trimmedToken.length())
        {
            return false;
        }

        deviceToken = trimmedToken;
        return true;
    }

    bool clearToken()
    {
        deviceToken = "";

        if (!LittleFS.exists(DEVICE_TOKEN_FILE))
        {
            return true;
        }

        return LittleFS.remove(DEVICE_TOKEN_FILE);
    }
}
