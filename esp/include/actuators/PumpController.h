#pragma once

#include <Arduino.h>

#ifndef PUMP_PWM_PIN
#define PUMP_PWM_PIN 11
#endif

namespace Actuators::PumpController
{
    constexpr int DEFAULT_PIN = PUMP_PWM_PIN;
    constexpr uint32_t DEFAULT_PWM_FREQ_HZ = 500;
    constexpr uint8_t DEFAULT_PWM_RESOLUTION_BITS = 8;
    constexpr uint8_t DEFAULT_MIN_POWER_PERCENT = 35;
    constexpr uint8_t DEFAULT_KICK_START_POWER_PERCENT = 100;
    constexpr unsigned long DEFAULT_KICK_START_DURATION_MS = 200;

    struct Config
    {
        int pin = DEFAULT_PIN;
        uint32_t frequencyHz = DEFAULT_PWM_FREQ_HZ;
        uint8_t resolutionBits = DEFAULT_PWM_RESOLUTION_BITS;
        uint8_t minPowerPercent = DEFAULT_MIN_POWER_PERCENT;
        uint8_t kickStartPowerPercent = DEFAULT_KICK_START_POWER_PERCENT;
        unsigned long kickStartDurationMs = DEFAULT_KICK_START_DURATION_MS;
    };

    bool begin(const Config& config = Config{});
    void update();

    void setPowerPercent(uint8_t powerPercent);
    void stop();

    bool isRunning();
    uint8_t targetPowerPercent();
    uint8_t activePowerPercent();
}
