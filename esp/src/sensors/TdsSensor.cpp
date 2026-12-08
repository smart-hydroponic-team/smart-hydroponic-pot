#include "sensors/TdsSensor.h"

#include <cmath>

namespace Sensors::Tds
{
    namespace
    {
        constexpr float VREF = 3.3f;
        constexpr int ADC_MAX = 4095;
        constexpr int SAMPLE_COUNT = 20;
        constexpr unsigned long SAMPLE_DELAY_MS = 5;

        constexpr float MIN_VALID_VOLTAGE_V = 0.02f;
        constexpr float REFERENCE_TEMP_C = 25.0f;
        constexpr float TEMP_COEFF_PER_C = 0.02f;

        constexpr float CUBIC_COEFF = 133.42f;
        constexpr float QUADRATIC_COEFF = -255.86f;
        constexpr float LINEAR_COEFF = 857.39f;
        constexpr float TDS_SCALE_FACTOR = 0.5f;
        constexpr float MIN_TDS_PPM = 0.0f;

        int g_pin = TDS_SENSOR_PIN;
        bool g_initialized = false;

        float readAverageVoltage()
        {
            uint32_t sum = 0;
            for (int i = 0; i < SAMPLE_COUNT; ++i)
            {
                sum += static_cast<uint32_t>(analogRead(g_pin));
                delay(SAMPLE_DELAY_MS);
            }

            const float avgRaw = static_cast<float>(sum) / static_cast<float>(SAMPLE_COUNT);
            return (avgRaw * VREF) / static_cast<float>(ADC_MAX);
        }

        float voltageToTdsPpm(float voltageV, float temperatureC)
        {
            if (voltageV <= MIN_VALID_VOLTAGE_V)
            {
                return MIN_TDS_PPM;
            }

            const float compensationCoefficient =
                1.0f + TEMP_COEFF_PER_C * (temperatureC - REFERENCE_TEMP_C);
            const float compensatedVoltage = voltageV / compensationCoefficient;

            const float v = compensatedVoltage;
            const float tds =
                (CUBIC_COEFF * v * v * v + QUADRATIC_COEFF * v * v + LINEAR_COEFF * v) *
                TDS_SCALE_FACTOR;
            return tds > MIN_TDS_PPM ? tds : MIN_TDS_PPM;
        }
    }

    bool begin(int pin)
    {
        g_pin = pin;
        analogReadResolution(12);
        analogSetPinAttenuation(g_pin, ADC_11db);
        g_initialized = true;
        return true;
    }

    Reading readOnce(float temperatureC)
    {
        Reading reading;

        if (!g_initialized || std::isnan(temperatureC) || std::isinf(temperatureC))
        {
            return reading;
        }

        const float voltage = readAverageVoltage();
        const float tds = voltageToTdsPpm(voltage, temperatureC);

        if (std::isnan(voltage) || std::isinf(voltage) || std::isnan(tds) || std::isinf(tds))
        {
            return reading;
        }

        reading.voltageV = voltage;
        reading.tdsPpm = tds;
        reading.valid = true;
        return reading;
    }
}
