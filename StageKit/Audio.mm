#include "Audio.h"
#import <AVFoundation/AVFoundation.h>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace StageKit {

AudioBank::AudioBank(std::vector<AudioClip> samples, std::vector<float> rates, Layer stream)
    : clips(std::move(samples)), pitches(std::move(rates)), layer(std::move(stream)) {
    if (clips.size() > capacity) throw std::invalid_argument("An audio bank supports up to 32 clips");
    for (float step : pitches)
        if (!(step > 0 && std::isfinite(step)))
            throw std::invalid_argument("Audio pitch multipliers must be positive and finite");
}

void AudioBank::play(int cue) noexcept {
    if (cue >= 0 && unsigned(cue) < clips.size())
        requests.fetch_or(1u << cue, std::memory_order_relaxed);
}

void AudioBank::mute(bool enabled) noexcept {
    quiet.store(enabled, std::memory_order_relaxed);
}

void AudioBank::render(float *out, unsigned frames) noexcept {
    if (!frames) return;
    const auto bits = requests.exchange(0, std::memory_order_relaxed);
    for (unsigned k = 0; k < clips.size(); ++k) {
        if (!(bits & (1u << k)) || delay[k] || clips[k].pcm.size() < 2) continue;
        for (auto &v : voices) {
            if (v.id >= 0) continue;
            const bool vary = clips[k].varyPitch && !pitches.empty();
            v = {int(k), 0, vary ? pitches[variation++ % pitches.size()] : 1.f};
            delay[k] = clips[k].interval;
            break;
        }
    }
    // The cooldown includes this block, whose size can change between callbacks.
    for (unsigned k = 0; k < clips.size(); ++k) delay[k] = delay[k] > frames ? delay[k] - frames : 0;
    std::fill(out, out + frames, 0.f);
    for (auto &v : voices) {
        if (v.id < 0) continue;
        const auto &clip = clips[v.id].pcm;
        for (unsigned i = 0; i < frames && v.offset < clip.size() - 1; ++i) {
            const auto j = static_cast<unsigned>(v.offset);
            out[i] += clip[j] + (clip[j + 1] - clip[j]) * (v.offset - j);
            v.offset += v.step;
        }
        if (v.offset >= clip.size() - 1) v.id = -1;
    }
    if (layer) layer(out, frames);
    const float target = quiet.load(std::memory_order_relaxed) ? 0 : 1;
    for (unsigned i = 0; i < frames; ++i) {
        level += std::clamp(target - level, -.004f, .004f);
        // Short mute ramps avoid clicks. Smooth saturation leaves music headroom.
        float a = out[i];
        out[i] = level * a / sqrtf(1 + 4 * a * a);
    }
}

struct AudioOutput::Backend {
    AVAudioPlayer *music = nil;
    AVAudioEngine *engine = nil;
};

AudioOutput::AudioOutput() : backend(std::make_unique<Backend>()) {}
AudioOutput::~AudioOutput() {
    [backend->engine stop];
    [backend->music stop];
}

bool AudioOutput::start(const std::shared_ptr<AudioBank> &bank) {
    if (!bank) return false;
    [backend->engine stop];
    backend->engine = nil;
    @try {
        AVAudioEngine *engine = [AVAudioEngine new];
        AVAudioFormat *device = [engine.outputNode outputFormatForBus:0];
        if (!device.channelCount || device.sampleRate <= 0) return false;
        AVAudioFormat *format =
            [[AVAudioFormat alloc] initStandardFormatWithSampleRate:AudioBank::sampleRate channels:1];
        // Capture by value so a delayed callback cannot outlive the bank.
        auto samples = bank;
        AVAudioSourceNode *source = [[AVAudioSourceNode alloc]
            initWithFormat:format
               renderBlock:^OSStatus(BOOL *silent, const AudioTimeStamp *, AVAudioFrameCount frames,
                                     AudioBufferList *data) {
                   samples->render(static_cast<float *>(data->mBuffers[0].mData), frames);
                   if (silent) *silent = NO;
                   return 0;
               }];
        [engine attachNode:source];
        [engine connect:source to:engine.mainMixerNode format:format];
        [engine prepare];
        if (![engine startAndReturnError:nil]) return false;
        backend->engine = engine;
        return true;
    } @catch (NSException *exception) {
        return false;
    }
}

bool AudioOutput::loadMusic(const char *path, bool loop) {
    if (!path || !*path) return false;
    NSString *file = [NSString stringWithUTF8String:path];
    if (!file) return false;
    NSURL *url = [NSURL fileURLWithPath:file];
    AVAudioPlayer *track = [[AVAudioPlayer alloc] initWithContentsOfURL:url error:nil];
    if (![track prepareToPlay]) return false;
    track.numberOfLoops = loop ? -1 : 0;
    [backend->music stop];
    backend->music = track;
    return true;
}

void AudioOutput::musicVolume(float volume, double fadeSeconds) {
    volume = std::clamp(volume, 0.f, 1.f);
    if (fadeSeconds > 0)
        [backend->music setVolume:volume fadeDuration:fadeSeconds];
    else
        backend->music.volume = volume;
}

void AudioOutput::playMusic(double seekSeconds) {
    if (seekSeconds >= 0) backend->music.currentTime = seekSeconds;
    if (!backend->music.playing) [backend->music play];
}

void AudioOutput::pauseMusic() {
    [backend->music pause];
}

} // namespace StageKit
