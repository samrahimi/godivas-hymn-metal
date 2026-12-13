#pragma once

#include "Atlas.h"
#include "Game.h"
#include <CoreGraphics/CGContext.h>
#include <array>

namespace StageKit {

// A window drives one application on the main thread. Game logic can also call
// tick directly in a test or replay without starting AppKit or creating a GPU.
class Application {
  public:
    virtual ~Application() = default;

    virtual void start() {}
    virtual void frame(int index) { (void)index; } // Before a frame's zero or more ticks.
    virtual void tick(float seconds) = 0;
    virtual void draw() = 0;              // Called after reset(simulatedSeconds).
    virtual void paintUI(CGContextRef) {} // Top-left origin, 1600 x 900 logical points.

    virtual void focus(bool) {}
    virtual void key(int, bool, bool) {}                 // macOS virtual key code, down, repeat.
    virtual bool pointer(float, float) { return false; } // Return true for a pointing hand.
    virtual void button(int, bool) {}                    // 0 left, 1 right, then down/up.
    virtual void scroll(float) {}

    bool held(int code) const { return code >= 0 && code < int(keys.size()) && keys[code]; }
    // The four arrows and physical WASD keys. Actions remain game-defined.
    Input movementKeys() const {
        Input input;
        input.up = held(13) || held(126);
        input.down = held(1) || held(125);
        input.left = held(0) || held(123);
        input.right = held(2) || held(124);
        return input;
    }
    // Keyboard events and scripted inputs take the same path.
    void dispatchKey(int code, bool down, bool repeat = false) {
        if (code < 0 || code >= int(keys.size())) return;
        keys[code] = down;
        key(code, down, repeat);
    }
    void releaseKeys() { keys.fill(false); }
    void resetClock() { resetPending = true; } // Discard backlog on resume/restart.
    void quit() { finished = true; }

  private:
    friend struct WindowLoop;
    std::array<bool, 128> keys{};
    bool resetPending = false;
    bool finished = false;
};

// Call on the main thread. The caller owns the application for the entire run.
int runWindow(Application &app, const char *title, const AtlasConfig &atlas = {}, int width = 1600,
              bool keepRunningInBackground = false);

} // namespace StageKit
