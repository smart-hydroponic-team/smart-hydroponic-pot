#include "sensors/Pca9548a.h"
#include <Wire.h>

namespace Sensors::Pca9548a
{
    namespace
    {
        constexpr int8_t NO_CHANNEL = -1;
        constexpr uint8_t ALL_CHANNELS_OFF = 0x00;
        constexpr uint8_t WIRE_OK = 0;

        uint8_t g_address = PCA9548A_ADDR;
        bool g_initialized = false;
        int8_t g_activeChannel = NO_CHANNEL;

        bool writeMask(uint8_t mask)
        {
            if (!g_initialized)
            {
                return false;
            }

            Wire.beginTransmission(g_address);
            Wire.write(mask);
            return Wire.endTransmission(true) == WIRE_OK;
        }
    }

    bool begin(int sdaPin, int sclPin, uint32_t frequencyHz, uint8_t address)
    {
        g_address = address;
        g_activeChannel = NO_CHANNEL;
        g_initialized = Wire.begin(sdaPin, sclPin, frequencyHz);
        if (!g_initialized)
        {
            return false;
        }

        return disableAll();
    }

    bool selectChannel(uint8_t channel)
    {
        if (channel >= CHANNEL_COUNT)
        {
            return false;
        }

        const uint8_t mask = static_cast<uint8_t>(1U << channel);
        if (!writeMask(mask))
        {
            g_activeChannel = NO_CHANNEL;
            return false;
        }

        g_activeChannel = static_cast<int8_t>(channel);
        return true;
    }

    bool disableAll()
    {
        if (!writeMask(ALL_CHANNELS_OFF))
        {
            g_activeChannel = NO_CHANNEL;
            return false;
        }

        g_activeChannel = NO_CHANNEL;
        return true;
    }

    uint8_t currentChannel()
    {
        return g_activeChannel >= 0 ? static_cast<uint8_t>(g_activeChannel) : CHANNEL_COUNT;
    }

    bool isChannelSelected(uint8_t channel)
    {
        return channel < CHANNEL_COUNT && g_activeChannel == static_cast<int8_t>(channel);
    }
}
