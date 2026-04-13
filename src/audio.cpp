#include "audio.h"

I2SClass I2S;

void playWav()
{
    if (wavBuffer == nullptr || wavBufferSize == 0)
        return;

    size_t pcmTotalSize = wavBufferSize - 44;
    const uint8_t *pcmStart = wavBuffer + 44;

    size_t remaining = pcmTotalSize - wavOffset;
    size_t toWrite = (remaining < CHUNK_SIZE) ? remaining : CHUNK_SIZE;

    // Use the I2S object provided by the library
    // cast to uint8_t* as required by the header provided
    I2S.write((uint8_t *)(pcmStart + wavOffset), toWrite);

    wavOffset += toWrite;

    if (wavOffset >= pcmTotalSize)
        wavOffset = 0;
}