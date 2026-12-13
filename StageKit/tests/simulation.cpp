#include "../Game.h"
#include <cstdio>
#include <cstdlib>
#include <limits>

using namespace StageKit;

#define check(expr)                                                                                     \
    do {                                                                                                \
        if (!(expr)) {                                                                                  \
            std::fprintf(stderr, "simulation.cpp:%d failed %s\n", __LINE__, #expr);                     \
            std::exit(1);                                                                               \
        }                                                                                               \
    } while (false)

static void timing() {
    for (int fps : {24, 30, 59, 60, 90, 120, 144, 240}) {
        Clock clock;
        int ticks = 0;
        for (int frame = 0; frame < fps; ++frame) {
            clock.update(1.0 / fps, [&](float dt) {
                check(dt == float(Clock::step));
                ++ticks;
            });
        }
        check(ticks == 120);
        check(std::abs(clock.carry) < 1e-8);
    }

    FixedClock<60> clock;
    int ticks = 0;
    auto count = [&](float dt) {
        check(dt == float(1. / 60));
        ++ticks;
    };
    clock.update(-1, count);
    clock.update(std::numeric_limits<double>::quiet_NaN(), count);
    clock.update(0, count);
    check(ticks == 0);
    clock.update(5, count); // Stall capped at 125 ms, or 7.5 steps.
    check(ticks == 7);
    clock.reset();
    clock.update(clock.step * .5, count);
    check(ticks == 7);
    clock.update(clock.step * .5, count);
    check(ticks == 8);
}

static void controls() {
    Input input;
    check(len(input.direction()) == 0);
    input.left = input.up = true;
    V move = input.direction();
    check(move.x < 0 && move.z < 0 && std::abs(len(move) - 1) < 1e-6);
    input.right = input.down = true;
    check(len(input.direction()) == 0);

    Clock clock;
    input.primary = input.dash = input.burst = true;
    int held = 0, taps = 0;
    auto tick = [&](float) {
        held += input.primary;
        taps += input.dash && input.burst;
        input.consumed();
    };
    clock.update(Clock::step * .25, tick);
    check(input.dash && input.burst);
    clock.update(Clock::step * 2.75, tick);
    check(held == 3 && taps == 1 && !input.dash && !input.burst);
}

static void floorAndEffects() {
    Stage floor{-3, 4, -1, 8};
    V p = floor.clampToFloor({7, 5, -2});
    check(p.x == 4 && p.y == 0 && p.z == -1);
    check(!floor.outside(p));
    check(floor.outside({5, 3, 1}) && !floor.outside({5, 3, 1}, 1));
    check(distance({2, 1, 1}, {-1, 70, 5}) == 5);
    float timer = .5f;
    check(decay(timer, .25f) == .25f && decay(timer, .4f) == 0);

    std::vector<int> ids{1, 2, 3, 4, 5};
    process(ids, [](int &id) {
        ++id;
        return id % 2 == 0;
    });
    check(ids == std::vector<int>({3, 5}));

    Dice a{17}, b{17};
    for (int i = 0; i < 100; ++i) {
        float x = a.next();
        check(x >= 0 && x < 1 && x == b.next());
    }
    Effects fx;
    fx.limit = 2;
    fx.pop({0, 4, 0}, 0x123456, 5);
    check(fx.bits.size() == 2);
    fx.bits[0].p.y = -2;
    fx.tick(.01f);
    check(fx.bits.size() == 1 && fx.bits[0].age == .01f);
    fx.tick(1.f);
    check(fx.bits.empty());
}

int main() {
    timing();
    controls();
    floorAndEffects();
    std::puts("StageKit simulation checks passed.");
}
