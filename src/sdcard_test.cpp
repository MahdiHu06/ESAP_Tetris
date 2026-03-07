#include "main.hpp"

#define BAUDRATE 1000000
#define SPI_SCK 30
#define SPI_MISO 32
#define SPI_MOSI 31
#define SPI_CS 29
#define SPI_HW spi1

extern "C" int main()
{
    stdio_init_all();

    sdcard sdinst0(SPI_CS, SPI_MOSI, SPI_MISO, SPI_SCK, BAUDRATE, SPI_HW);

    sdinst0.init_spi();
    printf("successful init\n");

    uint16_t result[SIZE / 2];

    uint32_t id = 100;

    uint16_t data[SIZE / 2];
    for (int i = 0; i < SIZE / 2; i++)
    {
        data[i] = i % 256;
    }
    while (1)
    {
        if (sdinst0.write_sd(id, data) != true)
        {
            printf("write sd error\n");
        }
        printf("successful write\n");

        sleep_ms(2000);

        if (sdinst0.read_sd(id, result) != true)
        {
            printf("read sd error\n");
        }
        for (int i = 0; i < SIZE / 2; i++)
        {
            if (result[i] != data[i])
                printf("%d should be %d\n", result[i], i % 256);
            else
                printf("%d\n", result[i]);
        }
        printf("successful read\n");

        sleep_ms(2000);
    }

    return 0;
}