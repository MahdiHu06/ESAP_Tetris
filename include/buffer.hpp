#pragma once

#include "hardware/spi.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <stdio.h>

class buffer
{
public:
    buffer();

    uint8_t in_buffer[16000];
    uint8_t out_buffer[16000];

private:
};