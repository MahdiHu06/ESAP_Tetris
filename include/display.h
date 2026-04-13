#pragma once

#include <TFT_eSPI.h>
#include <SPI.h>
#include "logic.h"

#define BLOCK_SIZE 11
#define OFFSET_X 20
#define OFFSET_Y 10
#define UI_LEFT_MARGIN 160

extern TFT_eSPI tft;

void drawGame(State *s);
void drawUI(State *s);
