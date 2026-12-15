#include "Animation.h"
#include <cassert>
#include <limits>

using namespace StageKit;
using namespace StageKit::Animation;

static bool near(V a, V b) { return len(a - b) < 2.e-5f; }
static bool near(float a, float b) { return fabsf(a - b) < 2.e-5f; }

template <class F> void rejects(F f) {
    try {
        f();
        assert(false);
    } catch (const std::logic_error &) {
    }
}

static void tracks() {
    Track<float> a{{3, 100}, {1, 8}, {2, 11, Interpolation::Step}};
    assert(a.sample(-10) == 8 && a.sample(100) == 100);
    assert(a.sample(1.5) == 9.5f && a.sample(2.999f) == 11);
    assert(a.sample(-.5f, Wrap::Loop) == 9.5f && a.sample(3, Wrap::Loop) == 8);
    assert(a.sample(.5, Wrap::PingPong) == 9.5f && a.sample(3, Wrap::PingPong) == 100);
    a.set({2, 16});
    assert(a.sample(2) == 16 && a.sample(1.5) == 12);
    Track<V> b{{0, {}, Interpolation::Smooth}, {1, {0, 16, 32}}};
    assert(near(b.sample(.25), {0, 2.5, 5}));
    Track<float> hold{{3, 2}};
    assert(hold.sample(-41, Wrap::Loop) == 2);
    Track<Quat> shortArc{{0, axisAngle({0, 0, 1}, PI * .9f)}, {1, axisAngle({0, 0, 1}, -PI * .9f)}};
    assert(near(point(simd_matrix4x4(shortArc.sample(.5)), {1, 0, 0}), {-1, 0, 0}));
    rejects([] { Track<float>().sample(0); });
    rejects([&] { a.set({std::numeric_limits<float>::infinity(), 0}); });
    rejects([&] { a.sample(std::numeric_limits<float>::quiet_NaN()); });
    rejects([] { axisAngle({}, 1); });
}

static void animation() {
    Skeleton rig;
    int root = rig.add(-1, {{1, 2, 3}, axisAngle({0, 0, 1}, PI / 2), 2});
    int elbow = rig.add(root, {{1, 0, 0}});
    int tip = rig.add(elbow, {{1, 0, 0}});
    auto rest = rig.rest();
    auto globals = rig.world(rest);
    assert(near(point(globals[tip]), {1, 6, 3}));
    for (auto m : rig.palette(rest)) assert(near(point(m, {2, 7, -1}), {2, 7, -1}));

    // A short rotation channel holds until the whole two-second clip loops.
    Quat turn = axisAngle({0, 0, 1}, PI / 2);
    Clip clip{2, {{elbow, {}, {{0, rest[elbow].rotation}, {1, turn}}}}};
    auto bent = clip.sample(rest, 1.5, Wrap::Loop);
    assert(near(point(rig.world(bent)[tip]), {-1, 4, 3}));
    assert(near(point(rig.world(clip.sample(rest, -2, Wrap::Loop))[tip]), {1, 6, 3}));
    auto halfway = rig.world(blend(rest, bent, .5f));
    assert(near(point(halfway[tip]), {1 - sqrtf(2), 4 + sqrtf(2), 3}));

    reset();
    push();
    move(4, 1, -1);
    apply(globals[tip]);
    assert(near(V(cur.pt({1, 0, 0}).xyz), {5, 9, 2}));
    pop();
    assert(near(V(cur.p.xyz), {}));
    rejects([&] { rig.add(3); });
    rejects([&] { rig.world({}); });
    rejects([&] { rig.add(root, {{}, turn, -1}); });
    rejects([&] { blend(rest, {}, .5); });
}

