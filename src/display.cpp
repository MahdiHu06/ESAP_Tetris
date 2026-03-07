#include "display.hpp"

void display_lib::display_init()
{
    // init gpio
    gpio_init(cs);
    gpio_init(dc);
    gpio_init(led);
    gpio_init(mosi);
    gpio_init(rst);
    gpio_init(sck);

    gpio_set_function(mosi, GPIO_FUNC_SPI);
    gpio_set_function(sck, GPIO_FUNC_SPI);

    gpio_set_dir(cs, 1);
    gpio_set_dir(dc, 1);
    gpio_set_dir(led, 1);
    gpio_set_dir(mosi, 1);
    gpio_set_dir(rst, 1);
    gpio_set_dir(sck, 1);

    // init spi
    spi_init(spi_hw, 1000000);
    spi_set_format(spi_hw, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    gpio_put(cs, 1);
    gpio_put(dc, 0);

    // power on reset
    gpio_put(rst, 0);
    sleep_ms(10);
    gpio_put(rst, 1);
    sleep_ms(120);

    // init seqeuence
    send_cmd(0x01); // software reset
    sleep_ms(5);

    send_cmd(0xc0);  // set V level
    send_data(0x09); // 3.3V
    send_cmd(0xc1);
    send_data(0xc1);

    send_cmd(0xc5); // vcom contrast
    send_data(0x3e);
    send_data(0x28);
    send_cmd(0xc7);
    send_data(0x86);

    send_cmd(0x3a);  // bits/pel
    send_data(0x55); // 16 bits/pel

    send_cmd(0x36);  // pixel format
    send_data(0x28); // sets to bgr (5r, 6g, 5b) and landscape mode (x = 320, y = 240)

    send_cmd(0x11); // sleep out
    sleep_ms(5);

    send_cmd(0x29); // display on

    spi_set_baudrate(spi_hw, 40000000);
}

void display_lib::dma_init()
{
    dma_hw->ch[dma_chan].write_addr = spi_get_hw(spi_hw)->dr;
    dma_hw->ch[dma_chan].ctrl_trig = (DMA_SIZE_16 << DMA_CH0_CTRL_TRIG_DATA_SIZE_LSB);
}

void display_lib::send_cmd(uint8_t cmd)
{
    gpio_put(dc, 0);
    gpio_put(cs, 0);
    spi_write_blocking(spi_hw, &cmd, 1);
    gpio_put(cs, 1);
}

void display_lib::send_data(uint8_t data)
{
    gpio_put(dc, 1);
    gpio_put(cs, 0);
    spi_write_blocking(spi_hw, &data, 1);
    gpio_put(cs, 1);
}

void display_lib::draw(uint16_t startx, uint16_t endx, uint16_t starty, uint16_t endy, uint16_t *pixels)
{
    send_cmd(0x2a); // define columns (x)
    send_data((uint8_t)((startx >> 8) & 0xFF));
    send_data(((uint8_t)((startx >> 0) & 0xFF)));
    send_data((uint8_t)((endx >> 8) & 0xFF));
    send_data(((uint8_t)((endx >> 0) & 0xFF)));

    send_cmd(0x2b); // define rows (y)
    send_data((uint8_t)((starty >> 8) & 0xFF));
    send_data(((uint8_t)((starty >> 0) & 0xFF)));
    send_data((uint8_t)((endy >> 8) & 0xFF));
    send_data(((uint8_t)((endy >> 0) & 0xFF)));

    send_cmd(0x2c); // draw pixels via raster scan (goes left to right and then top to bottom)
    // note: screen expects big endian
    gpio_put(dc, 1);
    gpio_put(cs, 0);

    spi_write16_blocking(spi_hw, pixels, (endx - startx + 1) * (endy - starty + 1));

    gpio_put(cs, 1);
}

void display_lib::draw_dma(uint16_t startx, uint16_t endx, uint16_t starty, uint16_t endy, uint16_t *pixels)
{
    send_cmd(0x2a); // define columns (x)
    send_data((uint8_t)((startx >> 8) & 0xFF));
    send_data(((uint8_t)((startx >> 0) & 0xFF)));
    send_data((uint8_t)((endx >> 8) & 0xFF));
    send_data(((uint8_t)((endx >> 0) & 0xFF)));

    send_cmd(0x2b); // define rows (y)
    send_data((uint8_t)((starty >> 8) & 0xFF));
    send_data(((uint8_t)((starty >> 0) & 0xFF)));
    send_data((uint8_t)((endy >> 8) & 0xFF));
    send_data(((uint8_t)((endy >> 0) & 0xFF)));

    send_cmd(0x2c); // draw pixels via raster scan (goes left to right and then top to bottom)
    // note: screen expects big endian
    gpio_put(dc, 1);
    gpio_put(cs, 0);

    spi_set_format(spi_hw, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    dma_hw->ch[dma_chan].write_addr = (uintptr_t)&spi_get_hw(spi_hw)->dr;
    dma_hw->ch[dma_chan].read_addr = (uintptr_t)pixels;
    dma_hw->ch[dma_chan].transfer_count = (endx - startx + 1) * (endy - starty + 1);
    // might need to enable byte swap if colors are backwards
    dma_hw->ch[dma_chan].ctrl_trig = (DMA_SIZE_16 << DMA_CH0_CTRL_TRIG_DATA_SIZE_LSB) | (1 << DMA_CH0_CTRL_TRIG_INCR_READ_LSB) | (DREQ_SPI0_TX << DMA_CH0_CTRL_TRIG_TREQ_SEL_LSB) | 1;

    dma_channel_wait_for_finish_blocking(dma_chan);

    while (spi_get_hw(spi_hw)->sr & SPI_SSPSR_BSY_BITS)
    {
        tight_loop_contents();
    }

    gpio_put(cs, 1);

    spi_set_format(spi_hw, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
}