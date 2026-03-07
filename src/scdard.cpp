#include "sdcard.hpp"

void sdcard::init_spi()
{
    // enable spi_hw
    spi_init(spi_hw, 400000);

    // connect gpios
    gpio_set_function(cs, GPIO_FUNC_SIO); // SIO for manual control
    gpio_set_function(miso, GPIO_FUNC_SPI);
    gpio_pull_up(miso);
    gpio_set_function(mosi, GPIO_FUNC_SPI);
    gpio_set_function(sclk, GPIO_FUNC_SPI);

    spi_set_format(spi_hw, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    // init cs gpio
    gpio_init(cs);
    gpio_set_dir(cs, GPIO_OUT);
    gpio_put(cs, 1);

    // send 10 dummy bytes
    uint8_t dummy = 0xFF;
    for (int i = 0; i < 10; i++)
    {
        spi_write_blocking(spi_hw, &dummy, 1);
    }
    gpio_put(cs, 0);

    // reset
    uint8_t status;
    bool ready = false;
    for (int i = 0; i < 10; i++)
    {
        status = send_cd_cmd(0, 0, 0x95); // 0x95 is hardcoded CRC for CMD0
        if (status == 0x01)
        {
            ready = true;
            break;
        }
    }
    if (!ready)
    {
        return;
    }

    // voltage check
    status = send_cd_cmd(8, 0x000001AA, 0x87);
    printf("CMD8 Status: 0x%02X\n", status);
    if (status == 0x01)
    {
        // Must read 4 bytes of trailing data after CMD8 R1 response
        uint8_t trailing[4];
        spi_read_blocking(spi_hw, 0xFF, trailing, 4);
        if (trailing[3] != 0xAA)
        {
            printf("Pattern mismatch! Expected 0xAA, got 0x%02X 0x%02X 0x%02X 0x%02X\n",
                   trailing[0], trailing[1], trailing[2], trailing[3]);
            return;
        }
    }

    int count = 0;
    while (count < 1000)
    {
        count++;
        send_cd_cmd(55, 0, 0xFF); // CMD55: Prep for App Command
        status = send_cd_cmd(41, 0x40000000, 0xFF);
        if (status == 0x00)
        {
            break;
        }
        sleep_ms(1);
    }

    uint8_t ocr[4];
    status = send_cd_cmd(58, 0, 0xFF); // Read OCR
    if (status == 0x00)
    {
        spi_read_blocking(spi_hw, 0xFF, ocr, 4);

        // Check Bit 30 of the OCR response (CCS - Card Capacity Status)
        if (ocr[0] & 0x40)
        {
            printf("block addressng\n");
        }
        else
        {
            printf("byte addressng\n");
        }
    }

    gpio_put(cs, 1);
    spi_set_baudrate(spi_hw, baud);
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

uint8_t sdcard::send_cd_cmd(uint8_t cmd, uint32_t id, uint8_t crc)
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
        {
            break;
        }
    }

    return result;
}

bool sdcard::write_sd(uint32_t id, uint16_t *data)
{
    gpio_put(cs, 0);

    // send CMD24 (write block)
    if (send_cd_cmd(24, id, 0xFF) != 0x00)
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
    spi_write16_blocking(spi_hw, data, SIZE);

    // send 2 byte crc
    uint8_t dummy_crc[2] = {0xFF, 0xFF};
    spi_write_blocking(spi_hw, dummy_crc, 2);

    // poll for the data response token
    uint8_t response = 0xFF;
    // The card can take a few bytes to respond. Loop until we get a non-FF byte.
    for (int i = 0; i < 64; i++)
    {
        spi_read_blocking(spi_hw, 0xFF, &response, 1);
        if (response != 0xFF)
        {
            break;
        }
    }

    // Now check if it's 0x05 (Accepted)
    // Mask: 0x1F (00011111) checks the "0sss1" part
    if ((response & 0x1F) != 0x05)
    {
        gpio_put(cs, 1);
        printf("write_sd error: data rejected! Token: 0x%02X\n", response);
        return false;
    }

    // wait for sd card to finish writing (MISO stays low / 0x00 while busy)
    uint32_t timeout = 20000;
    uint8_t busy = 0x00;
    while (timeout--)
    {
        spi_read_blocking(spi_hw, 0xFF, &busy, 1);
        if (busy == 0xFF)
        {
            break;
        }
    }

    gpio_put(cs, 1);
    return true;
}

