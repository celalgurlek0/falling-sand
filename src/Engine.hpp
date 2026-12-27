#pragma once

#include "World.hpp"
#include "Matter.hpp"

#include <cstdint>
#include <random>

class Engine{
public:
    void run(World& world);
    Engine(int w, int h);

private:
    float IGNITION_RATIO = 0.2f;
    
    uint32_t m_frame = 1;

    std::vector<float> m_deltaTemp;
    std::mt19937 m_rng{ std::random_device{}() };

    bool handleGravity(World& world, int x, int y);
    bool handleParticle(World& world, int x, int y, bool shouldMoveToLeft);

    bool handleFluid(World& world, int x, int y, bool shouldMoveToLeft);
    bool fluss(World& world, int x, int y, int xDir, int yDir);

    bool handleEnergy(World& world, int x, int y);
    bool fire(World& world, int x, int y);

    bool effect(World& world, int x1, int y1, int x2, int y2);
    bool canSink(Matters::Type self, Matters::Type target);

    void setDeltaTemp(World& world, int x, int y);
    void handleDeltaTemp(World& world);
};

