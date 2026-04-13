#pragma once

#include <SPI.h>
#include "sdcard.h"

size_t wavOffset = 0;
const size_t CHUNK_SIZE = 1024;

void playWav();