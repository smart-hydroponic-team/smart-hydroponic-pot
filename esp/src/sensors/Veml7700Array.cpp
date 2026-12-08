#include "sensors/Veml7700Array.h"

#include <Adafruit_VEML7700.h>
#include <cmath>

#include "sensors/Pca9548a.h"

namespace Sensors::Veml7700Array
{
    namespace
    {
        constexpr uint8_t DEFAULT_GAIN = VEML7700_GAIN_1_8;
        constexpr uint8_t DEFAULT_INTEGRATION_TIME = VEML7700_IT_100MS;
        constexpr float MIN_VALID_LUX = 0.0f;

        Adafruit_VEML7700 g_sensors[SENSOR_COUNT];
        bool g_sensorReady[SENSOR_COUNT] = {false};

        uint8_t channelForIndex(uint8_t index)
        {
            return static_cast<uint8_t>(START_CHANNEL + index);
        }

        bool initSingleSensor(uint8_t index)
        {
            const uint8_t channel = channelForIndex(index);
            if (!Sensors::Pca9548a::selectChannel(channel))
            {
                return false;
            }

            if (!g_sensors[index].begin())
            {
                return false;
            }

            g_sensors[index].setGain(DEFAULT_GAIN);
            g_sensors[index].setIntegrationTime(DEFAULT_INTEGRATION_TIME);
            return true;
        }
    }

    bool begin()
    {
        static_assert(START_CHANNEL + SENSOR_COUNT <= Sensors::Pca9548a::CHANNEL_COUNT,
                      "VEML7700 channels exceed PCA9548A channel count");

        bool anyInitialized = false;
        for (uint8_t i = 0; i < SENSOR_COUNT; ++i)
        {
            g_sensorReady[i] = initSingleSensor(i);
            anyInitialized = anyInitialized || g_sensorReady[i];
        }

        Sensors::Pca9548a::disableAll();
        return anyInitialized;
    }

    Reading readChannel(uint8_t index)
    {
        Reading reading;
        if (index >= SENSOR_COUNT)
        {
            return reading;
        }

        const uint8_t channel = channelForIndex(index);
        reading.channel = channel;

        if (!g_sensorReady[index])
        {
            return reading;
        }

        if (!Sensors::Pca9548a::selectChannel(channel))
        {
            return reading;
        }

        const float lux = g_sensors[index].readLux();
        const float white = g_sensors[index].readWhite();
        const uint16_t als = g_sensors[index].readALS();

        Sensors::Pca9548a::disableAll();

        if (std::isnan(lux) || std::isinf(lux) || lux < MIN_VALID_LUX)
        {
            return reading;
        }

        reading.lux = lux;
        reading.white = white;
        reading.als = als;
        reading.valid = true;
        return reading;
    }

    ArrayReading readAll()
    {
        ArrayReading result;
        for (uint8_t i = 0; i < SENSOR_COUNT; ++i)
        {
            result.sensors[i] = readChannel(i);
            if (result.sensors[i].valid)
            {
                ++result.validCount;
            }
        }
        return result;
    }

    bool isSensorReady(uint8_t index)
    {
        return index < SENSOR_COUNT && g_sensorReady[index];
    }
}
