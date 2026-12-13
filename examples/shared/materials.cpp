#include <StageKit/Offline.h>
#include <StageKit/Scene.h>
using namespace StageKit;
int main(int argc, char **argv) {
    return renderCLI(argc, argv, [](float sec) {
        M materials[] = {M(0xe4a641, .86, .21), M(0x05848b, .48, .2), M(0xffecd0, .24, .6),
                         M(0x72ffef, .14, .245, 2.2)};
        camera({3.2, 2.97, 7}, {0, 1.25, 0}, 24);
        cam.haze = .012;
        cam.fog = {.006, .01, .026};
        cam.rim = {1.1, .44, .17};
        cam.fill = {.3, .44, .81};
        cam.glow = .098;
        box({0, -.1, 0}, {64, .2, 64}, M(0x17212f, .32, .35));
        M plinth(0x293442, .69, .24);
        rod({}, {0, .18, 0}, 1.3, plinth);
        rod({0, .18, 0}, {0, .23, 0}, 1.243, M(0xf5a645, .85, .26));
        rod({0, .23, 0}, {0, .31, 0}, 1.19, plinth);
        push();
        rx(-PI / 2);
        for (int i = 0; i < 3; ++i) ring({0, 0, .015}, 1.57f + .28f * i, .012, M(0x326b7b, .56, .53));
        pop();
        ball({0, 1.35, 0}, 1.04, materials[int(clamp(sec, 0.f, 3.f))]);
    });
}
