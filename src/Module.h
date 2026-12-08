#ifndef MODULE_H
#define MODULE_H
#include "raylib.h"
#include <string>

// Defines the interface shared by all puzzle modules.
class Module {
public:
    // Allows deletion through a Module pointer.
    virtual ~Module();
    // Advances the module.
    virtual void update(float dt) = 0;
    // Handles a screen-space click inside the supplied area.
    virtual void handleClick(Vector2 mouse, Rectangle area) = 0;
    // Draws the module inside its area.
    virtual void draw(Rectangle area) const = 0;
    // Reports whether the puzzle is solved.
    virtual bool isSolved() const = 0;
    // Returns the module name.
    virtual std::string getName() const = 0;
    // Returns the manual rules with newline-separated lines.
    virtual std::string getManualText() const = 0;
    // Returns and clears the pending strike.
    bool takeStrike();
protected:
    // Records a pending strike.
    void addStrike();
private:
    bool strikePending_ = false;
};
#endif
