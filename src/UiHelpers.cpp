// TODO (UI person)
#include "UiHelpers.h"

// Fills a panel rectangle.
void drawPanel(Rectangle r, Color c) {
    DrawRectangleRec(r, c);
}

// Draws a rectangle with a centered label.
void drawButton(Rectangle r, const char* label, Color c) {
    drawPanel(r, c);
    drawCenteredText(label, r, 24, BLACK);
}

// Draws a circular indicator.
void drawLight(Vector2 center, float radius, Color c) {
    DrawCircleV(center, radius, c);
}

// Centers one line of text in a rectangle.
void drawCenteredText(const char* text, Rectangle r, int fontSize, Color c) {
    int x = int(r.x + (r.width - MeasureText(text, fontSize)) / 2);
    int y = int(r.y + (r.height - fontSize) / 2);
    DrawText(text, x, y, fontSize, c);
}
