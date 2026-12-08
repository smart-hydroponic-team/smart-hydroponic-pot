#pragma once

#include <Arduino.h>

#ifndef I2C_SDA_PIN
#define I2C_SDA_PIN 6
#endif

#ifndef I2C_SCL_PIN
#define I2C_SCL_PIN 7
#endif

#ifndef PCA9548A_ADDR
#define PCA9548A_ADDR 0x70
#endif

namespace Sensors::Pca9548a
{
    constexpr uint8_t CHANNEL_COUNT = 8;
    constexpr uint32_t DEFAULT_I2C_FREQUENCY_HZ = 100000;

    bool begin(int sdaPin = I2C_SDA_PIN,
               int sclPin = I2C_SCL_PIN,
               uint32_t frequencyHz = DEFAULT_I2C_FREQUENCY_HZ,
               uint8_t address = PCA9548A_ADDR);

    bool selectChannel(uint8_t channel);
    bool disableAll();
    uint8_t currentChannel();
    bool isChannelSelected(uint8_t channel);
}
