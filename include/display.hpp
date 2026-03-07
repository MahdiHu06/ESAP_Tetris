#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/dma.h"

// power should be 3.3V

// Note: all commands/data are controlled through the DC pin
// DC = 0 -> cmd, DC = 1 -> data

#define DISPLAY_CS 17
#define DISPLAY_RST 15
#define DISPLAY_DC 14
#define DISPLAY_MOSI 19
#define DISPLAY_SCK 18
#define DISPLAY_LED 13
#define DISPLAY_SPI spi0

class display_lib
{
public:
    display_lib(int in_cs = DISPLAY_CS, int in_rst = DISPLAY_RST, int in_dc = DISPLAY_DC, int in_mosi = DISPLAY_MOSI, int in_sck = DISPLAY_SCK, int in_led = DISPLAY_LED, spi_inst_t *in_spi = DISPLAY_SPI)
    {
        cs = in_cs;
        rst = in_rst;
        dc = in_dc;
        mosi = in_mosi;
        sck = in_sck;
        led = in_led;
        spi_hw = in_spi;
    }

    int cs;
    int rst;
    int dc;
    int mosi;
    int sck;
    int led;
    spi_inst_t *spi_hw;

    /// @brief inits gpio, spi, and starts display
    void display_init();

    /// @brief sends cmd
    /// @param cmd cmd
    void send_cmd(uint8_t cmd);

    /// @brief sends data
    /// @param data data
    void send_data(uint8_t data);

    /// @brief inits dma
    void dma_init();

    /// @brief spi draw pixels
    /// @param startx left x value
    /// @param endx right x value
    /// @param starty top y value (should be smaller than endy)
    /// @param endy bottom y value
    /// @param pixels pixel data
    void draw(uint16_t startx, uint16_t endx, uint16_t starty, uint16_t endy, uint16_t *pixels);

    /// @brief dma draw pixels
    /// @param startx left x value
    /// @param endx right x value
    /// @param starty top y value (should be smaller than endy)
    /// @param endy bottom y value
    /// @param pixels pixel data
    void draw_dma(uint16_t startx, uint16_t endx, uint16_t starty, uint16_t endy, uint16_t *pixels);

private:
    int dma_chan = 1;
};