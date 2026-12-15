// Build with --mesh. A chain of joints sends a wave down the StageKit flag.
#include <StageKit/Offline.h>
#include <StageKit/modules/animation/Animation.h>
#include <StageKit/modules/mesh/Mesh.h>

using namespace StageKit;
using namespace StageKit::Animation;

// The mark and trim are drawn once in texture space. Nothing here depends on time.
Meshes::Texture fabric() {
    constexpr int width = 1024, height = 512;
    vector<uint8_t> rgba;
    rgba.reserve(width * height * 4);
    for (int row = 0; row < height; ++row)
        for (int col = 0; col < width; ++col) {
            float x = fabsf(col - width * .5f), y = row - height * .5f;
            float radius = hypotf(x, y), margin = min(512 - x, 256 - fabsf(y));
            unsigned color = fmodf(x - .5f * y + 128, 36) < 18 ? 0x112361 : 0x0c194a;
            if (fabsf(x - .48f * fabsf(y) - 288) < 24) color = 0x258ed7;
            if (fabsf(x - .48f * fabsf(y) - 245) < 7) color = 0x60f3cf;
            if (radius < 190) color = 0x040d2c;
            if (fabsf(radius - 184) < 3 || fabsf(radius - 161) < 1.5) color = 0xffce77;
            if (radius < 178 && radius > 167 && cosf(60 * atan2f(y, x)) > .8f) color = 0xffce77;
            if (x <= 112) {
                float edge = y - x * .53f;
                if (edge >= -122 && y + x * .53f <= -4) color = 0x63f3c7;
                if (y + x * .53f >= 20 && y + x * .53f <= 62) color = 0x2ad8be;
                if (y + x * .53f >= 85 && y + x * .53f <= 127) color = 0x3690e8;
            }
            if (margin < 8 || fabsf(margin - 22) < 2) color = 0xf8c067;
            for (int shift : {16, 8, 0}) rgba.push_back(uint8_t(color >> shift));
            rgba.push_back(255);
        }
    return Meshes::Texture(width, height, rgba);
}

struct Pennant {
    static constexpr int links = 16, columns = links * 4, rows = 20;
    Skeleton rig;
    Meshes::Data bind;
    vector<Weights> weights;
    Meshes::Texture map = fabric();

    Pennant() {
        rig.add(-1);
        for (int i = 1; i <= links; ++i) rig.add(i - 1, {{3.6f / links, 0, 0}});
        // Rest geometry is a flat 2:1 grid. Each column blends its two nearest joints.
        for (int y = 0; y <= rows; ++y)
            for (int x = 0; x <= columns; ++x) {
                float u = float(x) / columns, v = float(y) / rows;
                bind.vertices.push_back({{3.6f * u, 1.8f * (v - .5f), 0}, {0, 0, 1}, u, v});
                int a = min(int(u * links), links - 1);
                float f = u * links - a;
                weights.push_back({{a, a + 1}, {1 - f, f}});
                if (!x || !y) continue;
                uint32_t i = bind.vertices.size() - 1, j = i - columns - 1;
                bind.indices.insert(bind.indices.end(), {j - 1, j, i, j - 1, i, i - 1});
            }
    }

    void wave(float seconds) const {
        Pose pose = rig.rest();
        Quat previous = pose[0].rotation;
        for (int i = 0; i <= links; ++i) {
            float u = float(i) / links;
            float phase = TAU * (seconds / 3 - 1.5f * u);
            Quat yaw = axisAngle({0, 1, 0}, (.28f + .53f * u) * sinf(phase));
            Quat twist = axisAngle({1, 0, 0}, u * .24f * cosf(phase));
            Quat lift = axisAngle({0, 0, 1}, sqrtf(u) * (.18f * sinf(phase + .8f) - .035f));
            Quat desired = simd_mul(lift, simd_mul(yaw, twist));
            // The wave gives absolute rotations. Turn them into joint-local angles.
            pose[i].rotation = simd_mul(simd_conjugate(previous), desired);
            previous = desired;
        }
        Meshes::Data cloth;
        cloth.indices = bind.indices;
        skin(bind.vertices, cloth.vertices, weights, rig.palette(pose));
        Meshes::Mesh(std::move(cloth)).draw(M(0xffffff, .12, .79), map);
    }
};

void draw(float seconds) {
    static const Pennant flag;
    camera({2.72, 1.66, 7.35}, {-.06, 1.38, 0}, 25);
    cam.haze = .012;
    cam.stars = 1;
    cam.exposure = .84;
    cam.sky = {.004, .008, .032};
    cam.fill = {.06, .39, .53};
    cam.fog = {.006, .019, .052};
    M brass(0xecab46, .8, .22), steel(0x2c445f, .7, .28);
    rod({0, -.2, 0}, {}, 4.3, M(0x15243d, .6, .23));
    push();
    rx(PI / 2);
    ring({}, 2.74, .016, brass);
    ring({}, 2.84, .014, steel);
    ring({}, 4.24, .023, steel);
    pop();
    push();
    move(-1.8, 0, 0);
    rod({}, {0, 2.75, 0}, .043, brass);
    ball({0, 2.78, 0}, .112, brass);
    rod({}, {0, .095, 0}, .42, steel);
    rod({0, .095, 0}, {0, .13, 0}, .405, brass);
    cone({0, .13, 0}, {0, .36, 0}, .31, .11, steel);
    for (float y : {.36f, .72f, 2.52f, 2.65f}) {
        rod({0, y - .034f, 0}, {0, y + .034f, 0}, .074, brass);
        rod({0, y - .011f, 0}, {0, y + .011f, 0}, .075, steel);
    }
    move(.034, 1.62, 0);
    flag.wave(seconds);
    pop();
}

int main(int argc, char **argv) { return renderCLI(argc, argv, draw); }
