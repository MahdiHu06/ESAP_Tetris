#pragma once

#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <stdio.h>

#define RATE 44100
#define BIT_SIZE 16
#define MONO_OR_STEREO 1 // 1 for mono 2 for stereo
#define BYTES_PER_SECOND (RATE * BIT_SIZE / 8 * MONO_OR_STEREO)
#define AUDIO_LENGTH 25.67
#define SIZE ((int)(AUDIO_LENGTH * BYTES_PER_SECOND))

class buffer
{
public:
    buffer();

    // 16 bits for 16bit audio format
    uint16_t in_buffer[SIZE / 2 + 22]; // 44 = 22 uint16 for header
    uint16_t out_buffer[SIZE / 2 + 22];

private:
};