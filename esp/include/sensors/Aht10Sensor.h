#pragma once

#include <Arduino.h>

#ifndef AHT10_CHANNEL
#define AHT10_CHANNEL 4
#endif

namespace Sensors::Aht10
{
    constexpr uint8_t DEFAULT_CHANNEL = AHT10_CHANNEL;

    struct Reading
    {
        bool valid = false;
        uint8_t channel = DEFAULT_CHANNEL;
        float temperatureC = 0.0f;
        float humidityRh = 0.0f;
    };

    bool begin(uint8_t channel = DEFAULT_CHANNEL);
    Reading readOnce();
    bool isReady();
}
