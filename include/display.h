#pragma once

#include <TFT_eSPI.h>
#include <SPI.h>
#include "main.hpp"

TFT_eSPI tft = TFT_eSPI();

void drawGame(State *s);
void drawUI(State *s);
