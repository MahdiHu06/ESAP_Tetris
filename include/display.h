#pragma once

#include <TFT_eSPI.h>
#include <SPI.h>
#include "logic.h"

#define BLOCK_SIZE 14
#define OFFSET_X 80
#define OFFSET_Y 20
#define UI_LEFT_MARGIN 260

extern TFT_eSPI tft;

/// @brief Renders game board and pieces
/// @param s Game state
void drawGame(State *s);

/// @brief Renders score, next piece, UI
/// @param s Game state
void drawUI(State *s);
