#include "Mesh.h"
#include "../../src/Pipeline.h"
#import <ImageIO/ImageIO.h>
#import <MetalKit/MTKTextureLoader.h>
#include <stdexcept>

namespace StageKit::Meshes {
struct Texture::Image {
    CGImageRef source;
    Tex texture = nil;

    explicit Image(CGImageRef image) : source(image) {}
    ~Image() { CGImageRelease(source); }

    Tex upload(id<MTLDevice> gpu) {
        if (texture.device == gpu) return texture;
        auto loader = [[MTKTextureLoader alloc] initWithDevice:gpu];
        NSError *error = nil;
        texture = [loader newTextureWithCGImage:source
                                       options:@{MTKTextureLoaderOptionSRGB : @YES,
                                                 MTKTextureLoaderOptionGenerateMipmaps : @YES,
                                                 MTKTextureLoaderOptionOrigin : MTKTextureLoaderOriginBottomLeft}
                                         error:&error];
        if (!texture) throw std::runtime_error(error.localizedDescription.UTF8String ?: "Texture upload failed");
        return texture;
    }
};

Texture::Texture(const string &path) {
    auto url = [NSURL fileURLWithFileSystemRepresentation:path.c_str() isDirectory:NO relativeToURL:nil];
    auto file = CGImageSourceCreateWithURL((__bridge CFURLRef)url, nullptr);
    if (!file) throw std::runtime_error("Cannot open image: " + path);
    auto cg = CGImageSourceCreateImageAtIndex(file, 0, nullptr);
    CFRelease(file);
    if (!cg) throw std::runtime_error("Cannot decode image: " + path);
    image = std::make_shared<Image>(cg);
}

Texture::Texture(int width, int height, const vector<uint8_t> &rgba) {
    if (width <= 0 || height <= 0 || width > 16384 || height > 16384 ||
        rgba.size() != size_t(width) * height * 4)
        throw std::invalid_argument("Expected width x height RGBA pixels");
    auto bytes = CFDataCreate(nullptr, rgba.data(), rgba.size());
    auto provider = CGDataProviderCreateWithCFData(bytes);
    auto cs = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto cg = CGImageCreate(width, height, 8, 32, size_t(width) * 4, cs, kCGImageAlphaNoneSkipLast,
                            provider, nullptr, false, kCGRenderingIntentDefault);
    CGColorSpaceRelease(cs);
    CGDataProviderRelease(provider);
    CFRelease(bytes);
    if (!cg) throw std::runtime_error("Cannot create RGBA image");
    image = std::make_shared<Image>(cg);
}

struct Mesh::Geometry {
    // Use the two spare components in the same vertex format as the primitives.
    struct Packed { F4 position, normal; };
    vector<Packed> vertices;
    vector<uint32_t> indices;
    detail::Buf positions = nil, elements = nil;

    explicit Geometry(Data data) : indices(std::move(data.indices)) {
        if (indices.empty() || indices.size() % 3)
            throw std::invalid_argument("Expected triangle triples");
        for (auto i : indices)
            if (i >= data.vertices.size()) throw std::out_of_range("Mesh index outside vertex array");
        vertices.reserve(data.vertices.size());
        for (const auto &v : data.vertices) {
            if (!std::isfinite(dot(v.position, v.position)) || !std::isfinite(dot(v.normal, v.normal)) ||
                len(v.normal) < 1.e-8f || !std::isfinite(v.u) || !std::isfinite(v.v))
                throw std::invalid_argument("Expected finite vertices with nonzero normals");
            vertices.push_back({v.position.f(v.u), norm(v.normal).f(v.v)});
        }
    }
    void upload(id<MTLDevice> gpu) {
        if (positions.device == gpu && elements.device == gpu) return;
        positions = [gpu newBufferWithBytes:vertices.data() length:vertices.size() * sizeof(Packed)
                                    options:MTLResourceStorageModeShared];
        elements = [gpu newBufferWithBytes:indices.data() length:indices.size() * sizeof(uint32_t)
                                   options:MTLResourceStorageModeShared];
        if (!positions || !elements) throw std::runtime_error("Mesh exceeds available GPU memory");
    }
};

Mesh::Mesh(Data data) : geometry(std::make_shared<Geometry>(std::move(data))) {}

void Mesh::draw(M tint, const Texture &texture) const {
    struct Draw {
        std::shared_ptr<Geometry> mesh;
        std::shared_ptr<Texture::Image> map;
        Instance instance;
    };
    // Retain immutable snapshots until the next reset. Metal command buffers
    // retain the underlying resources until the GPU is finished with them.
    static vector<Draw> list;
    list.push_back({geometry, texture.image, {cur, tint.col.f(tint.glow), {tint.metal, tint.rough}}});
    detail::clearGeometry = [] { list.clear(); };
    detail::drawGeometry = [](id<MTLRenderCommandEncoder> encoder, int pass) {
        static_assert(TextShape == 11 && Count == 12, "Match mesh kind with film.metal");
        for (const auto &draw : list) {
            auto &g = *draw.mesh;
            g.upload(encoder.device);
            int params[2] = {draw.map ? int(Count) : -1, pass};
            if (pass != 1 && draw.map)
                [encoder setFragmentTexture:draw.map->upload(encoder.device) atIndex:0];
            [encoder setVertexBuffer:g.positions offset:0 atIndex:1];
            [encoder setVertexBytes:&draw.instance length:sizeof(Instance) atIndex:2];
            [encoder setVertexBytes:params length:sizeof(params) atIndex:3];
            [encoder drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                               indexCount:g.indices.size()
                                indexType:MTLIndexTypeUInt32
                              indexBuffer:g.elements
                        indexBufferOffset:0];
        }
    };
}
} // namespace StageKit::Meshes
