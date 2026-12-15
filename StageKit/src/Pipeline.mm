#include "Pipeline.h"
#include "FontAtlas.h"
#include "Mesh.h"
#include "Shaders.inc"

namespace StageKit::detail {
void Frame::wait() {
    if (!command) return;
    [command waitUntilCompleted];
    if (command.error) {
        NSLog(@"Metal render error %@", command.error);
        abort();
    }
    command = nil;
}

Tex Pipeline::make(int x, int y, MTLPixelFormat fmt, Usage usage) {
    auto desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt
                                                                   width:x
                                                                  height:y
                                                               mipmapped:NO];
    desc.storageMode = usage == Usage::Readback ? MTLStorageModeShared : MTLStorageModePrivate;
    desc.usage = MTLTextureUsageShaderRead |
                 (usage == Usage::Target ? MTLTextureUsageRenderTarget : MTLTextureUsageShaderWrite);
    auto texture = [gpu newTextureWithDescriptor:desc];
    if (!texture) {
        fprintf(stderr, "Unable to allocate %d x %d Metal texture\n", x, y);
        abort();
    }
    return texture;
}
Kernel Pipeline::kernel(NSString *name) {
    NSError *err = nil;
    auto a = [gpu newComputePipelineStateWithFunction:[lib newFunctionWithName:name] error:&err];
    if (!a) {
        NSLog(@"%@", err);
        abort();
    }
    return a;
}
Pipe Pipeline::renderPipe(int sh) {
    auto d = [[MTLRenderPipelineDescriptor alloc] init];
    d.vertexFunction = [lib newFunctionWithName:@"geometry"];
    if (sh != 1) {
        d.fragmentFunction = [lib newFunctionWithName:sh == 2 ? @"mirror" : @"surface"];
        d.colorAttachments[0].pixelFormat = MTLPixelFormatRGBA16Float;
        if (!sh) d.colorAttachments[1].pixelFormat = MTLPixelFormatRGBA16Float;
    }
    d.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
    NSError *err = nil;
    auto a = [gpu newRenderPipelineStateWithDescriptor:d error:&err];
    if (!a) {
        NSLog(@"%@", err);
        abort();
    }
    return a;
}

Pipeline::Pipeline(id<MTLDevice> device, int width, float ss, int side, const AtlasConfig &fonts,
                   bool readback)
    : gpu(device), W(width), H(W * 9 / 16) {
    if (!gpu || width < 64 || width > 16384 || !std::isfinite(ss) || ss < 1 || width * ss > 16384) {
        std::fputs("StageKit requires Metal and a render width from 64 to 16384 pixels.\n", stderr);
        std::abort();
    }
    int w = roundf(W * ss), h = roundf(H * ss);
    queue = [gpu newCommandQueue];
    NSError *err = nil;
    auto src = [NSString stringWithUTF8String:shaderSource];
    lib = [gpu newLibraryWithSource:src options:nil error:&err];
    if (!lib) {
        NSLog(@"Shader compilation failed: %@", err);
        abort();
    }
    atlas = makeAtlas(gpu, fonts);
    auto cmd = [queue commandBuffer];
    auto enc = [cmd blitCommandEncoder];
    [enc generateMipmapsForTexture:atlas];
    [enc endEncoding];
    [cmd commit];
    solid = renderPipe(0);
    shadow = renderPipe(1);
    mirror = renderPipe(2);
    auto refDesc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA16Float
                                                                      width:W * 3 / 4
                                                                     height:H * 3 / 4
                                                                  mipmapped:YES];
    refDesc.storageMode = MTLStorageModePrivate;
    refDesc.usage = MTLTextureUsageShaderRead | MTLTextureUsageRenderTarget;
    reflection = [gpu newTextureWithDescriptor:refDesc];
    accum = make(W, H, MTLPixelFormatRGBA16Float, Usage::Compute);
    refZ = make(W * 3 / 4, H * 3 / 4, MTLPixelFormatDepth32Float);
    lit = kernel(@"illuminate");
    down = kernel(@"pyramid");
    post = kernel(@"develop");
    auto ds = [MTLDepthStencilDescriptor new];
    ds.depthWriteEnabled = YES;
    ds.depthCompareFunction = MTLCompareFunctionLess;
    dtest = [gpu newDepthStencilStateWithDescriptor:ds];
    shade = make(side, side, MTLPixelFormatDepth32Float);
    paint = make(w, h, MTLPixelFormatRGBA16Float);
    normals = make(w, h, MTLPixelFormatRGBA16Float);
    depth = make(w, h, MTLPixelFormatDepth32Float);
    hdr = make(w, h, MTLPixelFormatRGBA16Float, Usage::Compute);
    for (int i = 0; i < 5; i++)
        glow[i] =
            make(max(1, w >> (i + 1)), max(1, h >> (i + 1)), MTLPixelFormatRGBA16Float, Usage::Compute);

    for (auto &frame : frames)
        frame.color = make(W, H, MTLPixelFormatBGRA8Unorm, readback ? Usage::Readback : Usage::Compute);
    for (int i = 0; i < Count; i++) {
        Mesh m = mesh(i);
        vertex[i] = [gpu newBufferWithBytes:m.v.data()
                                     length:m.v.size() * sizeof(Vertex)
                                    options:MTLResourceStorageModeShared];
        nidx[i] = m.idx.size();
        indices[i] = [gpu newBufferWithBytes:m.idx.data()
                                      length:nidx[i] * sizeof(uint16_t)
                                     options:MTLResourceStorageModeShared];
    }
}
Pipeline::~Pipeline() {
    wait();
}
void Pipeline::wait() {
    for (auto &frame : frames) frame.wait();
}

