#pragma once

#include "raylib.h"
#include "Matter.hpp"

#include <cstdint>
#include <random>

namespace Cells{

    struct Cell {
        Matters::Type type = Matters::Type::Air;
        Color color = BLACK;

        float temp = 20.f;
        float fuel = 0.0f;

        int life_frame = -1;
        uint32_t frame = 0;
    };

    inline Cell create(Matters::Type type, std::mt19937& rng) {
        const auto& props = Matters::getProps(type);
        const auto& palette = Matters::getColors(type);
        const auto& thermal = Matters::getThermal(type);
        const auto& chemical = Matters::getChemical(type);

        Color c = palette.colors[0];
        if (palette.count > 1) {
            std::uniform_int_distribution<size_t> dist(0, palette.count - 1);
            c = palette.colors[dist(rng)];
        }
        return { type, c, thermal.baseTemp, chemical.maxFuel, props.lifetime, 0 };
    }
}