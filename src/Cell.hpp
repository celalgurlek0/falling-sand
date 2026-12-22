#pragma once

#include "raylib.h"
#include "Matter.hpp"

#include <cstdint>
#include <random>

namespace Cells{

    struct Cell {
        Matters::Type type = Matters::Type::Empty;
        Color color = BLACK;

        int life_frame = -1;
        uint32_t frame = 0;
    };

    inline Cell create(Matters::Type type, std::mt19937& rng) {
        const Matters::Props& p = Matters::getProps(type);

        Color c = p.palette[0];
        if (p.colorCount > 1) {
            std::uniform_int_distribution<size_t> dist(0, p.colorCount - 1);
            c = p.palette[dist(rng)];
        }
        return { type, c, p.max_life_frame, 0 };
    }
}