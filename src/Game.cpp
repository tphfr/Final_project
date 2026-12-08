#include "Game.h"
#include "Screens.h"

// Loads settings and saved scores.
Game::Game() : bomb_(0), state_(STATE_MENU), selectedItem_(0), scroll_(0), quitting_(false) {
    scores_.load();
}

// Deletes the current round.
Game::~Game() {
    delete bomb_;
}

// Runs the window until the player quits.
void Game::run() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Bomb Defusal");
    SetExitKey(KEY_NULL);
    SetTargetFPS(TARGET_FPS);
    while (!quitting_ && !WindowShouldClose()) {
        update(GetFrameTime());
        draw();
    }
    CloseWindow();
}

// Starts a new round with the loaded settings.
void Game::startRound() {
    delete bomb_;
    bomb_ = new Bomb(float(settings_.getTimerSeconds()), settings_.getMaxStrikes());
    state_ = STATE_PLAYING;
    scroll_ = 0;
    name_.clear();
}

// Routes input and updates to the current state.
void Game::update(float dt) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        state_ = STATE_MENU;
        return;
    }
    if (IsKeyPressed(KEY_R) &&
        (state_ == STATE_PLAYING || state_ == STATE_MANUAL || state_ == STATE_EXPLODED)) {
        startRound();
        return;
    }
    if (IsKeyPressed(KEY_TAB)) {
        if (state_ == STATE_PLAYING) state_ = STATE_MANUAL;
        else if (state_ == STATE_MANUAL) state_ = STATE_PLAYING;
    }
    switch (state_) {
        case STATE_MENU: updateMenu(); break;
        case STATE_PLAYING: updatePlaying(dt); break;
        case STATE_MANUAL: updateManual(dt); break;
        case STATE_WON: updateWon(); break;
        case STATE_EXPLODED: updateExploded(); break;
        case STATE_SCORES: updateScores(); break;
    }
}

// Handles main menu navigation.
void Game::updateMenu() {
    if (IsKeyPressed(KEY_UP)) selectedItem_ = (selectedItem_ + 2) % 3;
    if (IsKeyPressed(KEY_DOWN)) selectedItem_ = (selectedItem_ + 1) % 3;
    if (!IsKeyPressed(KEY_ENTER)) return;
    if (selectedItem_ == 0) startRound();
    else if (selectedItem_ == 1) state_ = STATE_SCORES;
    else quitting_ = true;
}

// Handles clicks and advances the round.
void Game::updatePlaying(float dt) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) bomb_->handleClick(GetMousePosition());
    updateBomb(dt);
}

// Handles manual scrolling and advances the round.
void Game::updateManual(float dt) {
    if (IsKeyPressed(KEY_UP) && scroll_ > 0) scroll_--;
    if (IsKeyPressed(KEY_DOWN)) scroll_++;
    updateBomb(dt);
}

// Updates the countdown and checks for the end of the round.
void Game::updateBomb(float dt) {
    bomb_->update(dt);
    if (bomb_->isExploded()) state_ = STATE_EXPLODED;
    else if (bomb_->isDefused()) state_ = STATE_WON;
}

// Reads and saves the score name.
void Game::updateWon() {
    int key = GetCharPressed();
    while (key != 0) {
        bool letter = (key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z');
        bool digit = key >= '0' && key <= '9';
        if ((letter || digit) && name_.size() < NAME_LIMIT) name_ += char(key);
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !name_.empty()) name_.erase(name_.size() - 1);
    if (IsKeyPressed(KEY_ENTER) && !name_.empty()) {
        scores_.addEntry(name_, bomb_->getTimer().getRemainingSeconds());
        scores_.save();
        state_ = STATE_SCORES;
    }
}

// Leaves restart and menu input to the shared controls.
void Game::updateExploded() {}

// Leaves menu input to the shared controls.
void Game::updateScores() {}

// Draws the current screen.
void Game::draw() const {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    switch (state_) {
        case STATE_MENU: drawMenu(selectedItem_); break;
        case STATE_PLAYING: drawBomb(*bomb_); break;
        case STATE_MANUAL: drawManual(*bomb_, scroll_); break;
        case STATE_WON: drawWin(bomb_->getTimer().getRemainingSeconds(), name_); break;
        case STATE_EXPLODED: drawExploded(); break;
        case STATE_SCORES: drawScores(scores_); break;
    }
    EndDrawing();
}
