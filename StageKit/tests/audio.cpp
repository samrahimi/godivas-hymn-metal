#include "../Audio.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <stdexcept>

using namespace StageKit;

int main() {
    // No audio device is opened. The live callback uses the same render function.
    AudioBank bank({{{.2f, .3f, 0}, 4}, {{-.2f, 0}}, {{0, .4f, 0}, 0, true}}, {.5f});
    float block[512]{};
    bank.play(-1);
    bank.play(32);
    bank.render(block, 2);
    assert(block[0] == 0 && block[1] == 0);

    bank.play(0);
    bank.play(0); // Duplicate requests in one block are coalesced.
    bank.play(1);
    bank.render(block, 2);
    assert(block[0] == 0 && block[1] > 0);
    bank.play(0);
    bank.render(block, 2);
    assert(block[0] == 0 && block[1] == 0); // Retrigger interval has not elapsed.
    bank.play(0);
    bank.render(block, 2);
    assert(block[0] > 0 && block[1] > block[0]);

    bank.play(2);
    bank.render(block, 5);
    assert(block[0] == 0 && block[4] == 0);
    assert(block[1] > 0 && block[1] == block[3] && block[2] > block[1]);

    // The next block can be larger than the previous one.
    AudioBank cooldown({{{.1f, 0}, 4}});
    cooldown.play(0);
    cooldown.render(block, 1);
    cooldown.play(0);
    cooldown.render(block, 4);
    assert(block[0] == 0);
    cooldown.play(0);
    cooldown.render(block, 1);
    assert(block[0] > 0);

    AudioBank full(std::vector<AudioClip>(16, AudioClip{{.01f, 0}}));
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 16; ++j) full.play(j);
        full.render(block, 1);
        assert(block[0] > .14f); // All voices became available at the boundary.
    }

    AudioBank sustained({{std::vector<float>(1025, .25f)}});
    sustained.play(0);
    sustained.mute(true);
    sustained.render(block, 512);
    assert(block[0] > 0 && block[511] == 0);
    sustained.mute(false);
    sustained.render(block, 512);
    assert(block[511] > block[0] && std::isfinite(block[511]));

    try {
        AudioBank invalid(std::vector<AudioClip>(AudioBank::capacity + 1));
        assert(false);
    } catch (const std::invalid_argument &) {
    }
    unsigned phase = 0;
    AudioBank mix({{{.1f, 0}}}, {}, [&](float *pcm, unsigned n) {
        for (unsigned i = 0; i < n; ++i) pcm[i] += .05f + (phase++ % 2) * .01f;
    });
    mix.play(0);
    mix.render(block, 3);
    assert(block[0] > .14f && block[1] > block[2]);
    mix.mute(true);
    mix.render(block, 512);
    assert(phase == 515 && block[511] == 0);
    std::puts("Offline audio checks passed.");
}
