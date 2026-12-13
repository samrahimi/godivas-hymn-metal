#pragma once
#include "Atlas.h"
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>
#include <functional>
#include <memory>

namespace StageKit {
constexpr int uiW = 1600, uiH = 900;
using Tex = id<MTLTexture>;

// Low-level Objective-C++ access for render targets and custom Metal hosts.
// C++ games and animations can use Window.h or Offline.h directly.
class Renderer {
    struct Backend;
    std::unique_ptr<Backend> state;

  public:
    int W = 0, H = 0, frames = 0;
    std::function<void(CGContextRef)> paintUI;
    Renderer();
    ~Renderer();
    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;
    void init(id<MTLDevice> device, int width = 1600, const AtlasConfig &atlas = {});
    Tex captureTarget() const;
    void render(Tex destination, id<CAMetalDrawable> drawable = nil);
    void wait();
};
} // namespace StageKit
