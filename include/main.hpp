#include "buffer.hpp"
#include "sdcard.hpp"
#include "i2s.hpp"
#include <stdio.h>

#define BAUDRATE 1000000
#define SPI_SCK 30
#define SPI_MISO 32
#define SPI_MOSI 31
#define SPI_CS 29
#define SPI_HW spi1

#define PIO_DATA 27
#define PIO_SCK 28

extern "C" int main();