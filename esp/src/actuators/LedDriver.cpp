#include "actuators/LedDriver.h"

namespace Actuators::LedDriver
{
    namespace
    {
        constexpr uint8_t LEVEL_OFF = LOW;
        constexpr uint8_t LEVEL_ON = HIGH;

        int g_pin = DEFAULT_PIN;
        bool g_initialized = false;
        bool g_enabled = false;
    }

    bool begin(int pin)
    {
        g_pin = pin;
        pinMode(g_pin, OUTPUT);
        digitalWrite(g_pin, LEVEL_OFF);
        g_enabled = false;
        g_initialized = true;
        return true;
    }

    void setEnabled(bool enabled)
    {
        if (!g_initialized)
        {
            return;
        }

        g_enabled = enabled;
        digitalWrite(g_pin, g_enabled ? LEVEL_ON : LEVEL_OFF);
    }

    void turnOn()
    {
        setEnabled(true);
    }

    void turnOff()
    {
        setEnabled(false);
    }

    bool isEnabled()
    {
        return g_enabled;
    }
}
