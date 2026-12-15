// Newton's cradle. The native window and optional offline export share this simulation.
#include "Draw.h"
#include <StageKit/Offline.h>
#include <StageKit/Window.h>
using namespace StageKit;

struct Cradle : Application {
    static constexpr float height = 3.66f, drop = 2.72f, radius = .47f;
    Physics::World world;
    std::array<Physics::Body, 5> bobs;
    int ticks = -1;

    static V pivot(int i) { return {(i - 2) * (2 * radius + .038f), height, 0}; }

    void start() override {
        world.reset();
        ticks = 0;
        for (int i = 0; i < 5; ++i) {
            V top = pivot(i);
            float a = i == 0 ? -.78f : 0.f;
            V center = top + V(sinf(a), -cosf(a), 0) * drop;
            bobs[i] = world.sphere(center, radius, 1, {.05f, .995f});
            world.link(world.sphere(top, .04f, 0), bobs[i]);
        }
    }
    void tick(float) override {
        world.step();
        ++ticks;
    }
    void key(int code, bool down, bool repeat) override {
        if (!down || repeat) return;
        if (code == 53) quit();
        if (code == 49) start();
    }

    void draw() override {
        camera({2.0f, 3.45f, 13.55f}, {0, 1.91f, 0}, 27);
        cam.fog = {.01f, .018f, .046f};
        cam.sky = {.006f, .012f, .031f};
        cam.fill = {.14f, .56f, .92f};
        cam.rim = {1.9f, .45f, .14f};
        cam.haze = .016f;
        cam.stars = .65f;
        M slate(0x19344d, .48f, .3f), brass(0xf6a451, .84f, .22f);
        M wire(0x9abace, .65f, .22f), light(0x74ffec, .28f, .18f, 1.38f);
        box({0, -.1f, 0}, {46, .2f, 46}, M(0x142138, .48f, .19f));
        box({0, .16f, 0}, {9.76f, .3f, 2.7f}, slate, .12f);
        box({0, .115f, 0}, {9.77f, .045f, 2.71f}, brass, .018f);
        for (int side : {-1, 1}) {
            float z = side * .78f;
            for (int end : {-1, 1}) {
                float x = end * 4.52f;
                rod({x, .3f, z}, {x, height, z}, .073f, brass);
                rod({x, .3f, z}, {x, .55f, z}, .16f, slate);
                rod({x, .53f, z}, {x, .58f, z}, .13f, light);
                ball({x, height, z}, .12f, brass);
            }
            rod({-4.52f, height, z}, {4.52f, height, z}, .068f, brass);
            for (int i = 0; i < 5; ++i) {
                auto p = pivot(i) + V(0, 0, z);
                ball(p, .095f, slate);
                rod(p, world.pose(bobs[i]).position, .012f, wire);
            }
        }
        for (int i = 0; i < 5; ++i) {
            push();
            Physics::apply(world.pose(bobs[i]));
            M finish(i == 0 || i == 4 ? 0xffae43 : 0x1ad4cb, .75f, .18f);
            finish.glow = len(world.velocity(bobs[i])) * .085f;
            ball({}, radius, finish);
            rx(PI / 2);
            ring({}, radius, .012f, brass);
            pop();
        }
    }
};

// Both StageKit/live and offline export use the same time-addressable callback.
// Rewind the simulation on backward seeks and restart each minute.
void draw(float seconds) {
    static Cradle toy;
    int target = int(fmodf(max(0.f, seconds), 60.f) * 120);
    if (toy.ticks < 0 || target < toy.ticks) toy.start();
    while (toy.ticks < target) toy.tick(Clock::step);
    toy.draw();
}

int main(int argc, char **argv) {
    if (argc > 1) return renderCLI(argc, argv, draw);
    Cradle toy;
    return runWindow(toy, "Cradle   /   Space to reset   •   Escape to quit");
}
