#include "network/WiFiConnection.h"

#include "config/Secrets.h"
#include <WiFi.h>
#include <esp_wifi.h>

namespace
{
    bool connectionAttemptStarted = false;
    unsigned long connectionStartTime = 0;
    const unsigned long CONNECTION_TIMEOUT = 15000;

    String buildHostname()
    {
        uint8_t mac[6] = {0};
        if (esp_wifi_get_mac(WIFI_IF_STA, mac) == ESP_OK)
        {
            char suffix[7];
            snprintf(suffix, sizeof(suffix), "%02X%02X%02X", mac[3], mac[4], mac[5]);
            return String("SmartPot-") + suffix;
        }

        String macAddress = WiFi.macAddress();
        macAddress.replace(":", "");
        if (macAddress.length() >= 6)
        {
            return "SmartPot-" + macAddress.substring(macAddress.length() - 6);
        }

        return "SmartPot-ESP32C6";
    }
}

namespace WiFiConnection
{
    void connect(const String& ssid, const String& password)
    {
        WiFi.mode(WIFI_AP_STA);

        IPAddress apIp;
        apIp.fromString(AP_IP);

        WiFi.softAPConfig(
            apIp,
            apIp,
            IPAddress(255, 255, 255, 0)
        );

        const String hostname = buildHostname();

        WiFi.setHostname(hostname.c_str());
#if defined(ARDUINO_ARCH_ESP32) && defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
        WiFi.STA.setHostname(hostname.c_str());
#endif

        WiFi.begin(ssid.c_str(), password.c_str());

        connectionAttemptStarted = true;
        connectionStartTime = millis();
    }

    void disconnect()
    {
        WiFi.disconnect();
        connectionAttemptStarted = false;
    }

    bool isConnected()
    {
        return WiFi.status() == WL_CONNECTED;
    }

    bool isConnecting()
    {
        if (!connectionAttemptStarted)
        {
            return false;
        }

        if (WiFi.status() == WL_CONNECTED)
        {
            connectionAttemptStarted = false;
            return false;
        }

        if (WiFi.status() == WL_CONNECT_FAILED ||
            WiFi.status() == WL_NO_SSID_AVAIL ||
            millis() - connectionStartTime >= CONNECTION_TIMEOUT)
        {
            connectionAttemptStarted = false;
            return false;
        }

        return true;
    }
}
