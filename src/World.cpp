#include "World.hpp"
#include <algorithm>
#include <random>

namespace {
    constexpr Color kEmptyColor = BLACK;
    constexpr Color kSandColor  = { 218, 195, 145, 255 };
    constexpr Color kStoneColor = { 128, 128, 128, 255 };
    constexpr Color kWaterColor = {  41, 144, 215, 255 };

    constexpr float kSandDensity  = 1.40f;
    constexpr float kStoneDensity = 2.50f;
    constexpr float kWaterDensity = 1.00f;
}

World::World(int simW, int simH)
    : m_width(simW),
      m_height(simH),
      m_grid(simW * simH, CellType::Empty),
      m_pixels(simW * simH, kEmptyColor),
      m_handledPixels(simW * simH, 0),
      m_rng(std::random_device{}())
{
}

void World::setCell(int x, int y, CellType type) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;

    int index = getIndexAt(x, y);
    m_grid[index] = type;
    m_pixels[index] = getColorForType(type);
}

void World::swapCells(int x1, int y1, int x2, int y2) {
    CellType obj1 = m_grid[getIndexAt(x1, y1)];
    setCell(x1, y1, m_grid[getIndexAt(x2, y2)]);
    setCell(x2, y2, obj1);
}

Color* World::getPixels() {
    return m_pixels.data();
}

void World::run() {
    std::uniform_int_distribution<int> dist(0, 1);
    bool shouldMoveToLeft = dist(m_rng);

    for (int y = m_height - 1; y >= 0; y--) {
        for (int x = 0; x < m_width; x++) {
            CellType type = m_grid[getIndexAt(x, y)];

            switch (type) {
            case CellType::Sand:
                if (handleGravity(x, y)) break;
                handleParticule(x, y, shouldMoveToLeft);
                break;

            case CellType::Stone:
                handleGravity(x, y);
                break;

            case CellType::Water:
                if (handleGravity(x, y)) break;
                if (handleParticule(x, y, shouldMoveToLeft)) break;
                handleFluid(x, y, shouldMoveToLeft);
                break;

            case CellType::Empty:
            default:
                break;
            }
        }
        shouldMoveToLeft = !shouldMoveToLeft;
    }

    std::fill(m_handledPixels.begin(), m_handledPixels.end(), 0);
}

int World::getIndexAt(int x, int y) {
    return y * m_width + x;
}

bool World::handleGravity(int x, int y) {
    if (y + 1 >= m_height) return false;

    int belowIdx = getIndexAt(x, y + 1);
    if (m_grid[belowIdx] == CellType::Empty) {
        swapCells(x, y, x, y + 1);
        return true;
    }

    if (m_grid[belowIdx] == CellType::Water && !m_handledPixels[belowIdx]) {
        bool shouldSink = getDensityForType(m_grid[getIndexAt(x, y)]) > getDensityForType(CellType::Water);
        if (shouldSink) {
            swapCells(x, y, x, y + 1);
            m_handledPixels[getIndexAt(x, y)] = 1;
            return true;
        }
    }
    return false;
}

bool World::handleParticule(int x, int y, bool shouldMoveToLeft) {
    if (y + 1 >= m_height) return false;

    CellType self = m_grid[getIndexAt(x, y)];
    float selfDensity = getDensityForType(self);
    float waterDensity = getDensityForType(CellType::Water);

    bool canMoveToLeft = false, canMoveToRight = false;
    bool canSinkToLeft = false, canSinkToRight = false;

    if (x - 1 >= 0 && !m_handledPixels[getIndexAt(x - 1, y + 1)]) {
        CellType left = m_grid[getIndexAt(x - 1, y + 1)];
        canMoveToLeft = (left == CellType::Empty);
        canSinkToLeft = (left == CellType::Water && selfDensity > waterDensity);
    }
    if (x + 1 < m_width && !m_handledPixels[getIndexAt(x + 1, y + 1)]) {
        CellType right = m_grid[getIndexAt(x + 1, y + 1)];
        canMoveToRight = (right == CellType::Empty);
        canSinkToRight = (right == CellType::Water && selfDensity > waterDensity);
    }

    if (shouldMoveToLeft) {
        if (canMoveToLeft)  { swapCells(x, y, x - 1, y + 1); return true; }
        if (canMoveToRight) { swapCells(x, y, x + 1, y + 1); return true; }
    } else {
        if (canMoveToRight) { swapCells(x, y, x + 1, y + 1); return true; }
        if (canMoveToLeft)  { swapCells(x, y, x - 1, y + 1); return true; }
    }

    if (shouldMoveToLeft) {
        if (canSinkToLeft)  { swapCells(x, y, x - 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
        if (canSinkToRight) { swapCells(x, y, x + 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
    } else {
        if (canSinkToRight) { swapCells(x, y, x + 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
        if (canSinkToLeft)  { swapCells(x, y, x - 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
    }

    return false;
}

bool World::handleFluid(int x, int y, bool shouldMoveToLeft) {
    if (y + 1 >= m_height) return false;

    if (shouldMoveToLeft) {
        if (flussToLeft(x, y)) return true;
        if (flussToRight(x, y)) return true;
    } else {
        if (flussToRight(x, y)) return true;
        if (flussToLeft(x, y)) return true;
    }
    return false;
}

bool World::flussToLeft(int x, int y) {
    int water_chain_end = -1;

    for (int indx = x; indx - 1 >= 0; indx--) {
        if (m_grid[getIndexAt(indx, y + 1)] == CellType::Water) {
            water_chain_end = indx;
        } else {
            break;
        }
    }

    if (water_chain_end != -1 && m_grid[getIndexAt(water_chain_end - 1, y + 1)] == CellType::Empty) {
        for (int i = water_chain_end; i <= x; i++) {
            swapCells(i - 1, y + 1, i, y + 1);
        }
        swapCells(x, y, x, y + 1);
        return true;
    }
    return false;
}

bool World::flussToRight(int x, int y) {
    int water_chain_end = -1;

    for (int indx = x; indx + 1 < m_width; indx++) {
        if (m_grid[getIndexAt(indx, y + 1)] == CellType::Water) {
            water_chain_end = indx;
        } else {
            break;
        }
    }

    if (water_chain_end != -1 && m_grid[getIndexAt(water_chain_end + 1, y + 1)] == CellType::Empty) {
        for (int i = water_chain_end; i >= x; i--) {
            swapCells(i + 1, y + 1, i, y + 1);
        }
        swapCells(x, y, x, y + 1);
        return true;
    }
    return false;
}

Color World::getColorForType(CellType type) {
    switch (type) {
        case CellType::Sand:  return kSandColor;
        case CellType::Stone: return kStoneColor;
        case CellType::Water: return kWaterColor;
        case CellType::Empty:
        default:              return kEmptyColor;
    }
}

float World::getDensityForType(CellType type) {
    switch (type) {
        case CellType::Sand:  return kSandDensity;
        case CellType::Stone: return kStoneDensity;
        case CellType::Water: return kWaterDensity;
        case CellType::Empty:
        default:              return 0.0f;
    }
}