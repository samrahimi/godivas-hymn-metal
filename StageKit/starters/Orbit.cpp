// A six-second mechanical loop. Each call draws a complete, seekable exposure.
#include <StageKit/Offline.h>
#include <StageKit/Scene.h>

using namespace StageKit;

void orbit(float seconds) {
    const float angle = TAU * seconds / 6;
    const M brass(0xe4a641, .86, .21), jade(0x05848b, .48, .2), light(0x6affed, .22, .19, 2);
    camera({3, 3.8, 8}, {0, 1.67, 0}, 35);
    cam.stars = 1.4;
    cam.haze = .01;
    cam.fog = {.005, .015, .043};
    cam.sky = {.013, .031, .08};
    box({0, -.15, 0}, {86, .3, 86}, M(0x142944, .58, .31), .12);
    rod({}, {0, .19, 0}, 1.18, brass);
    rod({0, .19, 0}, {0, .25, 0}, .97, jade);

    push();
    rx(-PI / 2);
    for (int i = 0; i < 3; ++i) ring(V(0, 0, .02), 1.44f + i * .19f, .015, brass);
    pop();

    push();
    move(0, 1.92, 0);
    ball({}, .43, light);
    for (int i = 0; i < 3; ++i) {
        float radius = 1.43f - .31f * i;
        ry(angle * (i + 1));
        rx(.58f + .24f * i);
        rz((i + 1) * angle);
        ring({}, radius, .064, brass);
        for (int j = 0; j < 24; ++j) {
            rz(TAU / 24);
            ball({0, radius, 0}, j == 0 ? .189f : .072f, j == 0 ? jade : light);
        }
    }
    pop();
}

int main(int argc, char **argv) {
    return renderCLI(argc, argv, orbit);
}
