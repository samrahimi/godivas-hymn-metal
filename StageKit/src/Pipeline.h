#pragma once
#include "../Renderer.h"
#include "../Scene.h"

namespace StageKit::detail {
using Buf = id<MTLBuffer>;
using Cmd = id<MTLCommandBuffer>;
using Pipe = id<MTLRenderPipelineState>;
using Kernel = id<MTLComputePipelineState>;
// Optional geometry uses the same camera and depth test in each pass.
inline void (*drawGeometry)(id<MTLRenderCommandEncoder>, int pass) = nullptr;

// A caller owns a slot until its command buffer finishes. Live frames append
// a presentation pass. Offline frames read the finished texture on the CPU.
struct Frame {
    Cmd command = nil;
    Tex color = nil;
    Buf instances = nil;
    int count = 0;
    void wait();
};
constexpr int bufferedFrames = 3;

class Pipeline {
  public:
    Pipeline(id<MTLDevice> device, int width, float scale, int shadowSize, const AtlasConfig &fonts,
             bool readback);
    ~Pipeline();
    Pipeline(const Pipeline &) = delete;
    Pipeline &operator=(const Pipeline &) = delete;
    Frame frames[bufferedFrames];
    id<MTLDevice> gpu;
    id<MTLLibrary> lib;
    Frame &encode(int slot, int sample = 0, int samples = 1);
    void wait();

  private:
    enum class Usage { Target, Compute, Readback };
    Tex make(int width, int height, MTLPixelFormat format, Usage usage = Usage::Target);
    Kernel kernel(NSString *name);
    Pipe renderPipe(int pass);
    id<MTLCommandQueue> queue;
    id<MTLDepthStencilState> dtest;
    Pipe solid, shadow, mirror;
    Kernel lit, down, post;
    Tex accum, reflection, refZ, atlas, shade, paint, normals, depth, hdr, glow[5];
    Buf vertex[Count], indices[Count];
    int nidx[Count];
    int W, H;
};
} // namespace StageKit::detail
