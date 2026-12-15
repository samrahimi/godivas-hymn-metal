#include "Mesh.h"
#include <StageKit/Offline.h>
#include <cassert>
#include <cstring>
#include <fstream>
#include <stdexcept>

using namespace StageKit;
using namespace StageKit::Meshes;

template <class F> void throws(F f) {
    try {
        f();
        assert(false);
    } catch (const std::exception &) {}
}

int main(int argc, char **argv) {
    assert(argc == 2);
    auto fixture = [&](const char *face) {
        std::ofstream file(argv[1]);
        file << "v -1 0 0\nv 1 0 0\nv 1 2 0\nv -1 2 0\n"
                "vt 0 0\nvt 1 0\nvt 1 1\nvt 0 1\nvn 0 0 1\nf " << face << " # quad\n";
        file.close();
        return loadOBJ(argv[1]);
    };
    auto quad = fixture("-4/1/1 -3/2/1 -2/3/1 -1/4/1");
    assert(quad.vertices.size() == 4 && quad.indices.size() == 6);
    auto flat = fixture("1 2 3");
    assert(flat.vertices[1].normal.z == 1 && flat.vertices[1].u == 0);
    assert(fixture("1//1 2//1 3//1").indices.size() == 3);
    for (auto bad : {"1 2", "1 2 3/9", "0 1 2", "1 -5 3", "1 2 1", "1 2 3//x"})
        throws([&] { fixture(bad); });
    quad.indices.front() = 32;
    throws([&] { Mesh invalid(quad); });
    throws([] { Texture missing("missing-file.png"); });
    throws([] { Texture shortRow(2, 1, {0, 0, 0, 0}); });
    auto parcel = loadOBJ("StageKit/modules/mesh/assets/parcel.obj");
    assert(parcel.indices.size() == 36);
    Texture labelMap("StageKit/modules/mesh/assets/parcel.png");
    // Four colours with distinct top and bottom rows. The first and last
    // samples revisit the same image after all three GPU slots have turned.
    Mesh panel(fixture("1/1 2/2 3/3 4/4"));
    Texture map(2, 2, {255, 0, 0, 255,  0, 255, 0, 255,
                       0, 0, 255, 255,  255, 255, 255, 255});
    ExportSettings cfg;
    cfg.width = 320;
    cfg.timestamps = {0, 1, 2, 3, 1, 3, 0};
    cfg.frames = int(cfg.timestamps.size());
    auto file = std::tmpfile();
    assert(file);
    auto draw = [&](float seconds) {
        camera({0, 1, 4}, {0, 1, 0}, 36);
        cam.haze = cam.glow = cam.flare = 0;
        if (seconds == 0) panel.draw(M(0xffffff, 0, .6, .6), map);
        if (seconds == 2) {
            push();
            move(0, 1, 0);
            Mesh(parcel).draw({}, labelMap); // Temporary dies before encoding.
            pop();
        }
        if (seconds == 3) panel.draw(0xffff22);
    };
    assert(renderFrames(cfg, draw, file) == 0);
    constexpr int w = 320, h = 180, size = 4 * w * h;
    vector<uint8_t> data(cfg.frames * size);
    std::rewind(file);
    assert(fread(data.data(), 1, data.size(), file) == data.size());
    fclose(file);
    auto dominant = [&](int x, int y, int c) {
        auto p = data.data() + 4 * (w * y + x);
        assert(p[c] > p[(c + 1) % 3] + 80 && p[c] > p[(c + 2) % 3] + 80);
    };
    dominant(125, 55, 2); // top left, BGRA red
    dominant(195, 55, 1);
    dominant(125, 125, 0);
    for (int a = 0; a < cfg.frames; ++a)
        for (int b = 0; b < a; ++b)
            assert((memcmp(&data[a * size], &data[b * size], size) == 0) ==
                   (cfg.timestamps[a] == cfg.timestamps[b]));
    puts("OBJ validation, UV orientation, image upload, draw lifetime and mesh reset passed.");
}
