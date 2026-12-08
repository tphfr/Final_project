// TODO (modules person)
#include "WireModule.h"
#include "UiHelpers.h"

// Starts the placeholder unsolved.
WireModule::WireModule(const BombInfo&) : solved_(false) {}

// Advances the placeholder, which has no timed actions.
void WireModule::update(float) {}

// Solves the placeholder when clicked.
void WireModule::handleClick(Vector2 mouse, Rectangle area) {
    if (CheckCollisionPointRec(mouse, area)) solved_ = true;
}

// Draws the labeled placeholder.
void WireModule::draw(Rectangle area) const {
    drawButton(area, getName().c_str(), solved_ ? GREEN : LIGHTGRAY);
}

// Reports whether the placeholder was clicked.
bool WireModule::isSolved() const {
    return solved_;
}

// Returns the module name.
std::string WireModule::getName() const {
    return "Wire Module";
}

// Returns the placeholder rule.
std::string WireModule::getManualText() const {
    return "Click the module once to solve it.";
}
