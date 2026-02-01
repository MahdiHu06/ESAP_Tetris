#pragma once

#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <stdio.h>

class sdcard
{
public:
    sdcard(int cs_pin, int mosi_pin, int miso_pin, int sclk_pin, int baud_in, spi_inst_t *spi_in)
    {
        cs = cs_pin;
        mosi = mosi_pin;
        miso = miso_pin;
        sclk = sclk_pin;
        baud = baud_in;
        spi_hw = spi_in;
    }

    int cs;
    int mosi;
    int miso;
    int sclk;
    int baud;
    spi_inst_t *spi_hw;
    uint8_t in_buffer[16000];
    uint8_t out_buffer[16000];

    /// @brief init spi channel
    void init();

    /// @brief reset
    void reset();

    /// @brief sends data
    /// @param id id of register in sdcard
    /// @param data data in register
    /// @return true if success, false if error
    bool send_spi(uint32_t id, uint8_t *data);

    /// @brief receives into buffer
    /// @param id id of register in sdcard
    /// @param buffer buffer in which data is stored
    /// @return true if success, false if error
    bool receive_spi(uint32_t id, uint8_t *buffer);

private:
};