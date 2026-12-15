// Run from the directory that contains StageKit.
#include <StageKit/Offline.h>
#include <StageKit/modules/mesh/Mesh.h>
using namespace StageKit;

void draw(float seconds) {
    static const Meshes::Mesh crate(Meshes::loadOBJ("StageKit/modules/mesh/assets/parcel.obj"));
    static const Meshes::Texture ink("StageKit/modules/mesh/assets/parcel.png");
    camera({2.4, 2.1, 4.2}, {0, .95, 0}, 23);
    cam.haze = .012;
    cam.exposure = .87;
    cam.fog = {.008, .014, .035};
    box({0, -.1, 0}, {60, .2, 60}, M(0x162933, .6, .25));
    rod({}, {0, .15, 0}, 1.1, M(0x1a3443, .8, .22));
    rod({0, .15, 0}, {0, .18, 0}, 1.07, M(0x57ffe9, .4, .28, .88));
    rod({0, .18, 0}, {0, .23, 0}, 1.065, M(0x19293d, .73, .25));
    push();
    move(0, 1.05f + .08f * sinf(TAU * seconds / 3), 0);
    ry(-TAU * seconds / 6);
    rz(.09f);
    crate.draw(M(0xffffff, .18, .35), ink);
    pop();
}

int main(int argc, char **argv) { return renderCLI(argc, argv, draw); }
