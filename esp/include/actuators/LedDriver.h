#pragma once

#include <Arduino.h>

#ifndef LED_MOSFET_PIN
#define LED_MOSFET_PIN 10
#endif

namespace Actuators::LedDriver
{
    constexpr int DEFAULT_PIN = LED_MOSFET_PIN;

    bool begin(int pin = DEFAULT_PIN);
    void setEnabled(bool enabled);
    void turnOn();
    void turnOff();
    bool isEnabled();
}
