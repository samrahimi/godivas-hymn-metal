#pragma once

#include "Skin.h"
#include "../../Scene.h"

namespace StageKit::Animation {
// Compose with the current scene transform. Wrap in push()/pop() for a single prop.
inline void apply(Mat local) {
    auto m = simd_mul(Mat{cur.x, cur.y, cur.z, cur.p}, local);
    cur = {m.columns[0], m.columns[1], m.columns[2], m.columns[3]};
}
} // namespace StageKit::Animation
