// Exercise the actual Metal pipeline and its C++ API without opening a window.
#include <StageKit/Offline.h>
#include <StageKit/Scene.h>
#include <StageKit/Window.h>
#include <cassert>
#include <cstring>

using namespace StageKit;

struct InputTest : Application {
    void tick(float) override {}
    void draw() override {}
};

static void keys() {
    InputTest app;
    app.dispatchKey(13, true);
    app.dispatchKey(124, true);
    V v = app.movementKeys().direction();
    assert(v.x > 0 && v.z < 0 && fabsf(len(v) - 1) < 1.e-5);
    app.releaseKeys();
    assert(len(app.movementKeys().direction()) == 0);
}

static void stream(int samples) {
    ExportSettings settings;
    settings.width = 256;
    settings.samples = samples;
    settings.frames = 7;
    settings.timestamps = {0, 1, 0, 1, 1, 0, 1};
    int calls = 0;
    auto draw = [&](float seconds) {
        assert(t == seconds && nstack == 0 && nBeam == 0 && cam.stars == 0);
        for (const auto &list : inst) assert(list.empty());
        ++calls;
        cam.stars = 1;
        camera({0, 1, 6}, {0, 1, 0});
        if (seconds < 1) {
            // One more than the first allocation. Each of three slots must grow safely.
            for (int i = 0; i < 1025; i++) box(V(i, 1, 0), {1, 1, 1}, 0xffa413);
        } else {
            ball({0, 1, 0}, 1, 0x15e7cc);
            label("B", {0, 1, 1.02}, .5, .5, 0x102035);
        }
    };
    FILE *file = std::tmpfile();
    assert(file);
    assert(renderFrames(settings, draw, file) == 0);
    assert(calls == settings.frames * samples);
    size_t stride = settings.width * (settings.width * 9 / 16) * 4;
    assert(std::ftell(file) == long(settings.frames * stride));
    std::rewind(file);
    std::vector<unsigned char> pixels(settings.frames * stride);
    assert(std::fread(pixels.data(), 1, pixels.size(), file) == pixels.size());
    std::fclose(file);
    assert(std::memcmp(pixels.data(), pixels.data() + stride, stride) != 0);
    for (int i = 2; i < settings.frames; i++) {
        int earlier = int(settings.timestamps[i]);
        assert(std::memcmp(pixels.data() + earlier * stride, pixels.data() + i * stride, stride) == 0);
    }
}

int main() {
    keys();
    reset();
    camera({0, 9, 0}, {0, 0, 0});
    auto u = uniforms();
    for (auto column : u.inv.columns)
        for (int i = 0; i < 4; ++i) assert(std::isfinite(column[i]));
    stream(1);
    stream(2);
    stream(5);
    std::puts(
        "Metal output order, temporal averaging, scene resets, buffer growth and controls passed.");
}
