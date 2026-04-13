#pragma once

#include <SPI.h>
#include "ESP_I2S.h"
#include "sdcard.h"

extern uint8_t *wavBuffer;
extern size_t wavBufferSize;
extern size_t wavOffset;
const size_t CHUNK_SIZE = 1024;

extern I2SClass I2S;

void playWav();