#pragma once

#include <cstdint>
#include "raylib.h"

enum class CellType : uint8_t {
    Empty,
    Sand,
    Stone,
    Water
};

struct Cell {
    CellType type = CellType::Empty;
    Color color = BLACK;

    uint32_t frame = 0;
};