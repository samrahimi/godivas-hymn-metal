#pragma once
#include "../Renderer.h"
#include "../Scene.h"
#import <CoreText/CoreText.h>

namespace StageKit::detail {
static CTFontRef faceForSlot(const Typeface &style) {
    if (style.file.empty()) {
        NSString *name = [NSString stringWithUTF8String:style.name.c_str()];
        return CTFontCreateWithName((__bridge CFStringRef)name, style.points, nullptr);
    }
    auto provider = CGDataProviderCreateWithFilename(style.file.c_str());
    auto ref = provider ? CGFontCreateWithDataProvider(provider) : nullptr;
    if (!ref) {
        fprintf(stderr, "Cannot load font %s\n", style.file.c_str());
        abort();
    }
    CTFontRef face = CTFontCreateWithGraphicsFont(ref, style.points, nullptr, nullptr);
    if (style.weight > 0) {
        auto desc = CTFontCopyFontDescriptor(face);
        auto tuned = CTFontDescriptorCreateCopyWithVariation(desc, (__bridge CFNumberRef) @(0x77676874),
                                                             style.weight);
        auto heavy = CTFontCreateCopyWithAttributes(face, style.points, nullptr, tuned);
        CFRelease(tuned);
        CFRelease(desc);
        if (heavy) {
            CFRelease(face);
            face = heavy;
        }
    }
    CGFontRelease(ref);
    CGDataProviderRelease(provider);
    return face;
}
static Tex makeAtlas(id<MTLDevice> gpu, const AtlasConfig &config) {
    styles = config.fonts;
    constexpr int W = 24 * cell, H = 32 * cell;
    vector<unsigned char> pixels(W * H);
    auto cs = CGColorSpaceCreateDeviceGray();
    auto ctx = CGBitmapContextCreate(pixels.data(), W, H, 8, W, cs, kCGImageAlphaNone);
    CGContextSetGrayFillColor(ctx, 1, 1);
    for (int font = 0; font < fontCount; font++) {
        CTFontRef face = faceForSlot(styles[font]);
        if (getenv("FONTS")) {
            CFStringRef n = CTFontCopyPostScriptName(face);
            CFShow(n);
            CFRelease(n);
        }
        UniChar letterH = 'H';
        CGGlyph capH;
        CTFontGetGlyphsForCharacters(face, &letterH, &capH, 1);
        float cap =
            CTFontGetBoundingRectsForGlyphs(face, kCTFontOrientationHorizontal, &capH, nullptr, 1)
                .size.height;

        for (int l = 0; l < 96; l++) {
            int i = l + 96 * font;
            UniChar ch = l + 32;
            CGGlyph g;
            CTFontGetGlyphsForCharacters(face, &ch, &g, 1);
            CGRect box =
                CTFontGetBoundingRectsForGlyphs(face, kCTFontOrientationHorizontal, &g, nullptr, 1);
            float adv = CTFontGetAdvancesForGlyphs(face, kCTFontOrientationHorizontal, &g, nullptr, 1);
            adv += styles[font].tracking * cap;
            letters[i] = {(float)box.origin.x,
                          (float)box.origin.y,
                          (float)box.size.width,
                          (float)box.size.height,
                          adv,
                          cap};
            CGPoint p = CGPointMake(i % 24 * cell + 4 - box.origin.x,
                                    H - (i / 24) * cell - 4 - box.origin.y - box.size.height);
            CTFontDrawGlyphs(face, &g, &p, 1, ctx);
        }
        CFRelease(face);
    }
    if (config.drawDecals) config.drawDecals(ctx, H, cell);
    CGContextRelease(ctx);
    CGColorSpaceRelease(cs);
    auto desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatR8Unorm
                                                                   width:W
                                                                  height:H
                                                               mipmapped:YES];
    desc.usage = MTLTextureUsageShaderRead;
    id<MTLTexture> atlas = [gpu newTextureWithDescriptor:desc];
    [atlas replaceRegion:MTLRegionMake2D(0, 0, W, H)
             mipmapLevel:0
               withBytes:pixels.data()
             bytesPerRow:W];
    return atlas;
}
} // namespace StageKit::detail
