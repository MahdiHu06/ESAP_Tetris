#ifndef HEURISTIC_H
#define HEURISTIC_H

#include "engine.h"

void grid_to_flat(Grid *g, int *flat);
void bitmask_to_shape(int bitmask, Shape *out);
void choose_bottom3(int *board, Shape shapes[SHAPE_COUNT], int bot3[3]);

#endif