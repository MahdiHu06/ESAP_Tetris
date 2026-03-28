#ifndef ENGINE_H
#define ENGINE_H

#define BOARD_H 20
#define BOARD_W 10
#define MAX_CELLS (BOARD_H * BOARD_W)
#define SHAPE_COUNT 7

typedef struct {
    int cells[4][4];
    int width;
    int height;
} Shape;

typedef struct {
    int c[BOARD_H][BOARD_W];
} Grid;

typedef struct {
    int x, y, rot, type;
} Piece;

typedef struct{
        int score, lines;

        Grid grid;
        Piece cur;
        int nxt_type;
        uint32_t rng;

        int gravity_rst;
        int gravity;
        int alive;
} State;

#endif