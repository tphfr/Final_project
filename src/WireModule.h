// TODO (modules person)
#ifndef WIRE_MODULE_H
#define WIRE_MODULE_H
#include "Module.h"
#include "BombInfo.h"

// Provides a clickable placeholder for the wire puzzle.
class WireModule : public Module {
public:
    // Starts the placeholder unsolved.
    WireModule(const BombInfo& info);
    // Advances the placeholder.
    void update(float dt) override;
    // Solves the placeholder when clicked.
    void handleClick(Vector2 mouse, Rectangle area) override;
    // Draws the labeled placeholder.
    void draw(Rectangle area) const override;
    // Reports whether the placeholder was clicked.
    bool isSolved() const override;
    // Returns the module name.
    std::string getName() const override;
    // Returns the placeholder rule.
    std::string getManualText() const override;
private:
    bool solved_;
};
#endif
