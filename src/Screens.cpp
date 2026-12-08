// TODO (UI person)
#include "Screens.h"
#include "Bomb.h"
#include "ScoreBoard.h"
#include "UiHelpers.h"

// Draws the main menu and highlights the selection.
void drawMenu(int selectedItem) {
    const char* items[] = {"Start", "Best Times", "Quit"};
    DrawText("Bomb Defusal", 60, 50, 42, BLACK);
    for (int i = 0; i < 3; i++) {
        DrawText(items[i], 60, 130 + i * 50, 28, i == selectedItem ? BLUE : BLACK);
    }
}

// Draws the round status and its modules.
void drawBomb(const Bomb& bomb) {
    const Timer& timer = bomb.getTimer();
    const BombInfo& info = bomb.getInfo();
    DrawText(TextFormat("Time %02d:%02d", timer.getMinutes(), timer.getSecondsPart()),
             60, 35, 32, BLACK);
    Vector2 light = {280, 52};
    drawLight(light, 12, toRaylibColor(info.getLightColor()));
    DrawText(TextFormat("Serial %s", info.getSerial().getText().c_str()), 60, 80, 24, BLACK);
    DrawText(TextFormat("Strikes %d/%d", bomb.getStrikes(), bomb.getMaxStrikes()),
             60, 115, 24, BLACK);
    DrawText("TAB Manual   R Restart   ESC Menu", 730, 45, 22, BLACK);
    for (int i = 0; i < bomb.getModuleCount(); i++) {
        bomb.getModule(i)->draw(bomb.getModuleArea(i));
    }
}

// Draws the facts and module rules at the given scroll position.
void drawManual(const Bomb& bomb, int scroll) {
    const BombInfo& info = bomb.getInfo();
    DrawText("Manual", 60, 45, 36, BLACK);
    DrawText("Up/Down Scroll   TAB Bomb", 730, 45, 22, BLACK);
    DrawText(TextFormat("Serial %s uses uppercase letters (L) and digits (D) in LLDLDD order.",
                        info.getSerial().getText().c_str()), 60, 95, 22, BLACK);
    DrawText(TextFormat("Timer light: %s. Modules may use it in their rules.",
                        colorName(info.getLightColor())), 60, 125, 22, BLACK);
    int y = 175;
    BeginScissorMode(60, 175, WINDOW_WIDTH - 120, WINDOW_HEIGHT - 195);
    for (int i = 0; i < bomb.getModuleCount(); i++) {
        const Module* module = bomb.getModule(i);
        if (scroll == 0) {
            DrawText(module->getName().c_str(), 60, y, 26, BLACK);
            y += 32;
        } else scroll--;
        std::string rules = module->getManualText();
        std::string::size_type start = 0;
        while (start < rules.size()) {
            std::string::size_type end = rules.find('\n', start);
            if (scroll == 0) {
                DrawText(rules.substr(start, end - start).c_str(), 80, y, 22, BLACK);
                y += 28;
            } else scroll--;
            if (end == std::string::npos) break;
            start = end + 1;
        }
        y += 16;
    }
    EndScissorMode();
}

// Draws the remaining time and score name.
void drawWin(float timeLeft, const std::string& nameBeingTyped) {
    DrawText("Bomb defused", 60, 50, 42, DARKGREEN);
    DrawText(TextFormat("%.2f seconds left", timeLeft), 60, 110, 26, BLACK);
    DrawText("Type your name and press Enter to save.", 60, 160, 24, BLACK);
    DrawText(TextFormat("Name: %s", nameBeingTyped.c_str()), 60, 200, 24, BLACK);
}

// Draws the loss message.
void drawExploded() {
    DrawText("Bomb exploded", 60, 50, 42, MAROON);
    DrawText("R Restart   ESC Menu", 60, 115, 24, BLACK);
}

// Draws the saved scores.
void drawScores(const ScoreBoard& scores) {
    DrawText("Best Times", 60, 50, 42, BLACK);
    DrawText("ESC Menu", 730, 50, 22, BLACK);
    if (scores.getCount() == 0) DrawText("No scores yet.", 60, 115, 24, BLACK);
    for (int i = 0; i < scores.getCount(); i++) {
        DrawText(TextFormat("%d. %s   %.2f s", i + 1, scores.getName(i).c_str(),
                            scores.getSeconds(i)), 60, 115 + i * 35, 24, BLACK);
    }
}
