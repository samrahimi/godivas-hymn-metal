#include "Offline.h"
#include "src/Pipeline.h"
#include <cerrno>
#include <chrono>
#include <climits>

namespace StageKit {
using namespace detail;

static bool cut(const Cam &first, const Cam &next) {
    return len(first.pos - next.pos) > .76f || len(first.look - next.look) > .55f ||
           fabsf(first.roll - next.roll) > .053f || fabsf(first.fov - next.fov) > 1.65f;
}

int renderFrames(const ExportSettings &s, const DrawFrame &draw, FILE *out, const AtlasConfig &atlas) {
    if (!draw || !out || s.width < 64 || s.width > 16384 || !std::isfinite(s.supersample) ||
        s.supersample < 1 || s.width * s.supersample > 16384 || s.frames < 1 || s.samples < 1 ||
        s.samples > 6 || s.frames > INT_MAX / s.samples || !(s.fps > 0 && std::isfinite(s.fps)) ||
        !std::isfinite(s.start) || (!s.timestamps.empty() && s.timestamps.size() != size_t(s.frames))) {
        std::fputs("Invalid export settings or missing output stream.\n", stderr);
        return 1;
    }
    for (double stamp : s.timestamps)
        if (!std::isfinite(stamp)) return 1;
    @autoreleasepool {
        auto device = MTLCreateSystemDefaultDevice();
        if (!device) {
            std::fputs("No Metal device.\n", stderr);
            return 2;
        }
        Pipeline pipeline(device, s.width, s.supersample, s.width >= 1280 ? 3072 : 1536, atlas, true);
        int height = s.width * 9 / 16;
        std::vector<unsigned char> pixels(size_t(s.width) * height * 4);
        auto flush = [&](int n) {
            if (n % s.samples != s.samples - 1) return true;
            auto &frame = pipeline.frames[n % bufferedFrames];
            frame.wait();
            [frame.color getBytes:pixels.data()
                      bytesPerRow:s.width * 4
                       fromRegion:MTLRegionMake2D(0, 0, s.width, height)
                      mipmapLevel:0];
            return std::fwrite(pixels.data(), 1, pixels.size(), out) == pixels.size();
        };
        auto evaluate = [&](float seconds) {
            reset(seconds);
            draw(seconds);
        };
        auto started = std::chrono::steady_clock::now();
        Cam first;
        const int total = s.frames * s.samples;
        for (int n = 0; n < total; n++) @autoreleasepool {
                // Return completed frames in submission order before reusing a slot.
                if (n >= bufferedFrames && !flush(n - bufferedFrames)) return 3;
                int index = n / s.samples, sample = n % s.samples;
                double at = s.timestamps.empty() ? s.start + index / s.fps : s.timestamps[index];
                evaluate(at + (double(sample) / s.samples) * .43 / s.fps);
                if (!sample)
                    first = cam;
                else if (cut(first, cam))
                    evaluate(at);
                auto &frame = pipeline.encode(n % bufferedFrames, sample, s.samples);
                [frame.command commit];
                if (index > 0 && index % 300 == 0 && !sample) {
                    double sec =
                        std::chrono::duration<double>(std::chrono::steady_clock::now() - started)
                            .count();
                    std::fprintf(stderr, "%.2fs | frame %d/%d | %d objects | %.2f fps\n", t, index + 1,
                                 s.frames, frame.count, index / sec);
                }
            }
        for (int n = std::max(0, total - bufferedFrames); n < total; n++)
            if (!flush(n)) return 3;
        return std::fflush(out) == 0 ? 0 : 3;
    }
}

static bool number(const char *value, double &result) {
    char *end = nullptr;
    errno = 0;
    result = std::strtod(value, &end);
    return value != end && !*end && errno == 0 && std::isfinite(result);
}
static bool integer(const char *value, int &result) {
    double n;
    if (!number(value, n) || n < INT_MIN || n > INT_MAX || n != std::floor(n)) return false;
    result = int(n);
    return true;
}

int renderCLI(int argc, char **argv, const DrawFrame &draw, const AtlasConfig &atlas) {
    ExportSettings s;
    s.fps = 30;
    double scale = 1;
    const char *shutter = std::getenv("SHUTTER");
    if (argc < 3 || !integer(argv[1], s.width) || !number(argv[2], s.start) ||
        (argc > 3 && !integer(argv[3], s.frames)) || (argc > 4 && !number(argv[4], s.fps)) ||
        (argc > 5 && !number(argv[5], scale)) || (shutter && !integer(shutter, s.samples)) ||
        (argc > 6 && argc - 6 != s.frames)) {
        std::fputs(
            "Usage: render width seconds [frames [fps [supersample [one timestamp per frame ...]]]]\n",
            stderr);
        return 1;
    }
    s.samples = std::clamp(s.samples, 1, 6);
    s.supersample = float(scale);
    for (int i = 6; i < argc; i++) {
        double stamp;
        if (!number(argv[i], stamp)) return 1;
        s.timestamps.push_back(stamp);
    }
    return renderFrames(s, draw, stdout, atlas);
}
} // namespace StageKit
