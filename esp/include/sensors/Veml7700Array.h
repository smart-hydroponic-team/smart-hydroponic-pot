#pragma once

#include <Arduino.h>

#ifndef VEML7700_SENSOR_COUNT
#define VEML7700_SENSOR_COUNT 4
#endif

#ifndef VEML7700_START_CHANNEL
#define VEML7700_START_CHANNEL 0
#endif

namespace Sensors::Veml7700Array
{
    constexpr uint8_t SENSOR_COUNT = VEML7700_SENSOR_COUNT;
    constexpr uint8_t START_CHANNEL = VEML7700_START_CHANNEL;

    struct Reading
    {
        bool valid = false;
        uint8_t channel = 0;
        float lux = 0.0f;
        float white = 0.0f;
        uint16_t als = 0;
    };

    struct ArrayReading
    {
        uint8_t validCount = 0;
        Reading sensors[SENSOR_COUNT];
    };

    bool begin();
    Reading readChannel(uint8_t index);
    ArrayReading readAll();
    bool isSensorReady(uint8_t index);
}
