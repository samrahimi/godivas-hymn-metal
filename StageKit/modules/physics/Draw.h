#pragma once
#include "Physics.h"
#include "../../Scene.h"

namespace StageKit::Physics {
// Compose with the active StageKit transform. Pair with push()/pop() around a model.
inline void apply(const Pose &pose) {
    Mat m = simd_mul(Mat{cur.x, cur.y, cur.z, cur.p}, pose.matrix());
    cur = {m.columns[0], m.columns[1], m.columns[2], m.columns[3]};
}
} // namespace StageKit::Physics
