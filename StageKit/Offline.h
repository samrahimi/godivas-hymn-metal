#pragma once
#include "Atlas.h"
#include <cstdio>
#include <functional>
#include <vector>

namespace StageKit {
struct ExportSettings {
    int width = 1920; // 16:9, height rounded down
    int frames = 1;
    double start = 0, fps = 60;
    float supersample = 1;
    int samples = 1;                // Temporal samples per frame
    std::vector<double> timestamps; // Optional start time for each individual frame
};

// Called after the scene has been cleared. Draw at the supplied time, in seconds.
// Multiple samples may revisit the same instant, including across camera cuts.
using DrawFrame = std::function<void(float)>;
int renderFrames(const ExportSettings &, const DrawFrame &, FILE *out = stdout,
                 const AtlasConfig &atlas = {});
// Positional arguments: width start [frames [fps [supersample [t0 t1 ...]]]]
int renderCLI(int argc, char **argv, const DrawFrame &, const AtlasConfig &atlas = {});
} // namespace StageKit
