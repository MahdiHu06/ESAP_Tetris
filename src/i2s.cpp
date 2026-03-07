#include "i2s.hpp"

void i2s_driver::init_pio()
{
    offset = pio_add_program(pio, &i2s_program);

    pio_gpio_init(pio, data_pin);    // audio data
    pio_gpio_init(pio, sck_pin);     // bit clock
    pio_gpio_init(pio, sck_pin + 1); // lr clock

    pio_sm_set_consecutive_pindirs(pio, sm, data_pin, 1, true);
    pio_sm_set_consecutive_pindirs(pio, sm, sck_pin, 2, true);

    // get i2s.pio config
    pio_sm_config c = i2s_program_get_default_config(offset);

    // Map Pins
    sm_config_set_out_pins(&c, data_pin, 1);
    sm_config_set_sideset_pins(&c, sck_pin);

    // Configure Shifting
    sm_config_set_out_shift(&c, false, false, 32);
    sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);

    // clock divider
    float system_clock = clock_get_hz(clk_sys);
    // Frequency = SampleRate * 67 cycles per sample
    float div = system_clock / (RATE * 67);
    sm_config_set_clkdiv(&c, div);

    pio_sm_init(pio, sm, offset, &c);
    pio_sm_set_enabled(pio, sm, true);
}

void i2s_driver::init_dma()
{
    // channel to restart dma_chan
    int dma_chain_chan = dma_claim_unused_channel(true);
    // dma_chan
    dma_chan = dma_claim_unused_channel(true);
    dma_channel_config c = dma_channel_get_default_config(dma_chan);

    // 16 bit transfers for 16 bit audio format
    channel_config_set_transfer_data_size(&c, DMA_SIZE_16);
    channel_config_set_read_increment(&c, true);
    channel_config_set_write_increment(&c, false);

    channel_config_set_dreq(&c, pio_get_dreq(pio, sm, true));

    // start dma_chain channel to restart this channel
    channel_config_set_chain_to(&c, dma_chain_chan);

    dma_channel_configure(
        dma_chan,
        &c,
        &pio->txf[sm],
        data_buffer,
        SIZE,
        false);

    // config restart channel
    dma_channel_config c_b = dma_channel_get_default_config(dma_chain_chan);
    channel_config_set_transfer_data_size(&c_b, DMA_SIZE_32);
    channel_config_set_read_increment(&c_b, false);
    channel_config_set_write_increment(&c_b, false);

    // Chain back to Channel A
    channel_config_set_chain_to(&c_b, dma_chan);

    static uint16_t *buffer_ptr = data_buffer;

    dma_channel_configure(
        dma_chain_chan, &c_b,
        &dma_hw->ch[dma_chan].al3_read_addr_trig, // this address is read_addr + trigger
        &buffer_ptr,
        1,
        false);

    dma_hw->ch[dma_chan].ctrl_trig |= 1;

    printf("successful dma init\n");
}

void i2s_driver::init_timer()
{
    int irq_num = timer_hardware_alarm_get_irq_num(timer_hw, 0);
    if (irq_num < 0)
    {
        printf("irq num timer error\n");
        return;
    }

    timer0_hw->inte = (1 << 0);

    // handler
    irq_set_exclusive_handler(irq_num, audio_wrapper);
    irq_set_enabled(irq_num, true);
    timer_hw->alarm[0] = (uint32_t)(timer_hw->timerawl + 1000000 * AUDIO_LENGTH);
    printf("init timer success\n");
}

void i2s_driver::play_audio()
{
    timer_hw->intr = 1 << 0;

    if (dma_channel_is_busy(dma_chan))
    {
        printf("play audio dma busy\n");
        return;
    }

    dma_channel_transfer_from_buffer_now(dma_chan, data_buffer, SIZE);

    timer_hw->alarm[0] = timer_hw->timerawl + 1000000 * AUDIO_LENGTH;
}

void i2s_driver::audio_wrapper()
{
    instance->play_audio();
}