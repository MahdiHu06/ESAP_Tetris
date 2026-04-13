#pragma once

#include <TFT_eSPI.h>
#include <SPI.h>
#include "main.hpp"
#include "logic.h"

TFT_eSPI tft = TFT_eSPI();

void drawGame(State *s);
void drawUI(State *s);
