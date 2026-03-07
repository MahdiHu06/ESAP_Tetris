#include "i2s.pio.h"
#include "hardware/pio.h"
#include "hardware/clocks.h"
#include "hardware/dma.h"
#include <string.h>
#include <stdio.h>
#include <math.h>

#include "buffer.hpp"

// 44 byte header from .wav file
// lowkey not used, this is just for my own reference
// screw compile time
typedef struct
{
    char chunk_id[4];         // byte 1-4
    uint32_t chunk_size;      // byte 5-8
    char format[4];           // byte 9-12
    char subchunk1_id[4];     // byte 13-16
    uint32_t subchunk1_size;  // 17-20
    uint16_t audio_format;    // 21-22
    uint16_t num_channels;    // 23-24
    uint32_t sample_rate;     // 25-28
    uint32_t byte_rate;       // 29-32
    uint16_t block_align;     // 33-34
    uint16_t bits_per_sample; // 35-36
    char subchunk2_id[4];     // 37-40
    uint32_t subchunk2_size;  // 41-44
} wav_header_t;

class i2s_driver
{
public:
    i2s_driver(PIO in_pio, uint in_sm, uint in_offset, uint in_data_pin, uint in_sck_pin, uint16_t buffer[SIZE / 2 + 22])
    {
        pio = in_pio;
        sm = in_sm;
        offset = in_offset;
        data_pin = in_data_pin;
        sck_pin = in_sck_pin;

        memcpy(data_buffer, &buffer[22], SIZE);
    };

    PIO pio = 0;
    uint sm = 0;
    uint offset;
    uint data_pin;
    uint sck_pin;

    int dma_chan;

    uint16_t data_buffer[SIZE / 2];

    /// @brief initializes pio and clock divider
    void init_pio();

    /// @brief initializes pio dma
    void init_dma();

    /// @brief initializes timer
    void init_timer();

    /// @brief loads audio buffer into pio buffer
    void play_audio();

    /// @brief wrapper for play_audio func
    static void audio_wrapper();

private:
    static i2s_driver *instance;
};