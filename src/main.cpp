#include "main.hpp"

#define BAUDRATE 12500000
#define BYTES_PER_PACKET 512

sdcard sdinst0(28, 27, 25, 26, BAUDRATE, spi1);

extern "C" int main()
{
    stdio_init_all();

    sdinst0.init_spi();
    while (1)
    {
        uint8_t result[BYTES_PER_PACKET];

        uint32_t id = 0x00002000;

        uint8_t data[BYTES_PER_PACKET];
        for (int i = 0; i < BYTES_PER_PACKET; i++)
        {
            data[i] = i;
        }

        if (sdinst0.write_sd(id, data) != true)
        {
            printf("write sd error\n");
        }

        sleep_ms(2000);

        if (sdinst0.read_sd(id, result) != true)
        {
            printf("read sd error\n");
        }
        for (int i = 0; i < BYTES_PER_PACKET; i++)
        {
            printf("%d\n", result[i]);
        }
        sleep_ms(2000);
    }

    return 0;
}