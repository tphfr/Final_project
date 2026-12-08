#ifndef COLORS_H
#define COLORS_H
#include "raylib.h"

enum GameColor { COLOR_RED, COLOR_BLUE, COLOR_GREEN, COLOR_YELLOW, COLOR_WHITE, COLOR_BLACK };
// Converts a game color for drawing.
Color toRaylibColor(GameColor c);
// Returns the display name of a game color.
const char* colorName(GameColor c);
#endif
