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

bool sdcard::send_spi(uint32_t id, uint8_t *data)
{
    // write reg id

    // write to reg
}

bool sdcard::receive_spi(uint32_t id, uint8_t *buffer)
{
    // write reg id

    // read from reg
}
