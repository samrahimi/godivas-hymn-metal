#pragma once
#include <StageKit/Scene.h>

// Geometry and lighting only. All motion comes from Depot.cpp.
namespace Machine {
using namespace StageKit;
const M ink(0x142432, .58, .27), steel(0xb8cbd9, .82, .25), porcelain(0xffebcd, .19, .32);
const M amber(0xff700c, .43, .3), aqua(0x34fbec, .24, .26, 1.45), gold(0xffbc43, .68, .23);

inline void pivot(V p, float radius) {
    V z{0, 0, .24};
    rod(p - z, p + z, radius, ink);
    rod(p + z, p + z * 1.12, radius * .86, steel);
    rod(p + z, p + z * 1.16, radius * .70, ink);
    ring(p + z * 1.16, radius * .49, .016, aqua);
    ball(p + z * 1.15, V(radius * .32, radius * .32, .035), gold);
    for (int i = 0; i < 8; ++i)
        ball(p + V(cosf(i * PI / 4), sinf(i * PI / 4), 0) * (.77 * radius) + z * 1.12, .014, ink);
}

inline void link(V a, V b, M enamel) {
    float d = len(b - a);
    push();
    move((a + b) * .5);
    rz(atan2f(b.y - a.y, b.x - a.x));
    box({}, {d, .29, .34}, ink, .07);
    box({0, .04, 0}, {d - .29f, .3, .39}, enamel, .065);
    rod({-.44f * d, -.24, 0}, {.44f * d, -.24, 0}, .043, steel);
    rod({-.35f * d, -.24, 0}, {0, -.24, 0}, .067, gold);
    for (int i = 0; i < 6; ++i) {
        push();
        move(.10f * i - .25f, .04, .195);
        rz(-.4);
        box({}, {.049, .15, .022}, ink, .01);
        pop();
    }
    pop();
}

inline void crane(V base, V elbow, V hand, bool on) {
    cone({base.x, 0, 0}, base, .51, .26, amber);
    rod({base.x, 0, 0}, {base.x, .21, 0}, .62, ink);
    rod({base.x, .20, 0}, {base.x, .25, 0}, .53, steel);
    link(base, elbow, amber);
    link(elbow, hand, porcelain);
    pivot(base, .36);
    pivot(elbow, .32);
    pivot(hand, .19);
    rod(hand, hand - V(0, .14, 0), .30, ink);
    rod(hand - V(0, .14, 0), hand - V(0, .16, 0), .30, on ? aqua : amber);
}

inline void stage(float seconds) {
    camera({3.1f + .56f * cosf(seconds * TAU / 5), 3.60, 11.6}, {.1, 1.68, 0}, 23);
    cam.haze = .012;
    cam.fill = {.19, .61, .92};
    cam.rim = {1.87, .33, .13};
    cam.fog = {.004, .016, .029};
    cam.exposure = .90;
    box({0, -.12, 0}, {52, .24, 52}, M(0x0e2634, .43, .23));
    box({-.78, .24, 0}, {1.36, .48, 1.36}, ink, .07);
    box({-.78, .45, 0}, {1.37, .044, 1.37}, aqua, .02);
    box({-.78, .495, 0}, {1.36, .05, 1.36}, steel, .024);
    for (int i = 0; i < 7; ++i)
        box({.52f + i * .55f, .003, 1.14}, {.33, .006, .063}, i < 5 ? gold : amber);
    for (int i = -8; i <= 8; ++i) {
        float x = i * 1.24f;
        box({x, 2.4, -4}, {1.205, 8, .18}, M(0x0c2533, .42, .55), .07);
        for (int j = 0; j < 2; ++j)
            box({x, .83f + 2.94f * j, -3.895}, {.95, .036, .03}, i % 4 ? aqua : amber);
        box({x, 2.33, -3.9}, {.034, 2.51, .038}, ink);
    }
    M stencil(0x48838e, .32, .4, .24);
    label("D E P O T", {3.34, 2.95, -3.78}, 1.21, .19, stencil);
    label("04", {3.34, 2.08, -3.78}, 1.39, 1.12, stencil);
}
} // namespace Machine