bool sdcard::read_sd(uint32_t id, uint16_t *buffer)
{
    gpio_put(cs, 0);

    // send CMD17 (read single block)
    if (send_cd_cmd(17, id, 0xFF) != 0x00)
    {
        gpio_put(cs, 1);
        uint8_t final_clock = 0xFF;
        spi_write_blocking(spi_hw, &final_clock, 1); // Added tail clock
        printf("read_sd error: send cmd\n");
        return false;
    }

    // Poll for data token
    uint8_t token = 0xFF;
    for (int i = 0; i < 10000; i++)
    {
        spi_read_blocking(spi_hw, 0xFF, &token, 1);
        if (token == 0xFE)
        {
            break;
        } // Found start of data

        if (token != 0xFF)
        {
            printf("Error token: 0x%02X\n", token);
            gpio_put(cs, 1);
            uint8_t final_clock = 0xFF;
            spi_write_blocking(spi_hw, &final_clock, 1); // Added tail clock
            return false;
        }
    }

    if (token != 0xFE)
    {
        gpio_put(cs, 1);
        uint8_t final_clock = 0xFF;
        spi_write_blocking(spi_hw, &final_clock, 1); // Added tail clock
        printf("read_sd error: data token timeout\n");
        return false;
    }

    // read data block
    spi_read16_blocking(spi_hw, 0xFF, buffer, SIZE);

    // read and discard 2 byte crc
    uint8_t crc[2];
    spi_read_blocking(spi_hw, 0xFF, crc, 2);

    gpio_put(cs, 1);

    // THE MISSING LINK: 8 extra clocks after CS goes high!
    uint8_t final_clock = 0xFF;
    spi_write_blocking(spi_hw, &final_clock, 1);

    return true;
}

void sdcard::init_dma(uint16_t *in_buffer, uint16_t *out_buffer)
{
    // get tx channel
    out_dma = dma_channel_get_default_config(0);
    channel_config_set_dreq(&out_dma, spi_get_index(spi_hw) ? DREQ_SPI1_TX : DREQ_SPI0_TX);
    channel_config_set_transfer_data_size(&out_dma, DMA_SIZE_16);
    // get rx channel
    in_dma = dma_channel_get_default_config(1);
    channel_config_set_dreq(&in_dma, spi_get_index(spi_hw) ? DREQ_SPI1_RX : DREQ_SPI0_RX);
    channel_config_set_transfer_data_size(&in_dma, DMA_SIZE_16);
    channel_config_set_read_increment(&in_dma, false);
    channel_config_set_write_increment(&in_dma, true);

    // configure tx channel
    dma_channel_configure(
        0,
        &out_dma,
        &spi_get_hw(spi_hw)->dr,
        out_buffer,
        SIZE,
        false);
    // configure rx channel
    dma_channel_configure(
        1,
        &in_dma,
        in_buffer,
        &spi_get_hw(spi_hw)->dr,
        SIZE,
        false);
}

bool sdcard::read_sd_dma(uint32_t id, uint16_t *buffer)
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
    while (token != 0xFE)
    {
        spi_read_blocking(spi_hw, 0xFF, &token, 1);
    }

    // dma read
    spi_set_format(spi_hw, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    static uint16_t dummy = 0xFFFF;
    dma_channel_config tx_c = dma_channel_get_default_config(0);
    channel_config_set_transfer_data_size(&tx_c, DMA_SIZE_16);
    channel_config_set_read_increment(&tx_c, false);
    channel_config_set_dreq(&tx_c, spi_get_index(spi_hw) ? DREQ_SPI1_TX : DREQ_SPI0_TX);
    dma_channel_configure(0, &tx_c, &spi_get_hw(spi_hw)->dr, &dummy, SIZE, false);

    dma_channel_set_write_addr(1, buffer, false);
    dma_channel_set_trans_count(1, SIZE, false);

    dma_start_channel_mask((1u << 0) | (1u << 1));
    dma_channel_wait_for_finish_blocking(1);

    spi_set_format(spi_hw, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    // read and discard 2 byte crc
    uint8_t crc[2];
    if (spi_read_blocking(spi_hw, 0xFF, crc, 2) != 2)
    {
        gpio_put(cs, 1);
        printf("read_sd error: crc\n");
        return false;
    }
    gpio_put(cs, 1);

    // tail clock
    uint8_t final_clock = 0xFF;
    spi_write_blocking(spi_hw, &final_clock, 1);

    return true;
}

bool sdcard::write_sd_dma(uint32_t id, uint16_t *buffer)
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

    // dma write
    spi_set_format(spi_hw, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    dma_channel_set_read_addr(0, buffer, false);
    dma_channel_set_trans_count(0, SIZE, true);
    dma_channel_wait_for_finish_blocking(0);
    spi_set_format(spi_hw, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    // send 2 byte crc
    uint8_t dummy_crc[2] = {0xFF, 0xFF};
    spi_write_blocking(spi_hw, dummy_crc, 2);

    uint8_t response = 0xFF;
    for (int i = 0; i < 64; i++)
    {
        spi_read_blocking(spi_hw, 0xFF, &response, 1);
        if (response != 0xFF)
        {
            break;
        }
    }

    // wait for sd card to finish writing
    uint8_t busy = 0x00;
    while (busy == 0x00)
    {
        spi_read_blocking(spi_hw, 0xFF, &busy, 1);
    }

    gpio_put(cs, 1);

    // tail clock, extra cycles
    uint8_t final_clock = 0xFF;
    spi_write_blocking(spi_hw, &final_clock, 1);

    return true;
}
