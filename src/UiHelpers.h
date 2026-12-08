// TODO (UI person)
#ifndef UI_HELPERS_H
#define UI_HELPERS_H
#include "raylib.h"

// Fills a panel rectangle.
void drawPanel(Rectangle r, Color c);
// Draws a rectangle with a centered label.
void drawButton(Rectangle r, const char* label, Color c);
// Draws a circular indicator.
void drawLight(Vector2 center, float radius, Color c);
// Centers one line of text in a rectangle.
void drawCenteredText(const char* text, Rectangle r, int fontSize, Color c);
#endif
