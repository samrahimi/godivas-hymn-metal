// Steer the turquoise marble through five gold targets. Space resets the course.
#include <StageKit/Scene.h>
#include <StageKit/Window.h>

using namespace StageKit;

class Relay final : public Application {
    Stage arena{-5, 5, -2.7, 2.7};
    V marble{}, velocity{};
    std::array<V, 5> course{{{3, 0, -1}, {-2, 0, 2}, {-4, 0, -2}, {4, 0, 2}, {0, 0, -2}}};
    size_t collected = 0;
    Effects sparks;

    void key(int code, bool down, bool repeat) override {
        if (!down || repeat) return;
        if (code == 53) quit(); // Escape
        if (code == 49) {       // Space
            marble = velocity = {};
            collected = 0;
            sparks = {};
        }
    }

    void tick(float dt) override {
        sparks.tick(dt);
        if (collected == course.size()) return;
        velocity = mix(velocity, movementKeys().direction() * 6, 12 * dt);
        marble = arena.clampToFloor(marble + velocity * dt);
        if (distance(marble, course[collected]) < .63f) {
            sparks.pop(course[collected] + V(0, .35, 0), 0xffb741, 70, .7);
            ++collected;
        }
    }

    void draw() override {
        M gold(0xffaf29, .69, .24, .48), mint(0x10ffca, .38, .22, .35);
        camera({0, 10, 10}, {0, 0, -.35}, 35);
        cam.haze = .008;
        cam.fog = {.009, .014, .035};
        cam.stars = 1.2;
        box({0, -.34, 0}, {11.6, .5, 6.98}, gold, .18);
        box({0, -.18, 0}, {11.4, .36, 6.8}, M(0x20324e, .34, .28), .14);
        for (int i = -5; i <= 5; ++i)
            for (int j = -3; j <= 3; ++j) ball(V(i, 0, j), .026, 0x54759c);
        ball(marble + V(0, .36, 0), .36, mint);
        push();
        rx(-PI / 2);
        if (collected < course.size()) {
            auto p = course[collected];
            ring({p.x, -p.z, .093f}, .62, .086, gold);
            ring({p.x, -p.z, .04f}, .83f + .07f * sinf(5 * t), .022, gold);
        } else {
            label("CIRCUIT COMPLETE", {0, .34, .04}, 7, .66, mint);
        }
        for (int i = 0; i < 5; ++i)
            box(V((i - 2) * .65, -3, .038), {.52, .13, .07}, i < int(collected) ? mint : gold, .03);
        pop();
        for (const auto &p : sparks.bits) ball(p.p, p.radius * (1 - p.age / p.life), gold);
    }
};

int main() {
    Relay game;
    return runWindow(game, "Relay   /   WASD or arrows to move    •    Space to restart");
}
