#include "Game.h"
#include <cstdlib>
#include <ctime>

// Seeds the random generator and starts the game.
int main() {
    srand(unsigned(time(0)));
    Game game;
    game.run();
    return 0;
}
