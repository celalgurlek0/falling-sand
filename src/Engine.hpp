#pragma once

#include "World.hpp"
#include <vector>
#include <cstdint>
#include <random>

class Engine{
public:
    Engine(int simW, int simH);
    void run(World& world);

private:
    const int m_width;
    const int m_height;
    std::vector<uint8_t > m_handledPixels;
    std::mt19937 m_rng{ std::random_device{}() };

    bool handleGravity(World& world, int x, int y);
    bool handleParticle(World& world, int x, int y, bool shouldMoveToLeft);

    bool handleFluid(World& world, int x, int y, bool shouldMoveToLeft);
    bool flussToLeft(World& world, int x, int y);
    bool flussToRight(World& world, int x, int y);

    int getIndexAt(int x, int y);
    float getDensityForType(CellType type);
};

