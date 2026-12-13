#include <StageKit/Offline.h>
#include <examples/shared/Content.h>
#include <examples/shared/band.h>
#include <examples/shared/basilisk.h>
#include <examples/shared/house.h>
using namespace StageKit;
using namespace House;
void codex(float variant) {
    using namespace houseband;
    Motion k(0, 0);
    Paint p(0);
    k.lean = .07f;
    k.turnY = .18f;
    k.tilt = -.068f;
    k.opening = 0;
    k.sing = 0;
    k.held = 0;
    k.base = V(0, 1.18, .02);
    k.solo = .023;
    k.phase = 5.26f * PI;
    k.act = variant >= 1 ? 1 : 0;
    legs(k, p);
    push();
    move(k.base);
    rz(k.tilt);
    ry(k.turnY);
    rx(k.lean);
    const size_t labelStart = inst[TextShape].size();
    jacket(k, p);
    inst[TextShape].resize(labelStart); // Replace the name plate with a terminal icon.
    terminal(V(-.025, .666, .398), .108, p.light);
    helm(k, p);
    k.act = 0;
    guitarist(k, p);
    pop();
}
void banner(float variant) {
    Godiva::begin(13.56);
    concertColors(1);
    camera({0, 2.24, 12.74}, {0, 2.24, 0}, 24);
    cam.focus = 12.62;
    cam.exposure = .796;
    cam.haze = .0095;
    cam.dof = 1.42;
    cam.glow = .065;
    cam.flare = .06;
    cam.fill = {.16, .72, 1.06};
    cam.rim = {2.35, .165, .674};
    cam.fog = {.006, .012, .032};
    push();
    move(0, 0, -2);
    scale(.64);
    toronto(-3.32);
    pop();
    push();
    move(.88, 0, .0);
    ry(-.25);
    codex(variant);
    pop();
    push();
    move(3.946, 2.934, -2.25);
    scale(.413);
    Basi::Pose p{};
    p.dir = Basi::forward(-.51, .20);
    p.roll = .035;
    p.gape = .47;
    p.spirit = .88;
    p.lick = .23;
    p.pos = {.39, 8.71, -5};
    move(-p.pos);
    Basi::head(p);
    Basi::body(p, 2, .71);
    pop();
    rod({.88, -1, 0}, {.88, 0, 0}, 1.84, piano);
    flat({.88, -.066, 0}, 1.84, .039, ice);
    flat({.88, -.17, 0}, 1.84, .073, gold);
    flat({.88, -.29, 0}, 1.84, .049, ruby);
    for (int j = 0; j < 4; ++j) {
        beam({.72, -2.21, -5.5}, {float(.47 + .14 * j), 1, 0}, .065, j % 2 ? 0x13cfff : 0xb018a2, .224);
        beam({5, -1.83, -5.5}, {float(-.58 + .18 * j), 1, 0}, .072, j % 2 ? 0xff2a6a : 0x087fff, .292);
    }
    beam({-.05, -2, -3.8}, {-.13, 1, 0}, .075, 0x05ecf7, .31);
    beam({-.05, -2, -3.8}, {.19, 1, 0}, .093, 0x147dff, .24);
    sparks({-.155, -1.99, -3.18}, 1.125, 33);
    sparks({5.69, -1.39, -3.5}, 1.21, 26);
}
int main(int argc, char **argv) {
    Godiva::load("examples/shared");
    return renderCLI(argc, argv, banner, Godiva::atlas());
}
