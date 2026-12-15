// Change the light colour or wave speed while StageKit/live is running.
#include <StageKit/Scene.h>
using namespace StageKit;

void draw(float seconds) {
    const M light(0x12eee4, .08, .23, 1.5);
    const M brass(0xffb566, .84, .2);
    const M navy(0x172437, .53, .24);
    camera({2.9, 4.15, 8}, {0, 1.25, 0}, 29);
    cam.haze = .015;
    cam.rim = {2.4, .06, .5};
    cam.exposure = .86;
    cam.fog = {.006, .015, .028};
    box({0, -.1, 0}, {270, .2, 270}, navy);
    box({0, .12, 0}, {6.6, .24, 1.75}, navy, .10);
    box({0, .245, 0}, {6.5, .05, 1.6}, brass, .02);
    box({0, .27, 0}, {6.42, .05, 1.52}, navy, .02);

    float phase = seconds * 3;
    for (int i = -8; i <= 8; ++i) {
        float height = 1.75f + .59f * sinf(i * .58f + phase) + .27f * cosf(i - phase);
        push();
        move(.35f * i, 0, 0);
        rod({0, .29, 0}, {0, .49, 0}, .135, navy);
        rod({0, .49, 0}, {0, .55, 0}, .131, brass);
        rod({0, .55, 0}, {0, height, 0}, .049, light);
        ball({0, height, 0}, .159, brass);
        ball({0, height, .125}, .073, light);
        ball({0, .31, .55}, .044, height > 1.8 ? light : brass);
        pop();
    }
}
