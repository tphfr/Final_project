// TODO (UI person)
#ifndef SCREENS_H
#define SCREENS_H
#include <string>

class Bomb;
class ScoreBoard;

// Draws the main menu and highlights the selection.
void drawMenu(int selectedItem);
// Draws the round status and its modules.
void drawBomb(const Bomb& bomb);
// Draws the facts and module rules at the given scroll position.
void drawManual(const Bomb& bomb, int scroll);
// Draws the remaining time and score name.
void drawWin(float timeLeft, const std::string& nameBeingTyped);
// Draws the loss message.
void drawExploded();
// Draws the saved scores.
void drawScores(const ScoreBoard& scores);
#endif
