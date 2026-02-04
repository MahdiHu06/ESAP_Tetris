#include "sdcard.hpp"

void sdcard::init()
{
    // enable spi_hw
    if (spi_init(spi_hw, baud) != baud)
    {
        printf("Error with spi_init()\n");
        return;
    }

    // connect gpios
    gpio_set_function(cs, GPIO_FUNC_SIO); // SIO for manual control
    gpio_set_function(miso, GPIO_FUNC_SPI);
    gpio_set_function(mosi, GPIO_FUNC_SPI);
    gpio_set_function(sclk, GPIO_FUNC_SPI);

    // init cs gpio
    gpio_init(cs);
    gpio_set_dir(cs, GPIO_OUT);
    gpio_put(cs, 1);

    reset();
}

void sdcard::reset()
{
    uint8_t testbyte = 0x67;

    gpio_put(cs, 0);
    if (!spi_write_blocking(spi_hw, &testbyte, 1))
    {
        printf("Error with reset\n");
        return;
    }
    gpio_put(cs, 1);
}

bool sdcard::send_cd_cmd(uint8_t cmd, uint32_t id, uint8_t crc)
{
    // command frame
    uint8_t frame[6];
    frame[0] = cmd | 0x40;
    frame[1] = (id >> 24) & 0xFF;
    frame[2] = (id >> 16) & 0xFF;
    frame[3] = (id >> 8) & 0xFF;
    frame[4] = id & 0xFF;
    frame[5] = crc | 0x01;

    // write frame
    if (spi_write_blocking(spi_hw, frame, 6) != 6)
    {
        printf("send_cd_cmd error: frame\n");
        return false;
    }

    // check r1 response
    uint8_t result = 0xFF;
    for (int i = 0; i < 10000; i++)
    {
        if (spi_read_blocking(spi_hw, 0xFF, &result, 1) != 1)
        {
            printf("send_cd_cmd error: read result\n");
            return false;
        }
        if (result != 0xFF)
            break;
    }

    if (result != 0x00)
    {
        printf("send_cd_cmd error: result\n");
        return false;
    }

    return true;
}

bool sdcard::write_sd(uint32_t id, uint8_t *data)
{
    gpio_put(cs, 0);

    // send CMD24 (write block)
    if (!send_cd_cmd(24, id, 0xFF))
    {
        gpio_put(cs, 1);
        printf("write_sd error: send cmd\n");
        return false;
    }

    // send start token
    uint8_t token = 0xFE;
    if (spi_write_blocking(spi_hw, &token, 1) != 1)
    {
        gpio_put(cs, 1);
        printf("write_sd error: start token\n");
        return false;
    }

    // send data block
    if (spi_write_blocking(spi_hw, data, 512) != 512)
    {
        gpio_put(cs, 1);
        printf("write_sd error: data\n");
        return false;
    }

    // send 2 byte crc
    uint8_t dummy_crc[2] = {0xFF, 0xFF};
    spi_write_blocking(spi_hw, dummy_crc, 2);

    // wait for sd card to finish writing
    uint8_t busy = 0x00;
    while (busy == 0x00)
    {
        spi_read_blocking(spi_hw, 0xFF, &busy, 1);
    }

    gpio_put(cs, 1);

    return true;
}

bool sdcard::read_sd(uint32_t id, uint8_t *buffer)
{
    gpio_put(cs, 0);

    // send CMD17 (read single block)
    if (!send_cd_cmd(17, id, 0xFF))
    {
        gpio_put(cs, 1);
        printf("read_sd error: send cmd\n");
        return false;
    }

    // Poll for data token
    uint8_t token = 0xFF;
    for (int i = 0; i < 10000; i++)
    {
        spi_read_blocking(spi_hw, 0xFF, &token, 1);
        if (token != 0xFF)
            break;
    }
    if (token != 0xFE)
    {
        gpio_put(cs, 1);
        printf("read_sd error: data token\n");
        return false;
    }

    // read data block
    if (spi_read_blocking(spi_hw, 0xFF, buffer, 512) != 512)
    {
        gpio_put(cs, 1);
        printf("read_sd error: data\n");
        return false;
    }

    // read and discard 2 byte crc
    uint8_t crc[2];
    if (spi_read_blocking(spi_hw, 0xFF, crc, 2) != 2)
    {
        gpio_put(cs, 1);
        printf("read_sd error: crc\n");
        return false;
    }

    gpio_put(cs, 1);

    return true;
}

// TO BE IMPLEMENTED

void init_dma()
{
}

bool read_sd_dma(uint32_t id, uint8_t *buffer)
{
}
