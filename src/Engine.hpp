#pragma once

#include "World.hpp"
#include "Matter.hpp"

#include <cstdint>
#include <random>

class Engine{
public:
    void run(World& world);

private:
    uint32_t m_frame = 1;

    std::mt19937 m_rng{ std::random_device{}() };

    bool handleGravity(World& world, int x, int y);
    bool handleParticle(World& world, int x, int y, bool shouldMoveToLeft);

    bool handleFluid(World& world, int x, int y, bool shouldMoveToLeft);
    bool flussToLeft(World& world, int x, int y);
    bool flussToRight(World& world, int x, int y);

    float getDensity(Matters::Type type);
};

