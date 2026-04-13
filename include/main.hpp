#pragma once

#include <SPI.h>
#include <ESP_I2S.h>
// #include <ESP_NOW.h>
#include "sdcard.h"
#include "display.h"
#include "logic.h"
#include "audio.h"

#define BOARD_W 10
#define BOARD_H 20
#define rep(i, a, b) for (int i = (a); i < (b); i++)
#define min(a, b) ((a) < (b) ? (a) : (b))

// pin Definitions
#define PIN_DOWN 34
#define PIN_ROT 35
#define PIN_LEFT 36
#define PIN_RIGHT 39
#define PIN_START 32
#define ACTIVE_STATE HIGH

#define BLOCK_SIZE 11
#define OFFSET_X 20
#define OFFSET_Y 10
#define UI_LEFT_MARGIN 160

// delay for how long to hold down button to trigger auto move
#define DAS_DELAY 250
#define ARR_DELAY 50
