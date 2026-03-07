#pragma once

#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"
#include <stdio.h>

#include "buffer.hpp"

// note: SIZE is indicated in buffer.hpp

class sdcard
{
public:
    sdcard(int cs_pin = 28, int mosi_pin = 27, int miso_pin = 25, int sclk_pin = 26, int baud_in = 12500000, spi_inst_t *spi_in = spi1)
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
    dma_channel_config_t in_dma;
    dma_channel_config_t out_dma;

    /// @brief init spi channel
    void init_spi();

    /// @brief reset
    void reset();

    /// @brief sends cmd (read or write) to sd card
    /// @param spi_handle spi instance
    /// @param cmd sd card command
    /// @param id register id
    /// @param crc crc bytes
    /// @return
    uint8_t send_cd_cmd(uint8_t cmd, uint32_t id, uint8_t crc);

    /// @brief sends data
    /// @param id id of register in sdcard
    /// @param data data in register
    /// @return true if success, false if error
    bool write_sd(uint32_t id, uint16_t *data);

    /// @brief receives into buffer
    /// @param id id of register in sdcard
    /// @param buffer buffer in which data is stored
    /// @return true if success, false if error
    bool read_sd(uint32_t id, uint16_t *buffer);

    // TODO
    /// @brief gets and configures DMA channels
    void init_dma(uint16_t *in_buffer, uint16_t *out_buffer);

    /// @brief reads from sd card using dma
    /// @param id
    /// @param buffer
    /// @return true if success, false if error
    bool read_sd_dma(uint32_t id, uint16_t *buffer);

    /// @brief writes to sd card using dma
    /// @param id
    /// @param buffer
    /// @return true if success, false if error
    bool write_sd_dma(uint32_t id, uint16_t *buffer);

private:
};