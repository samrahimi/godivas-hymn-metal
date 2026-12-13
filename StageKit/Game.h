#pragma once

#include "Vector.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

namespace StageKit {

// Held directions and primary action survive across ticks. Queue a tap until
// the simulation actually advances, then call consumed() once per tick.
struct Input {
    bool left = false, right = false, up = false, down = false, primary = false;
    bool dash = false, burst = false;

    V direction() const { return norm(V(float(right) - left, 0, float(down) - up)); }
    void consumed() { dash = burst = false; }
};

// Convert wall time into equal simulation steps. Cap catch-up after a stall
// so a suspended window cannot run minutes of physics on its first frame.
template <unsigned Hz> struct FixedClock {
    static_assert(Hz > 0, "Use a positive tick rate");
    static constexpr double step = 1.0 / Hz;
    double carry = 0;

    void reset() { carry = 0; }

    template <class Tick> void update(double elapsed, Tick &&tick) {
        if (!std::isfinite(elapsed) || elapsed <= 0) return;
        carry += std::min(elapsed, .125);
        while (carry + 1.e-10 >= step) {
            carry = std::max(0., carry - step);
            tick(float(step));
        }
    }
};
using Clock = FixedClock<120>;

// Bounds and distances in the horizontal XZ plane. Height is ignored.
struct Stage {
    float xMin = -1, xMax = 1, zMin = -1, zMax = 1;

    V clampToFloor(V p) const { return {std::clamp(p.x, xMin, xMax), 0, std::clamp(p.z, zMin, zMax)}; }
    bool outside(V p, float border = 0) const {
        return p.x < xMin - border || p.x > xMax + border || p.z < zMin - border || p.z > zMax + border;
    }
};
inline V floorPoint(V p) {
    return {p.x, 0, p.z};
}
inline float distance(V a, V b) {
    return len(floorPoint(a - b));
}
inline float decay(float &value, float by) {
    return value = std::max(0.f, value - by);
}

// Keep a separate generator per world or effect for repeatable replays.
struct Dice {
    std::uint32_t state = 92;

    float next() {
        state = state * 1664525u + 1013904223u;
        return (state >> 8) * (1.f / 16777216);
    }
    float range(float a, float z) { return mix(a, z, next()); }
};

// Update each element once and keep survivors in order. Return true from
// update to remove an item. The callback may edit the item but not resize group.
template <class T, class Update> void process(std::vector<T> &group, Update &&update) {
    auto kept = group.begin();
    for (auto it = group.begin(); it != group.end(); ++it) {
        if (update(*it)) continue;
        if (kept != it) *kept = std::move(*it);
        ++kept;
    }
    group.erase(kept, group.end());
}

struct Particle {
    V p, v;
    unsigned color;
    float age, life, radius, gravity;
};

struct Effects {
    std::vector<Particle> bits;
    Dice dice;
    std::size_t limit = 600;

    void pop(V p, unsigned color, int n, float strength = 1, float radius = .085f) {
        for (int i = 0; i < n && bits.size() < limit; ++i) {
            V vel{dice.range(-6, 6), dice.range(-2, 9), dice.range(-6, 6)};
            bits.push_back({p, vel * strength, color, 0, dice.range(.21, .58),
                            radius * dice.range(.5, 1.33), 16 * strength});
        }
    }
    void tick(float dt) {
        process(bits, [dt](Particle &q) {
            q.p += q.v * dt;
            q.v.y -= q.gravity * dt;
            q.age += dt;
            return q.age > q.life || q.p.y < 0;
        });
    }
};

} // namespace StageKit
