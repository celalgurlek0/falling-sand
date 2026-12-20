#include "Engine.hpp"

namespace {
    constexpr float kSandDensity  = 1.40f;
    constexpr float kStoneDensity = 2.50f;
    constexpr float kWaterDensity = 1.00f;
}

void Engine::run(World& world) {
    std::uniform_int_distribution<int> dist(0, 1);
    bool shouldMoveToLeft = dist(m_rng);

    for (int y = world.getWorldH() - 1; y >= 0; y--) {
        for (int x = 0; x < world.getWorldW(); x++) {

            Cell cell = world.getCell(x, y);
            if (cell.frame == m_frame) continue;

            switch (cell.type) {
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

    m_frame++;
}

bool Engine::handleGravity(World &world, int x, int y){
    if (y + 1 >= world.getWorldH()) return false;

    Cell belowCell = world.getCell(x, y + 1);
    int selfIdx = world.getIndexAt(x, y);
    int belowIndx = world.getIndexAt(x, y + 1);

    if (belowCell.type == CellType::Empty) {
        world.swapCells(selfIdx, belowIndx, m_frame);
        return true;
    }

    if(belowCell.frame >= m_frame) return false;

    if (belowCell.type == CellType::Water) {
        bool shouldSink = getDensityForType(world.getCell(x, y).type) > getDensityForType(CellType::Water);
        
        if (shouldSink) {world.swapCells(selfIdx, belowIndx, m_frame); return true;}
    }
    return false;
}

bool Engine::handleParticle(World &world, int x, int y, bool shouldMoveToLeft){
    if (y + 1 >= world.getWorldH()) return false;

    CellType self = world.getCell(x, y).type;
    float selfDensity = getDensityForType(self);
    float waterDensity = getDensityForType(CellType::Water);

    bool canMoveToLeft = false, canMoveToRight = false;
    bool canSinkToLeft = false, canSinkToRight = false;

    if (x - 1 >= 0) {
        Cell left = world.getCell(x - 1, y + 1);
        canMoveToLeft = (left.type == CellType::Empty);
        bool isWaterHandled = left.frame >= m_frame;
        canSinkToLeft = !isWaterHandled && (left.type == CellType::Water && selfDensity > waterDensity) ;
    }
    if (x + 1 < world.getWorldW()) {
        Cell right = world.getCell(x + 1, y + 1);
        canMoveToRight = (right.type == CellType::Empty);
        bool isWaterHandled = right.frame >= m_frame;
        canSinkToRight = !isWaterHandled && (right.type == CellType::Water && selfDensity > waterDensity);
    }

    if (shouldMoveToLeft) {
        if (canMoveToLeft)  { world.swapCells(x, y, x - 1, y + 1, m_frame); return true; }
        if (canMoveToRight) { world.swapCells(x, y, x + 1, y + 1, m_frame); return true; }
    } else {
        if (canMoveToRight) { world.swapCells(x, y, x + 1, y + 1, m_frame); return true; }
        if (canMoveToLeft)  { world.swapCells(x, y, x - 1, y + 1, m_frame); return true; }
    }

    if (shouldMoveToLeft) {
        if (canSinkToLeft)  { world.swapCells(x, y, x - 1, y + 1, m_frame); return true; }
        if (canSinkToRight) { world.swapCells(x, y, x + 1, y + 1, m_frame); return true; }
    } else {
        if (canSinkToRight) { world.swapCells(x, y, x + 1, y + 1, m_frame); return true; }
        if (canSinkToLeft)  { world.swapCells(x, y, x - 1, y + 1, m_frame); return true; }
    }

    return false;
}

bool Engine::handleFluid(World &world, int x, int y, bool shouldMoveToLeft){
    if (y + 1 >= world.getWorldH()) return false;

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
        if (world.getCell(indx, y + 1).type == CellType::Water) {
            water_chain_end = indx;
        } else {
            break;
        }
    }

    if (water_chain_end != -1 && world.getCell(water_chain_end - 1, y + 1).type == CellType::Empty) {
        for (int i = water_chain_end; i <= x; i++) {
            world.swapCells(i - 1, y + 1, i, y + 1, m_frame);
        }
        world.swapCells(x, y, x, y + 1, m_frame);
        return true;
    }
    return false;
}

bool Engine::flussToRight(World& world, int x, int y) {
    int water_chain_end = -1;

    for (int indx = x; indx + 1 < world.getWorldW(); indx++) {
        if (world.getCell(indx, y + 1).type == CellType::Water) {
            water_chain_end = indx;
        } else {
            break;
        }
    }

    if (water_chain_end != -1 && world.getCell(water_chain_end + 1, y + 1).type == CellType::Empty) {
        for (int i = water_chain_end; i >= x; i--) {
            world.swapCells(i + 1, y + 1, i, y + 1, m_frame);
        }
        world.swapCells(x, y, x, y + 1, m_frame);
        return true;
    }
    return false;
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