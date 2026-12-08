// TODO (modules person)
#include "SequenceModule.h"
#include "UiHelpers.h"

// Starts the placeholder unsolved.
SequenceModule::SequenceModule(const BombInfo&) : solved_(false) {}

// Advances the placeholder, which has no timed actions.
void SequenceModule::update(float) {}

// Solves the placeholder when clicked.
void SequenceModule::handleClick(Vector2 mouse, Rectangle area) {
    if (CheckCollisionPointRec(mouse, area)) solved_ = true;
}

// Draws the labeled placeholder.
void SequenceModule::draw(Rectangle area) const {
    drawButton(area, getName().c_str(), solved_ ? GREEN : LIGHTGRAY);
}

// Reports whether the placeholder was clicked.
bool SequenceModule::isSolved() const {
    return solved_;
}

// Returns the module name.
std::string SequenceModule::getName() const {
    return "Sequence Module";
}

// Returns the placeholder rule.
std::string SequenceModule::getManualText() const {
    return "Click the module once to solve it.";
}
