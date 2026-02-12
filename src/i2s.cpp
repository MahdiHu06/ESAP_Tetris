#include "i2s.h"

void i2s_driver::init_pio()
{
    pio_gpio_init(pio, data_pin);    // audio data
    pio_gpio_init(pio, sck_pin);     // clock
    pio_gpio_init(pio, sck_pin + 1); // left/right

    pio_sm_set_consecutive_pindirs(pio, sm, data_pin, 1, true);
    pio_sm_set_consecutive_pindirs(pio, sm, sck_pin, 2, true);

    // get i2s.pio config
    pio_sm_config c = i2s_program_get_default_config(offset);

    // Map Pins
    sm_config_set_out_pins(&c, data_pin, 1);
    sm_config_set_sideset_pins(&c, sck_pin);

    // Configure Shifting
    sm_config_set_out_shift(&c, false, true, 32);
    sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);

    // clock divider
    float system_clock = clock_get_hz(clk_sys);
    // Frequency = SampleRate * 16 bits * 2 channels * 2 cycles-per-bit
    float div = system_clock / (sample_rate * 16 * 2 * 2);
    sm_config_set_clkdiv(&c, div);

    pio_sm_init(pio, sm, offset, &c);
    // pio_sm_set_enabled(pio, sm, true);
}

// TODO: implement the following

void i2s_driver::init_dma()
{
}