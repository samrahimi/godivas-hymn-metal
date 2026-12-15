#include "Draw.h"
#include <cassert>
#include <cstdio>
#include <stdexcept>

using namespace StageKit;
using Physics::Body;
using Physics::World;

template <class F> void rejected(F test) {
    try {
        test();
        assert(false && "Expected invalid_argument");
    } catch (const std::invalid_argument &) {
    }
}

static void contact() {
    World world;
    Body floor = world.box({0, -.2f, 0}, {12, .4f, 8}, 0);
    Body ball = world.sphere({0, 3, 0}, .42f, 2, {.4f, .8f});
    world.impulse(ball, {2, 0, 0});
    assert(fabsf(world.velocity(ball).x - 1) < .001f);
    assert(!world.touched(floor, ball));
    for (int i = 0; i < 60; ++i) world.step();
    assert(fabsf(world.pose(ball).position.y - 1.77f) < .04f);
    bool touched = false, bounced = false;
    for (int i = 0; i < 180; ++i) {
        world.step();
        touched |= world.touched(ball, floor);
        bounced |= touched && world.velocity(ball).y > 3;
    }
    assert(touched && bounced);
    assert(world.pose(floor).position.y == -.2f);
    world.remove(ball);
    auto another = world.sphere({}, .2f);
    rejected([&] { world.pose(ball); });
    rejected([&] { world.impulse(floor, {1, 0, 0}); });
    rejected([&] { world.box({}, {1, 0, 1}); });
    rejected([&] { world.sphere({}, 1, -1); });
    rejected([&] { world.setPose(another, {{}, {}}); });
    rejected([&] { world.impulse(another, {NAN, 0, 0}); });
    rejected([&] { world.link(floor, floor); });
    rejected([&] { world.joint(another, another, {}); });
    World other;
    rejected([&] { other.pose(another); });
    world.reset();
    rejected([&] { world.pose(another); });
    world.box({0, -.006f, 0}, {2, .012f, 2}, 0);
    auto small = world.box({0, .4f, 0}, {.06f, .06f, .06f});
    for (int i = 0; i < 180; ++i) world.step();
    assert(fabsf(world.pose(small).position.y - .03f) < .005f);
}

static void joints() {
    World world;
    Body anchor = world.sphere({0, 3, 0}, .1f, 0);
    Body bob = world.sphere({1, 2, 0}, .25f);
    world.link(anchor, bob);
    for (int i = 0; i < 240; ++i) {
        world.step();
        assert(fabsf(len(world.pose(bob).position - V(0, 3, 0)) - sqrtf(2)) < .01f);
    }
    world.remove(anchor);
    for (int i = 0; i < 120; ++i) world.step();
    assert(world.pose(bob).position.y < 0);
    Body pivot = world.box({0, 3, 0}, {.5f, .5f, .5f}, 0);
    Body pendulum = world.capsule({0, 1, 0}, .1f, 1.2f);
    world.joint(pivot, pendulum, {0, 3, 0});
    world.impulse(pendulum, {2, 0, 0}, {0, .7f, 0});
    for (int i = 0; i < 60; ++i) world.step();
    auto p = world.pose(pendulum);
    assert(p.position.x > .5f && fabsf(p.rotation.z) > .1f);
    V joint(simd_mul(p.matrix(), V(0, 2, 0).f(1)).xyz);
    assert(len(joint - V(0, 3, 0)) < .02f);
    world.detach(pendulum);
    for (int i = 0; i < 180; ++i) world.step();
    assert(world.pose(pendulum).position.y < 0);
}

static void meshAndTransform() {
    World world;
    const vector<V> v{{-6, 0, -6}, {-6, 0, 6}, {6, 0, 6}, {6, 0, -6}};
    rejected([&] { world.staticMesh({}, v, {0, 1}); });
    rejected([&] { world.staticMesh({}, v, {0, 1, 6}); });
    rejected([&] { world.staticMesh({}, v, {0, 1, 0}); });
    auto floor = world.staticMesh({0, .2f, 0}, v, {0, 1, 2, 0, 2, 3});
    auto cube = world.box({0, 3, 0}, {1, 1, 1});
    world.setVelocity(cube, {.5f, 0, 0});
    bool hit = false;
    for (int i = 0; i < 480; ++i) {
        world.step();
        hit |= world.touched(floor, cube);
    }
    assert(hit && fabsf(world.pose(cube).position.y - .7f) < .04f);
    assert(fabsf(world.velocity(cube).x) < .01f);
    world.setPose(cube, {{1, 2, 3}, {0, 0, 1, 1}});
    reset();
    move(7, 0, 0);
    push();
    Physics::apply(world.pose(cube));
    assert(len(V(cur.pt({1, 0, 0}).xyz) - V(8, 3, 3)) < .0001f);
    pop();
    assert(cur.p.x == 7);
}

int main() {
    contact();
    joints();
    meshAndTransform();
    std::puts("Jolt gravity, contacts, rebound, constraints, mesh, transforms and handle checks passed.");
}
