#include "main.hpp"

#define BAUDRATE 1000000
#define BYTES_PER_PACKET 512

extern "C" int main()
{
    stdio_init_all();

    sdcard sdinst0(28, 27, 25, 26, BAUDRATE, spi1);

    sdinst0.init_spi();
    printf("successful init\n");

    uint8_t result[BYTES_PER_PACKET];

    uint32_t id = 100;

    uint8_t data[BYTES_PER_PACKET];
    for (int i = 0; i < BYTES_PER_PACKET; i++)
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

        // if (sdinst0.read_sd(id, result) != true)
        // {
        //     printf("read sd error\n");
        // }
        // for (int i = 0; i < BYTES_PER_PACKET; i++)
        // {
        //     if (result[i] != data[i])
        //         printf("%d should be %d\n", result[i], i % 256);
        //     else
        //         printf("%d\n", result[i]);
        // }
        // printf("successful read\n");

        // sleep_ms(2000);
    }

    return 0;
}