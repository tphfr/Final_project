#ifndef GAME_H
#define GAME_H
#include "Bomb.h"
#include "ScoreBoard.h"
#include "Settings.h"

enum GameState { STATE_MENU, STATE_PLAYING, STATE_MANUAL, STATE_WON, STATE_EXPLODED, STATE_SCORES };

// Owns the round and coordinates input, updates, and drawing.
class Game {
public:
    // Loads settings and saved scores.
    Game();
    // Deletes the current round.
    ~Game();
    // Runs the window until the player quits.
    void run();
private:
    // Prevents copying the owned bomb pointer.
    Game(const Game&);
    // Prevents assignment of the owned bomb pointer.
    Game& operator=(const Game&);
    // Starts a new round with the loaded settings.
    void startRound();
    // Routes input and updates to the current state.
    void update(float dt);
    // Handles main menu navigation.
    void updateMenu();
    // Handles clicks and advances the round.
    void updatePlaying(float dt);
    // Handles manual scrolling and advances the round.
    void updateManual(float dt);
    // Updates the countdown and checks for the end of the round.
    void updateBomb(float dt);
    // Reads and saves the score name.
    void updateWon();
    // Handles returning from the exploded screen.
    void updateExploded();
    // Handles returning from the scores screen.
    void updateScores();
    // Draws the current screen.
    void draw() const;
    Settings settings_;
    ScoreBoard scores_;
    Bomb* bomb_;
    GameState state_;
    int selectedItem_;
    int scroll_;
    bool quitting_;
    std::string name_;
};
#endif
