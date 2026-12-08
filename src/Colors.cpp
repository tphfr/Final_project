#include "Colors.h"

// Converts a game color for drawing.
Color toRaylibColor(GameColor c) {
    const Color colors[] = {RED, BLUE, GREEN, YELLOW, WHITE, BLACK};
    return colors[c];
}

// Returns the display name of a game color.
const char* colorName(GameColor c) {
    const char* names[] = {"Red", "Blue", "Green", "Yellow", "White", "Black"};
    return names[c];
}
