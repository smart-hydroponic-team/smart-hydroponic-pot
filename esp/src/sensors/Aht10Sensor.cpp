#include "sensors/Aht10Sensor.h"

#include <AHT10.h>
#include <cmath>

#include "sensors/Pca9548a.h"

namespace Sensors::Aht10
{
    namespace
    {
        constexpr float INVALID_SENSOR_VALUE = AHT10_ERROR;
        constexpr float MIN_HUMIDITY_RH = 0.0f;
        constexpr float MAX_HUMIDITY_RH = 100.0f;

        AHT10 g_sensor(AHT10_ADDRESS_0X38);
        uint8_t g_channel = DEFAULT_CHANNEL;
        bool g_initialized = false;

        bool isFiniteNumber(float value)
        {
            return !std::isnan(value) && !std::isinf(value);
        }

        bool isValidHumidity(float humidityRh)
        {
            return isFiniteNumber(humidityRh) &&
                   humidityRh >= MIN_HUMIDITY_RH &&
                   humidityRh <= MAX_HUMIDITY_RH;
        }
    }

    bool begin(uint8_t channel)
    {
        g_initialized = false;
        if (channel >= Sensors::Pca9548a::CHANNEL_COUNT)
        {
            return false;
        }

        g_channel = channel;

        if (!Sensors::Pca9548a::selectChannel(g_channel))
        {
            return false;
        }

        const bool sensorOk = g_sensor.begin();
        Sensors::Pca9548a::disableAll();

        g_initialized = sensorOk;
        return g_initialized;
    }

    Reading readOnce()
    {
        Reading reading;
        reading.channel = g_channel;

        if (!g_initialized)
        {
            return reading;
        }

        if (!Sensors::Pca9548a::selectChannel(g_channel))
        {
            return reading;
        }

        const float temperatureC = g_sensor.readTemperature();
        const float humidityRh = g_sensor.readHumidity();

        Sensors::Pca9548a::disableAll();

        if (!isFiniteNumber(temperatureC) ||
            temperatureC <= INVALID_SENSOR_VALUE ||
            !isValidHumidity(humidityRh) ||
            humidityRh <= INVALID_SENSOR_VALUE)
        {
            return reading;
        }

        reading.temperatureC = temperatureC;
        reading.humidityRh = humidityRh;
        reading.valid = true;
        return reading;
    }

    bool isReady()
    {
        return g_initialized;
    }
}
