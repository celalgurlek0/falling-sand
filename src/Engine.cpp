#include "Engine.hpp"
#include <algorithm>

namespace {
    constexpr float kSandDensity  = 1.40f;
    constexpr float kStoneDensity = 2.50f;
    constexpr float kWaterDensity = 1.00f;
}

Engine::Engine(int simW, int simH)
    : m_width(simW),
      m_height(simH),
      m_handledPixels(simW * simH, 0),
      m_rng(std::random_device{}())
{
}

void Engine::run(World& world) {
    std::uniform_int_distribution<int> dist(0, 1);
    bool shouldMoveToLeft = dist(m_rng);

    for (int y = m_height - 1; y >= 0; y--) {
        for (int x = 0; x < m_width; x++) {
            CellType type = world.getCell(x, y);

            switch (type) {
            case CellType::Sand:
                if (handleGravity(world, x, y)) break;
                handleParticle(world, x, y, shouldMoveToLeft);
                break;

            case CellType::Stone:
                handleGravity(world, x, y);
                break;

            case CellType::Water:
                if (handleGravity(world, x, y)) break;
                if (handleParticle(world, x, y, shouldMoveToLeft)) break;
                handleFluid(world, x, y, shouldMoveToLeft);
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

bool Engine::handleGravity(World &world, int x, int y){
    if (y + 1 >= m_height) return false;

    int belowIdx = getIndexAt(x, y + 1);
    if (world.getCell(x, y + 1) == CellType::Empty) {
        world.swapCells(x, y, x, y + 1);
        return true;
    }

    if (world.getCell(x, y + 1) == CellType::Water && !m_handledPixels[belowIdx]) {
        bool shouldSink = getDensityForType(world.getCell(x, y)) > getDensityForType(CellType::Water);
        if (shouldSink) {
            world.swapCells(x, y, x, y + 1);
            m_handledPixels[getIndexAt(x, y)] = 1;
            return true;
        }
    }
    return false;
}

bool Engine::handleParticle(World &world, int x, int y, bool shouldMoveToLeft){
    if (y + 1 >= m_height) return false;

    CellType self = world.getCell(x, y);
    float selfDensity = getDensityForType(self);
    float waterDensity = getDensityForType(CellType::Water);

    bool canMoveToLeft = false, canMoveToRight = false;
    bool canSinkToLeft = false, canSinkToRight = false;

    if (x - 1 >= 0 && !m_handledPixels[getIndexAt(x - 1, y + 1)]) {
        CellType left = world.getCell(x - 1, y + 1);
        canMoveToLeft = (left == CellType::Empty);
        canSinkToLeft = (left == CellType::Water && selfDensity > waterDensity);
    }
    if (x + 1 < m_width && !m_handledPixels[getIndexAt(x + 1, y + 1)]) {
        CellType right = world.getCell(x + 1, y + 1);
        canMoveToRight = (right == CellType::Empty);
        canSinkToRight = (right == CellType::Water && selfDensity > waterDensity);
    }

    if (shouldMoveToLeft) {
        if (canMoveToLeft)  { world.swapCells(x, y, x - 1, y + 1); return true; }
        if (canMoveToRight) { world.swapCells(x, y, x + 1, y + 1); return true; }
    } else {
        if (canMoveToRight) { world.swapCells(x, y, x + 1, y + 1); return true; }
        if (canMoveToLeft)  { world.swapCells(x, y, x - 1, y + 1); return true; }
    }

    if (shouldMoveToLeft) {
        if (canSinkToLeft)  { world.swapCells(x, y, x - 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
        if (canSinkToRight) { world.swapCells(x, y, x + 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
    } else {
        if (canSinkToRight) { world.swapCells(x, y, x + 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
        if (canSinkToLeft)  { world.swapCells(x, y, x - 1, y + 1); m_handledPixels[getIndexAt(x, y)] = 1; return true; }
    }

    return false;
}

bool Engine::handleFluid(World &world, int x, int y, bool shouldMoveToLeft){
    if (y + 1 >= m_height) return false;

    if (shouldMoveToLeft) {
        if (flussToLeft(world, x, y)) return true;
        if (flussToRight(world, x, y)) return true;
    } else {
        if (flussToRight(world, x, y)) return true;
        if (flussToLeft(world, x, y)) return true;
    }
    return false;
}

bool Engine::flussToLeft(World& world, int x, int y) {
    int water_chain_end = -1;

    for (int indx = x; indx - 1 >= 0; indx--) {
        if (world.getCell(indx, y + 1) == CellType::Water) {
            water_chain_end = indx;
        } else {
            break;
        }
    }

    if (water_chain_end != -1 && world.getCell(water_chain_end - 1, y + 1) == CellType::Empty) {
        for (int i = water_chain_end; i <= x; i++) {
            world.swapCells(i - 1, y + 1, i, y + 1);
        }
        world.swapCells(x, y, x, y + 1);
        return true;
    }
    return false;
}

bool Engine::flussToRight(World& world, int x, int y) {
    int water_chain_end = -1;

    for (int indx = x; indx + 1 < m_width; indx++) {
        if (world.getCell(indx, y + 1) == CellType::Water) {
            water_chain_end = indx;
        } else {
            break;
        }
    }

    if (water_chain_end != -1 && world.getCell(water_chain_end + 1, y + 1) == CellType::Empty) {
        for (int i = water_chain_end; i >= x; i--) {
            world.swapCells(i + 1, y + 1, i, y + 1);
        }
        world.swapCells(x, y, x, y + 1);
        return true;
    }
    return false;
}

int Engine::getIndexAt(int x, int y) {
    return y * m_width + x;
}

float Engine::getDensityForType(CellType type) {
    switch (type) {
        case CellType::Sand:  return kSandDensity;
        case CellType::Stone: return kStoneDensity;
        case CellType::Water: return kWaterDensity;
        case CellType::Empty:
        default:              return 0.0f;
    }
}