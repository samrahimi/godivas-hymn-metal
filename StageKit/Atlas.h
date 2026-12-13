#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include <array>
#include <string>

namespace StageKit {
// The atlas holds seven ASCII faces plus four rows for optional vector art.
constexpr int fontCount = 7, cell = 192;

struct Typeface {
    std::string name = "AvenirNext-Bold"; // System PostScript name
    std::string file;                     // Optional font file overrides name
    float points = 138;
    float tracking = .043f; // Fraction of cap height
    float weight = 0;       // Optional variable-font wght axis
    float widthLimit = 1.10f;
    float heightLimit = 1.19f;
    bool stretch = false;
};

struct AtlasConfig {
    std::array<Typeface, fontCount> fonts{};
    void (*drawDecals)(CGContextRef, int height, int cellSize) = nullptr;
};
} // namespace StageKit
