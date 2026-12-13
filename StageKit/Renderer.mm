#include "Renderer.h"
#include "src/Pipeline.h"

namespace StageKit {
using namespace detail;
struct Renderer::Backend {
    Pipeline pipeline;
    Pipe present;
    Buf canvas[bufferedFrames];
    Tex overlays[bufferedFrames];

    Backend(id<MTLDevice> gpu, int width, const AtlasConfig &config)
        : pipeline(gpu, width, 1, 2048, config, false) {
        auto lib = pipeline.lib;
        NSError *err = nil;
        auto full = [[MTLRenderPipelineDescriptor alloc] init];
        full.vertexFunction = [lib newFunctionWithName:@"fullscreen"];
        full.fragmentFunction = [lib newFunctionWithName:@"present"];
        full.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        present = [gpu newRenderPipelineStateWithDescriptor:full error:&err];
        if (!present) {
            NSLog(@"%@", err);
            abort();
        }
        for (int i = 0; i < bufferedFrames; i++) {
            auto desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                           width:uiW
                                                                          height:uiH
                                                                       mipmapped:NO];
            desc.storageMode = MTLStorageModeShared;
            desc.usage = MTLTextureUsageShaderRead;
            canvas[i] = [gpu newBufferWithLength:uiW * uiH * 4 options:MTLResourceStorageModeShared];
            overlays[i] = [canvas[i] newTextureWithDescriptor:desc offset:0 bytesPerRow:uiW * 4];
        }
    }

    void composite(Frame &frame, int q, Tex dest, const std::function<void(CGContextRef)> &paintUI) {
        auto cmd = frame.command;
        void *pixels = canvas[q].contents;
        memset(pixels, 0, uiW * uiH * 4);
        if (paintUI) {
            CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
            CGContextRef c =
                CGBitmapContextCreate(pixels, uiW, uiH, 8, uiW * 4, cs,
                                      kCGBitmapByteOrder32Little | kCGImageAlphaPremultipliedFirst);
            CGColorSpaceRelease(cs);
            CGContextTranslateCTM(c, 0, uiH);
            CGContextScaleCTM(c, 1, -1);
            paintUI(c);
            CGContextRelease(c);
        }
        auto desc = [MTLRenderPassDescriptor renderPassDescriptor];
        desc.colorAttachments[0].texture = dest;
        desc.colorAttachments[0].loadAction = MTLLoadActionClear;
        desc.colorAttachments[0].clearColor = MTLClearColorMake(.016, .014, .046, 1);
        desc.colorAttachments[0].storeAction = MTLStoreActionStore;
        auto pass = [cmd renderCommandEncoderWithDescriptor:desc];
        double W = dest.width, H = dest.height, s = min(W / uiW, H / uiH);
        MTLViewport bounds = {(W - uiW * s) * .5, (H - uiH * s) * .5, uiW * s, uiH * s, 0, 1};
        [pass setViewport:bounds];
        [pass setRenderPipelineState:present];
        [pass setFragmentTexture:frame.color atIndex:0];
        [pass setFragmentTexture:overlays[q] atIndex:1];
        [pass drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
        [pass endEncoding];
    }
};

Renderer::Renderer() = default;
Renderer::~Renderer() = default;

void Renderer::init(id<MTLDevice> device, int width, const AtlasConfig &atlas) {
    state = std::make_unique<Backend>(device, width, atlas);
    W = width;
    H = W * 9 / 16;
    frames = 0;
}
Tex Renderer::captureTarget() const {
    auto desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatBGRA8Unorm
                                                                   width:W
                                                                  height:H
                                                               mipmapped:NO];
    desc.storageMode = MTLStorageModeShared;
    desc.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
    return [state->pipeline.gpu newTextureWithDescriptor:desc];
}
void Renderer::render(Tex destination, id<CAMetalDrawable> drawable) {
    int slot = frames++ % bufferedFrames;
    auto &frame = state->pipeline.encode(slot);
    state->composite(frame, slot, destination, paintUI);
    if (drawable) [frame.command presentDrawable:drawable];
    [frame.command commit];
}
void Renderer::wait() {
    if (state) state->pipeline.wait();
}
} // namespace StageKit