Frame &Pipeline::encode(int slot, int sample, int samples) {
    if (nstack != 0) {
        fprintf(stderr, "Unbalanced transform stack (%d)\n", nstack);
        abort();
    }
    auto &frame = frames[slot];
    frame.wait();
    Cmd cmd = [queue commandBuffer];
    frame.command = cmd;
    Uniforms u = uniforms();
    u.lens.z = sample;
    u.lens.w = samples;
    // Low discrepancy film-plane offsets distribute highlights over subpixels.
    if (samples > 1) {
        float dx = ((sample + .5f) / samples - .5f) * 1.15f / W;
        float dy = (((sample * 2) % samples + .5f) / samples - .5f) * 1.15f / H;
        if (samples == 2) dy = -dx * W / H;
        for (int j = 0; j < 4; j++) {
            u.vp.columns[j].x += dx * u.vp.columns[j].w;
            u.vp.columns[j].y += dy * u.vp.columns[j].w;
        }
        u.inv = simd_inverse(u.vp);
    }

    int offsets[Count], total = 0;
    for (int i = 0; i < Count; i++) {
        offsets[i] = total;
        total += inst[i].size();
    }
    frame.count = total;
    // Grow each slot on demand, after its previous command has retired.
    if (!frame.instances || frame.instances.length < total * sizeof(Instance)) {
        size_t capacity = 1024;
        while (capacity < size_t(total)) capacity *= 2;
        frame.instances = [gpu newBufferWithLength:capacity * sizeof(Instance)
                                           options:MTLResourceStorageModeShared];
        if (!frame.instances) {
            std::fputs("Out of instance memory\n", stderr);
            std::abort();
        }
    }
    auto ptr = static_cast<Instance *>(frame.instances.contents);
    for (int i = 0; i < Count; i++) std::copy(inst[i].begin(), inst[i].end(), ptr + offsets[i]);

    // Reflection, shadow map, then the main color and normal buffers.
    for (int s = 2; s >= 0; s--) {
        auto desc = [MTLRenderPassDescriptor renderPassDescriptor];
        desc.depthAttachment.texture = s == 2 ? refZ : (s ? shade : depth);
        desc.depthAttachment.loadAction = MTLLoadActionClear;
        desc.depthAttachment.clearDepth = 1;
        desc.depthAttachment.storeAction = MTLStoreActionStore;
        if (!s)
            for (int i = 0; i < 2; i++) {
                desc.colorAttachments[i].texture = i ? normals : paint;
                desc.colorAttachments[i].loadAction = MTLLoadActionDontCare;
                desc.colorAttachments[i].storeAction = MTLStoreActionStore;
            }
        if (s == 2) {
            desc.colorAttachments[0].texture = reflection;
            desc.colorAttachments[0].loadAction = MTLLoadActionClear;
            desc.colorAttachments[0].storeAction = MTLStoreActionStore;
            desc.depthAttachment.storeAction = MTLStoreActionDontCare;
        }
        auto e = [cmd renderCommandEncoderWithDescriptor:desc];
        [e setRenderPipelineState:s == 2 ? mirror : (s ? shadow : solid)];
        [e setDepthStencilState:dtest];
        [e setCullMode:MTLCullModeBack];
        [e setFrontFacingWinding:s == 2 ? MTLWindingClockwise : MTLWindingCounterClockwise];
        [e setVertexBytes:&u length:sizeof(u) atIndex:0];
        if (s != 1) [e setFragmentTexture:atlas atIndex:0];
        if (s == 2) [e setFragmentBytes:&u length:sizeof(u) atIndex:0];
        for (int i = 0; i < Count; i++)
            if (!inst[i].empty() && (s != 1 || i != TextShape)) {
                int pass[2] = {i, s};
                [e setVertexBuffer:vertex[i] offset:0 atIndex:1];
                [e setVertexBuffer:frame.instances offset:offsets[i] * sizeof(Instance) atIndex:2];
                [e setVertexBytes:pass length:sizeof(pass) atIndex:3];
                [e drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                              indexCount:nidx[i]
                               indexType:MTLIndexTypeUInt16
                             indexBuffer:indices[i]
                       indexBufferOffset:0
                           instanceCount:inst[i].size()];
            }
        if (drawGeometry) drawGeometry(e, s);
        [e endEncoding];
    }
    auto mip = [cmd blitCommandEncoder];
    [mip generateMipmapsForTexture:reflection];
    [mip endEncoding];
    auto run = [&](Kernel k, std::initializer_list<Tex> textures) {
        auto e = [cmd computeCommandEncoder];
        [e setComputePipelineState:k];
        int i = 0;
        [e setBytes:&u length:sizeof(u) atIndex:0];
        for (Tex x : textures) [e setTexture:x atIndex:i++];
        Tex o = *textures.begin();
        [e dispatchThreads:MTLSizeMake(o.width, o.height, 1)
            threadsPerThreadgroup:MTLSizeMake(16, 8, 1)];
        [e endEncoding];
    };
    run(lit, {hdr, paint, normals, depth, shade, reflection});
    for (int i = 0; i < 5; i++) run(down, {glow[i], i ? glow[i - 1] : hdr});
    run(post, {frame.color, hdr, glow[0], glow[1], glow[2], glow[3], glow[4], accum});

    return frame;
}
} // namespace StageKit::detail
