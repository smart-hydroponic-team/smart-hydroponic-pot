#include "actuators/PumpController.h"

#include <algorithm>

namespace Actuators::PumpController
{
    namespace
    {
        constexpr uint8_t MIN_PERCENT = 0;
        constexpr uint8_t MAX_PERCENT = 100;
        constexpr uint32_t DUTY_SHIFT = 1U;

        Config g_config{};
        bool g_initialized = false;
        bool g_running = false;
        bool g_kickStartActive = false;
        unsigned long g_kickStartEndMs = 0;
        uint8_t g_targetPowerPercent = MIN_PERCENT;
        uint8_t g_activePowerPercent = MIN_PERCENT;

        uint32_t maxDutyValue()
        {
            return (DUTY_SHIFT << g_config.resolutionBits) - DUTY_SHIFT;
        }

        uint32_t percentToDuty(uint8_t percent)
        {
            const uint8_t clamped = std::min(percent, MAX_PERCENT);
            return (static_cast<uint32_t>(clamped) * maxDutyValue()) / MAX_PERCENT;
        }

        void applyDutyPercent(uint8_t percent)
        {
            g_activePowerPercent = std::min(percent, MAX_PERCENT);
            ledcWrite(g_pinOrChannel(), percentToDuty(g_activePowerPercent));
        }

        int g_pinOrChannel()
        {
            return g_config.pin;
        }
    }

    bool begin(const Config& config)
    {
        g_config = config;
        if (g_config.minPowerPercent > MAX_PERCENT)
        {
            g_config.minPowerPercent = MAX_PERCENT;
        }
        if (g_config.kickStartPowerPercent > MAX_PERCENT)
        {
            g_config.kickStartPowerPercent = MAX_PERCENT;
        }

        g_running = false;
        g_kickStartActive = false;
        g_kickStartEndMs = 0;
        g_targetPowerPercent = MIN_PERCENT;
        g_activePowerPercent = MIN_PERCENT;

        const bool attached = ledcAttach(g_config.pin,
                                         g_config.frequencyHz,
                                         g_config.resolutionBits);
        if (!attached)
        {
            g_initialized = false;
            return false;
        }

        g_initialized = true;
        ledcWrite(g_config.pin, 0);
        return true;
    }

    void update()
    {
        if (!g_initialized || !g_running || !g_kickStartActive)
        {
            return;
        }

        const unsigned long now = millis();
        if (static_cast<long>(now - g_kickStartEndMs) >= 0)
        {
            g_kickStartActive = false;
            applyDutyPercent(g_targetPowerPercent);
        }
    }

    void setPowerPercent(uint8_t powerPercent)
    {
        if (!g_initialized)
        {
            return;
        }

        if (powerPercent == MIN_PERCENT)
        {
            stop();
            return;
        }

        const uint8_t clampedRequest = std::min(powerPercent, MAX_PERCENT);
        const uint8_t effectivePower = std::max(clampedRequest, g_config.minPowerPercent);
        const bool wasStopped = !g_running;

        g_targetPowerPercent = effectivePower;
        g_running = true;

        if (wasStopped &&
            g_config.kickStartDurationMs > 0 &&
            g_config.kickStartPowerPercent > effectivePower)
        {
            g_kickStartActive = true;
            g_kickStartEndMs = millis() + g_config.kickStartDurationMs;
            applyDutyPercent(g_config.kickStartPowerPercent);
        }
        else
        {
            g_kickStartActive = false;
            applyDutyPercent(effectivePower);
        }
    }

    void stop()
    {
        g_running = false;
        g_kickStartActive = false;
        g_kickStartEndMs = 0;
        g_targetPowerPercent = MIN_PERCENT;

        if (g_initialized)
        {
            applyDutyPercent(MIN_PERCENT);
        }
    }

    bool isRunning()
    {
        return g_running;
    }

    uint8_t targetPowerPercent()
    {
        return g_targetPowerPercent;
    }

    uint8_t activePowerPercent()
    {
        return g_activePowerPercent;
    }
}
