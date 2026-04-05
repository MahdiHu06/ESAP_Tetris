#include "lcd.h"

/* Pins + SPI inst */
spi_inst_t *spi = spi0;
int chip_sel = 17;
int dc_num = 20;
int rst_num = 21;

// data pins
int sdo_num = 19; // data out (to disp)
int s_clock = 18; // clock

// helper functions
static void spi_send_cmd(uint8_t value);

void init_lcd_pins()
{
    // start with dc num and rst num
    for (uint currPin = 20; currPin <= 21; currPin++)
    {
        gpio_init(currPin);
        gpio_set_dir(currPin, GPIO_OUT);
        gpio_put(currPin, false);
    }

    // now do chip_select
    gpio_init(chip_sel);
    gpio_set_dir(chip_sel, GPIO_OUT);
    gpio_put(chip_sel, true); // set it high this time

    // SPI DATA PINS
    for (uint currPin = 18; currPin <= 19; currPin++)
    {
        gpio_set_function(currPin, GPIO_FUNC_SPI);
    }

    // init spi
    uint data_bits = 8; // how many data bits we configure SPI for
    spi_init(spi, 10000000);
    spi_set_format(spi, data_bits, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}

static void spi_send_cmd(uint8_t value)
{
    sio_hw->gpio_clr = 1 << dc_num;
    spi_write_blocking(spi, &value, 1);
}

void spi_send_data(uint8_t data)
{
    sio_hw->gpio_set = 1 << dc_num;
    spi_write_blocking(spi, &data, 1);
}

void lcd_reset()
{
    sio_hw->gpio_clr = (1 << rst_num);
    sleep_ms(100);
    sio_hw->gpio_set = (1 << rst_num);
    sleep_ms(50);
}

void lcd_init()
{
    sio_hw->gpio_clr = (1 << chip_sel);
    lcd_reset();

    spi_send_cmd(0xCF);
    spi_send_data(0x00);
    spi_send_data(0xD9);
    spi_send_data(0x30);
    spi_send_cmd(0xED);
    spi_send_data(0x64);
    spi_send_data(0x03);
    spi_send_data(0x12);
    spi_send_data(0x81);
    spi_send_cmd(0xE8);
    spi_send_data(0x85);
    spi_send_data(0x10);
    spi_send_data(0x7A);
    spi_send_cmd(0xCB);
    spi_send_data(0x39);
    spi_send_data(0x2C);
    spi_send_data(0x00);
    spi_send_data(0x34);
    spi_send_data(0x02);
    spi_send_cmd(0xF7);
    spi_send_data(0x20);
    spi_send_cmd(0xEA);
    spi_send_data(0x00);
    spi_send_data(0x00);
    spi_send_cmd(0xC0);
    spi_send_data(0x21);
    spi_send_cmd(0xC1);
    spi_send_data(0x12);
    spi_send_cmd(0xC5);
    spi_send_data(0x39);
    spi_send_data(0x37);
    spi_send_cmd(0xC7);
    spi_send_data(0xAB);
    spi_send_cmd(0x36);
    spi_send_data(0x48);
    spi_send_cmd(0x3A);
    spi_send_data(0x55);
    spi_send_cmd(0xB1);
    spi_send_data(0x00);
    spi_send_data(0x1B);
    spi_send_cmd(0xB6);
    spi_send_data(0x0A);
    spi_send_data(0xA2);
    spi_send_cmd(0xF2);
    spi_send_data(0x00);
    spi_send_cmd(0x26);
    spi_send_data(0x01);
    spi_send_cmd(0xE0);
    spi_send_data(0x0F);
    spi_send_data(0x23);
    spi_send_data(0x1F);
    spi_send_data(0x0B);
    spi_send_data(0x0E);
    spi_send_data(0x08);
    spi_send_data(0x4B);
    spi_send_data(0xA8);
    spi_send_data(0x3B);
    spi_send_data(0x0A);
    spi_send_data(0x14);
    spi_send_data(0x06);
    spi_send_data(0x10);
    spi_send_data(0x09);
    spi_send_data(0x00);
    spi_send_cmd(0xE1);
    spi_send_data(0x00);
    spi_send_data(0x1C);
    spi_send_data(0x20);
    spi_send_data(0x04);
    spi_send_data(0x10);
    spi_send_data(0x08);
    spi_send_data(0x34);
    spi_send_data(0x47);
    spi_send_data(0x44);
    spi_send_data(0x05);
    spi_send_data(0x0B);
    spi_send_data(0x09);
    spi_send_data(0x2F);
    spi_send_data(0x36);
    spi_send_data(0x0F);
    spi_send_cmd(0x11); // exit sleep
    sleep_ms(120);
    spi_send_cmd(0x29); // display on

    sio_hw->gpio_set = (1 << chip_sel);
}

void lcd_fill(uint16_t color)
{
    gpio_put(chip_sel, false);

    // set window to full screen
    spi_send_cmd(0x2A); // column
    spi_send_data(0x00);
    spi_send_data(0x00);
    spi_send_data(0x00);
    spi_send_data(0xEF); // 239

    spi_send_cmd(0x2B); // row
    spi_send_data(0x00);
    spi_send_data(0x00);
    spi_send_data(0x01);
    spi_send_data(0x3F); // 319

    spi_send_cmd(0x2C); // write RAM

    // blast pixels — need 16-bit mode for this
    spi_set_format(spi, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    for (int i = 0; i < 240 * 320; i++)
    {
        spi_write16_blocking(spi, &color, 1);
    }
    spi_set_format(spi, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    gpio_put(chip_sel, true);
}