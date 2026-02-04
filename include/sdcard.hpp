#pragma once

#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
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

    /// @brief init spi channel
    void init();

    /// @brief reset
    void reset();

    /// @brief sends cmd (read or write) to sd card
    /// @param spi_handle spi instance
    /// @param cmd sd card command
    /// @param id register id
    /// @param crc crc bytes
    /// @return
    bool send_cd_cmd(uint8_t cmd, uint32_t id, uint8_t crc);

    /// @brief sends data
    /// @param id id of register in sdcard
    /// @param data data in register
    /// @return true if success, false if error
    bool write_sd(uint32_t id, uint8_t *data);

    /// @brief receives into buffer
    /// @param id id of register in sdcard
    /// @param buffer buffer in which data is stored
    /// @return true if success, false if error
    bool read_sd(uint32_t id, uint8_t *buffer);

    // TODO
    void init_dma();

    bool read_sd_dma(uint32_t id, uint8_t *buffer);

private:
};