static void ik() {
    Skeleton rig;
    int shoulder = rig.add(-1);
    int elbow = rig.add(shoulder, {{1, 0, 0}});
    int hand = rig.add(elbow, {{1, 0, 0}});
    Pose pose = rig.rest();
    for (float sign : {1.f, -1.f}) {
        assert(rig.solveIK(pose, hand, {1, 0, 0}, {0, sign, 0}));
        auto bones = rig.world(pose);
        assert(near(point(bones[hand]), {1, 0, 0}));
        assert(near(point(bones[elbow]), {.5, sign * sqrtf(.75f), 0}));
    }
    assert(rig.solveIK(pose, hand, {}, {0, 0, 1}));
    assert(near(point(rig.world(pose)[elbow]), {0, 0, 1}));
    assert(near(point(rig.world(pose)[hand]), {}));
    assert(!rig.solveIK(pose, hand, {-5, 0, 0}, {-1, 0, 0}));
    assert(near(point(rig.world(pose)[hand]), {-2, 0, 0}));
    pose[hand].position = {2, 0, 0};
    assert(!rig.solveIK(pose, hand, {0, 0, .5}, {}));
    assert(near(point(rig.world(pose)[hand]), {0, 0, 1}));
    pose[hand].position = {};
    rejects([&] { rig.solveIK(pose, hand, {}, {}); });
    rejects([&] { rig.solveIK(pose, elbow, {}, {}); });

    // Exercise a rotated, translated and scaled ancestor, arbitrary rest axes
    // and an animated shoulder over an entire orbit.
    Skeleton body;
    int base = body.add(-1, {{1, 0, 0}, axisAngle({1, 2, 1}, .6), 1.5});
    int a = body.add(base, {{0, 1, .3}, axisAngle({0, 0, 1}, 1), .8});
    int b = body.add(a, {{0, -1, 0}, axisAngle({0, 1, 0}, .6), .75});
    int c = body.add(b, {{0, 0, -1}});
    pose = body.rest();
    V origin = point(body.world(pose)[a]);
    for (int i = 0; i <= 120; ++i) {
        float t = TAU * i / 120;
        V target = origin + V(cosf(t), sinf(t), .5f * cosf(2 * t));
        assert(body.solveIK(pose, c, target, {0, 3, 1}));
        auto world = body.world(pose);
        assert(near(point(world[c]), target));
        assert(near(len(point(world[b]) - origin), 1.2f));
        assert(near(len(point(world[c]) - point(world[b])), .9f));
    }
}

static void skinning() {
    struct Vertex {
        V position, normal;
        float u, v;
    };
    Skeleton rig;
    int root = rig.add(-1);
    int elbow = rig.add(root, {{1, 0, 0}});
    auto pose = rig.rest();
    pose[elbow].rotation = axisAngle({0, 0, 1}, PI / 2);
    auto palette = rig.palette(pose);
    vector<Vertex> bind{{{2, 0, 0}, {1, 0, 1}, .25, .75}}, output;
    vector<Weights> w{{{root, elbow}, {2, 2}}};
    skin(bind, output, w, palette);
    auto &v = output[0];
    assert(near(v.position, {1.5, .5, 0}));
    assert(near(v.normal, norm({1, 1, 1}))); // Inverse transpose after blending.
    assert(v.u == .25 && v.v == .75 && near(bind[0].position, {2, 0, 0}));
    skin(bind, output, {{{elbow}, {1}}}, palette);
    assert(near(v.position, {1, 1, 0}) && near(v.normal, norm({0, 1, 1})));
    pose[elbow].rotation = axisAngle({0, 0, 1}, PI);
    skin(bind, output, w, rig.palette(pose));
    assert(near(len(v.normal), 1)); // Singular blend still supplies a usable normal.
    rejects([&] { skin(bind, output, {}, palette); });
    rejects([&] { skin(bind, output, {{{4}, {1}}}, palette); });
    rejects([&] { skin(bind, output, {{{root}, {-1}}}, palette); });
    rejects([&] { skin(bind, output, {{}}, palette); });
}

int main() {
    tracks();
    animation();
    ik();
    skinning();
    std::puts("Animation tracks, clip blending, skeletal poses, IK and skinning passed.");
}
