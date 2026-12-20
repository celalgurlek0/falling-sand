#pragma once

#include "raylib.h"
#include <array>
#include <cstdint>

namespace Matters {

    enum class Phase : uint8_t {
        Empty,
        Solid,
        Powder,
        Liquid,
        Gas,
        Count
    };
    enum class Type : uint8_t {
        Empty,
        Sand,
        Stone,
        Water,
        Steam,
        Count
    };
    struct Props {
        float density;
        Phase phase;
        std::array<Color, 4> palette;
        size_t colorCount;
    };

    inline constexpr std::array<Props, static_cast<size_t>(Type::Count)> kTable = {{
        { 0.00f, Phase::Empty,  {{ BLACK }}, 1 }, // Empty
        { 1.40f, Phase::Powder, {{ {218,195,145,255}, {210,185,134,255}, {226,204,155,255}, {202,178,128,255} }}, 4 }, // Sand
        { 2.50f, Phase::Solid,  {{ {128,128,128,255}, {118,120,124,255}, {138,138,136,255}, {108,110,114,255} }}, 4 }, // Stone
        { 1.00f, Phase::Liquid, {{ { 41,144,215,255}, { 36,138,210,255}, { 46,150,220,255} }}, 3 }, // Water
        { 0.05f, Phase::Gas,    {{ {225,232,238,175}, {240,244,248,155}, {205,215,225,190}, {218,228,236,165} }}, 4 } // Steam
    }};

    inline const Props& getProps(Type type) {
        return kTable[static_cast<size_t>(type)];
    }
}