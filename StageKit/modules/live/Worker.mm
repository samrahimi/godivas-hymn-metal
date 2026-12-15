// One build per process. No scene addresses or C++ objects cross a reload.
#include <StageKit/Renderer.h>
#include <StageKit/Scene.h>
#include <StageKit/Window.h>
#include "Channel.h"

StageKit::Application *stageKitGame();
void stageKitLiveDraw(float seconds);

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    @autoreleasepool {
        auto device = MTLCreateSystemDefaultDevice();
        if (!device) return 2;
        StageKit::Renderer renderer;
        renderer.init(device, std::atoi(argv[1]));
        auto target = renderer.captureTarget();
        size_t row = 4 * renderer.W;
        std::vector<unsigned char> pixels(row * renderer.H);

        auto game = stageKitGame();
        uint64_t tick = 0;
        std::vector<Live::Key> keys;
        if (game) {
            game->start();
            renderer.paintUI = [game](CGContextRef c) { game->paintUI(c); };
        }

        // stdin is a private full-duplex socket. Leave stdout and stderr free
        // for ordinary logging from the scene.
        Live::Frame frame;
        while (Live::transfer(STDIN_FILENO, &frame, sizeof(frame), false)) {
            @autoreleasepool {
                if (game) {
                    // A new build replays inputs from tick zero. The current
                    // build advances only the steps since the previous frame.
                    keys.resize(frame.keys);
                    if (!Live::transfer(STDIN_FILENO, keys.data(), keys.size() * sizeof(Live::Key), false))
                        return 0;
                    auto advance = [&](uint64_t end) {
                        while (tick < end) {
                            game->tick(float(StageKit::Clock::step));
                            ++tick;
                        }
                    };
                    for (auto key : keys) {
                        advance(key.tick);
                        game->dispatchKey(key.code, key.down, key.repeat);
                    }
                    advance(uint64_t(frame.seconds * 120));
                    StageKit::reset(float(tick * StageKit::Clock::step));
                    game->draw();
                } else {
                    StageKit::reset(float(frame.seconds));
                    stageKitLiveDraw(float(frame.seconds));
                }
                renderer.render(target);
                renderer.wait();
                [target getBytes:pixels.data() bytesPerRow:row
                      fromRegion:MTLRegionMake2D(0, 0, renderer.W, renderer.H) mipmapLevel:0];
                if (!Live::transfer(STDIN_FILENO, pixels.data(), pixels.size(), true)) return 0;
            }
        }
    }
}
