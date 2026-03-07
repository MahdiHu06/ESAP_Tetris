#include "main.hpp"

// pio can either do 0-31 or 16-47
#define PIO_DATA 27
#define PIO_SCK 28
#define AUDIO_REG 100 // change this to valid address

#define REG_ADDR

// extern "C" int main()
// {
//     stdio_init_all();

//     uint16_t audio[SIZE / 2 + 22];

//     sdcard sdinst0(SPI_CS, SPI_MOSI, SPI_MISO, SPI_SCK, BAUDRATE, SPI_HW);

//     if (sdinst0.read_sd(AUDIO_REG, audio) != true)
//     {
//         printf("read sd error\n");
//     }

//     i2s_driver i2s(0, 0, 0, PIO_DATA, PIO_SCK, audio);
//     i2s.init_pio();
//     i2s.init_dma();

//     for (;;)
//     {
//     }

//     return 0;
// }