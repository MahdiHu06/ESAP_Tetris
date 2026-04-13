#include "audio.h"

void playWav()
{
    if (wavBuffer == nullptr || wavBufferSize == 0)
        return;

    size_t pcmTotalSize = wavBufferSize - 44;
    const uint8_t *pcmStart = wavBuffer + 44;

    size_t remaining = pcmTotalSize - wavOffset;
    size_t toWrite = (remaining < 1024) ? remaining : 1024;

    I2S.write(pcmStart + wavOffset, toWrite);
    wavOffset += toWrite;

    if (wavOffset >= pcmTotalSize)
        wavOffset = 0;
}