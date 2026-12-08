#pragma once

#include <Arduino.h>

#ifndef TDS_SENSOR_PIN
#define TDS_SENSOR_PIN 4
#endif

namespace Sensors::Tds
{
    struct Reading
    {
        bool valid = false;
        float voltageV = 0.0f;
        float tdsPpm = 0.0f;
    };

    bool begin(int pin = TDS_SENSOR_PIN);
    Reading readOnce(float temperatureC = 25.0f);
}
