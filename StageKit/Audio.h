#pragma once

#include <array>
#include <atomic>
#include <functional>
#include <memory>
#include <vector>

namespace StageKit {

// Mono PCM at 44.1 kHz. The last value is the interpolation endpoint.
// Append a zero after the last playable sample when importing PCM.
struct AudioClip {
    std::vector<float> pcm;
    unsigned interval = 0; // Minimum gap between triggers, in samples.
    bool varyPitch = false;
};

// Configure once. Any thread can trigger a cue. Only one consumer (offline
// render or live output) should advance voices for a given bank.
class AudioBank {
  public:
    static constexpr unsigned sampleRate = 44100;
    static constexpr unsigned capacity = 32;
    // An optional continuous layer adds to the mono mix before mute and limiting.
    // Runs on the render thread. Never block, allocate or throw from this callback.
    using Layer = std::function<void(float *, unsigned)>;
    explicit AudioBank(std::vector<AudioClip> clips, std::vector<float> pitches = {}, Layer layer = {});

    void play(int cue) noexcept;
    void mute(bool enabled) noexcept;
    void render(float *out, unsigned frames) noexcept;

  private:
    std::atomic<unsigned> requests{0};
    struct Voice {
        int id = -1;
        float offset = 0, step = 1;
    };
    std::vector<AudioClip> clips;
    std::vector<float> pitches;
    Layer layer;
    std::array<Voice, 16> voices;
    std::array<unsigned, capacity> delay{};
    std::atomic<bool> quiet{false};
    unsigned variation = 0;
    float level = 1;
};

// Owns the native playback objects. Music and PCM effects can be used
// independently. Keep the output alive for as long as it should be audible.
class AudioOutput {
  public:
    AudioOutput();
    ~AudioOutput();
    bool start(const std::shared_ptr<AudioBank> &bank);
    bool loadMusic(const char *path, bool loop = true);
    void musicVolume(float volume, double fadeSeconds = 0);
    void playMusic(double seekSeconds = -1);
    void pauseMusic();

  private:
    struct Backend;
    std::unique_ptr<Backend> backend;
};

} // namespace StageKit
