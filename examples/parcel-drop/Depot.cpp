// Lift a printed crate with IK. Release it to Jolt. Seek to any point in the take.
#include "Machine.h"
#include <StageKit/Offline.h>
#include <StageKit/modules/animation/Animation.h>
#include <StageKit/modules/mesh/Mesh.h>
#include <StageKit/modules/physics/Draw.h>

using namespace StageKit;
using namespace StageKit::Animation;

struct Depot {
    static constexpr float release = 2, duration = 5;
    static constexpr V grip{0, .66f, 0};
    const Meshes::Mesh crate{Meshes::loadOBJ("StageKit/modules/mesh/assets/parcel.obj")};
    const Meshes::Texture decal{"StageKit/modules/mesh/assets/parcel.png"};

    Skeleton arm;
    int shoulder = arm.add(-1, {{-2.32, .93, 0}});
    int elbow = arm.add(shoulder, {{2.08, 0, 0}});
    int wrist = arm.add(elbow, {{2.32, 0, 0}});
    Track<V> path{{0, {-.78, 1.68, 0}, Interpolation::Smooth},
                  {.82f, {-.47, 2.48, 0}, Interpolation::Smooth},
                  {release, {1.42, 2.91, 0}, Interpolation::Smooth},
                  {2.53f, {1.42, 3.17, 0}, Interpolation::Smooth},
                  {3.9f, {-.78, 2.38, 0}, Interpolation::Smooth},
                  {duration, {-.78, 1.68, 0}}};

    // Cache one short take. Scrubbing and shutter samples never mutate the world.
    vector<Physics::Pose> flight;
    Depot() {
        Physics::World world;
        world.box({0, -.1, 0}, {24, .2, 24}, 0);
        auto load = world.box(path.sample(release) - grip, {1, 1, 1}, 1, {.62, .53});
        world.impulse(load, {.87, 0, .13}, world.pose(load).position + V(0, .34, .04));
        for (int i = 0; i <= (duration - release) * 120; ++i) {
            flight.push_back(world.pose(load));
            world.step();
        }
    }

    void draw(float seconds) const {
        float time = fract(seconds / duration) * duration;
        V end = path.sample(time);
        auto pose = arm.rest();
        arm.solveIK(pose, wrist, end, {-2, 5, 0});
        auto joints = arm.world(pose);
        Machine::stage(seconds);
        Machine::crane(point(joints[shoulder]), point(joints[elbow]), point(joints[wrist]), time < release);

        push();
        if (time < release) move(end - grip);
        else {
            float frame = (time - release) * 120;
            size_t i = min(size_t(frame), flight.size() - 2);
            auto a = flight[i], b = flight[i + 1];
            auto spin = simd_slerp(simd_quaternion(a.rotation), simd_quaternion(b.rotation), fract(frame));
            Physics::apply({mix(a.position, b.position, fract(frame)), spin.vector});
        }
        crate.draw(M(0xffffff, .18, .43), decal);
        pop();
    }
};

void draw(float seconds) {
    static const Depot depot;
    depot.draw(seconds);
}

int main(int argc, char **argv) { return renderCLI(argc, argv, draw); }
