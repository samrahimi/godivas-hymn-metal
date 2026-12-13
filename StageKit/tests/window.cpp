#include <StageKit/Scene.h>
#include <StageKit/Window.h>
#include <cassert>

class TestWindow final : public StageKit::Application {
  public:
    int updates = 0, draws = 0, overlays = 0;

    void frame(int i) override {
        if (i == 0) dispatchKey(124, true);
        if (i >= 8 && updates > 0) quit();
    }
    void tick(float dt) override {
        assert(dt == float(StageKit::Clock::step) && movementKeys().right);
        ++updates;
    }
    void draw() override {
        StageKit::ball({0, 2, 0}, 1, 0x54dbc9);
        ++draws;
    }
    void paintUI(CGContextRef) override { ++overlays; }
};

int main() {
    TestWindow test;
    int result = StageKit::runWindow(test, "StageKit test", {}, 640, true);
    assert(result == 0 && test.updates > 0 && test.draws >= 8 && test.overlays == test.draws);
    std::puts("Live window test passed.");
}
