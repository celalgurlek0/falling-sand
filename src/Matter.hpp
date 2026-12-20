#pragma once

#include "raylib.h"
#include <array>
#include <cstdint>
#include <cstddef>

namespace Matters {

    enum class Type : uint8_t {
        Empty,
        Sand,
        Stone,
        Water,
        Count
    };
    struct Props {
        float density;
        std::array<Color, 4> palette;
        size_t colorCount;
    };

    inline constexpr std::array<Props, static_cast<size_t>(Type::Count)> kTable = {{
        { 0.00f, {{ BLACK }}, 1 }, // Empty
        { 1.40f, {{ {218,195,145,255}, {210,185,134,255}, {226,204,155,255}, {202,178,128,255} }}, 4 }, // Sand
        { 2.50f, {{ {128,128,128,255}, {118,120,124,255}, {138,138,136,255}, {108,110,114,255} }}, 4 }, // Stone
        { 1.00f, {{ { 41,144,215,255}, { 36,138,210,255}, { 46,150,220,255} }}, 3 } // Water
    }};

    inline const Props& getProps(Type type) {
        return kTable[static_cast<size_t>(type)];
    }
}