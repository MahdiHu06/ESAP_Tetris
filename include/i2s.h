#include "i2s.pio.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"

class i2s_driver
{
public:
    i2s_driver(PIO in_pio, uint in_sm, uint in_offset, uint in_data_pin, uint in_sck_pin, float in_sample_rate)
    {
        pio = in_pio;
        sm = in_sm;
        offset = in_offset;
        data_pin = in_data_pin;
        sck_pin = in_sck_pin;
        sample_rate = in_sample_rate;
    };

    PIO pio;
    uint sm;
    uint offset;
    uint data_pin;
    uint sck_pin;
    float sample_rate;

    /// @brief initializes pio and clock divider
    void init_pio();

    /// @brief initializes pio dma
    void init_dma();

private:
};