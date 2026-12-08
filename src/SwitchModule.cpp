// TODO (modules person)
#include "SwitchModule.h"
#include "UiHelpers.h"

// Starts the placeholder unsolved.
SwitchModule::SwitchModule(const BombInfo&) : solved_(false) {}

// Advances the placeholder, which has no timed actions.
void SwitchModule::update(float) {}

// Solves the placeholder when clicked.
void SwitchModule::handleClick(Vector2 mouse, Rectangle area) {
    if (CheckCollisionPointRec(mouse, area)) solved_ = true;
}

// Draws the labeled placeholder.
void SwitchModule::draw(Rectangle area) const {
    drawButton(area, getName().c_str(), solved_ ? GREEN : LIGHTGRAY);
}

// Reports whether the placeholder was clicked.
bool SwitchModule::isSolved() const {
    return solved_;
}

// Returns the module name.
std::string SwitchModule::getName() const {
    return "Switch Module";
}

// Returns the placeholder rule.
std::string SwitchModule::getManualText() const {
    return "Click the module once to solve it.";
}
