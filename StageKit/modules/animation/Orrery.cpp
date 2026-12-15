// A two-link clockwork arm carries a miniature orrery through a six-second loop.
#include <StageKit/Offline.h>
#include <StageKit/modules/animation/Animation.h>

using namespace StageKit;
using namespace StageKit::Animation;

const M gold(0xefab44, .85, .21), ink(0x24354a, .65, .3), shell(0xffefd2, .35, .22);
const M mint(0x13dcce, .24, .22, .68);

void motor(float radius) {
    rod({0, 0, -.23}, {0, 0, .23}, radius, ink);
    rod({0, 0, .23}, {0, 0, .27}, radius * .88, gold);
    rod({0, 0, .27}, {0, 0, .28}, radius * .66, ink);
    ring({0, 0, .28}, radius * .49, .012, mint);
    ball({0, 0, .28}, radius * .27, gold);
    for (int i = 0; i < 8; ++i)
        ball({.78f * radius * cosf(i * PI / 4), .78f * radius * sinf(i * PI / 4), .27}, .014, ink);
}

// Our rest pose puts each child along local +X.
void linkArm(float length) {
    box({length / 2, 0, 0}, {length, .17, .19}, ink, .045);
    for (float sign : {-1.f, 1.f}) {
        box({length / 2, .095f * sign, 0}, {length - .29f, .072, .27}, shell, .03);
        rod({0, sign * .19f, 0}, {length, sign * .12f, 0}, .028, gold);
    }
    box({length / 2, 0, .1}, {length - .64f, .034, .025}, mint);
    motor(.255);
}

struct Orrery {
    Skeleton rig;
    int shoulder = rig.add(-1, {{-1.37, .55, 0}});
    int elbow = rig.add(shoulder, {{1.64, 0, 0}});
    int wrist = rig.add(elbow, {{1.62, 0, 0}});
    Track<V> path{{0, {1.46, 1.15, 0}, Interpolation::Smooth},
                  {2, {.71, 2.16, 0}, Interpolation::Smooth},
                  {4, {.32, 1.03, .42}, Interpolation::Smooth},
                  {6, {1.46, 1.15, 0}}};
    Track<Quat> tilt{{0, axisAngle({0, 1, 0}, -.4f)}, {3, axisAngle({0, 1, 0}, 1.1f)}};

    void operator()(float seconds) const {
        auto pose = rig.rest();
        pose[wrist].rotation = tilt.sample(seconds, Wrap::PingPong);
        rig.solveIK(pose, wrist, path.sample(seconds, Wrap::Loop), {-1.7, 4, 0});
        auto world = rig.world(pose);

        camera({2.2, 3.85, 7.4}, {0, 1.4, 0}, 26);
        cam.haze = .014;
        cam.fog = {.007, .023, .052};
        cam.fill = {.32, .57, .77};
        box({0, -.11, 0}, {300, .22, 300}, M(0x101f36, .48, .26));
        push();
        move(-1.37, 0, 0);
        rod({}, {0, .13, 0}, .75, ink);
        rod({0, .13, 0}, {0, .17, 0}, .66, gold);
        cone({0, .17, 0}, {0, .38, 0}, .55, .34, shell);
        rx(PI / 2);
        for (int i = 0; i < 3; ++i) ring({}, .85f + .09f * i, .013, i == 1 ? mint : gold);
        pop();

        for (int joint : {shoulder, elbow}) {
            push();
            apply(world[joint]);
            float length = len(pose[joint + 1].position);
            if (joint == elbow) {
                // End the forearm at the outside of the fixed gimbal.
                move(length, 0, 0);
                ring({}, .81, .055, ink);
                ring({0, 0, .05}, .81, .018, gold);
                push();
                for (int i = 0; i < 48; ++i) {
                    rz(TAU / 48);
                    if (i % 4) ball({.81, 0, .06}, .009, mint);
                    else box({.81, 0, .06}, {.095, .028, .03}, gold);
                }
                pop();
                for (float y : {-.81f, .81f}) ball({0, y, 0}, .075, gold);
                move(-length, 0, 0);
                length -= .8f;
            }
            linkArm(length);
            pop();
        }
        push();
        apply(world[wrist]);
        ball({}, .31, mint);
        for (int i = 0; i < 3; ++i) {
            if (i) ry(.8);
            rz(seconds * TAU / 6);
            float radius = .69f - .14f * i;
            ring({}, radius, .02, gold);
            ball({radius, 0, 0}, .062, shell);
        }
        pop();
    }
};

void draw(float seconds) {
    static const Orrery toy;
    toy(seconds);
}

int main(int argc, char **argv) { return renderCLI(argc, argv, draw); }
