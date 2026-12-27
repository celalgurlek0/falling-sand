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
    uint32_t m_frame = 1;

    std::vector<float> m_deltaTemp;
    std::vector<float> m_pressure;

    void moveCell(World& world, int x, int y, bool shouldMoveLeft);
    bool canMoveInto(World& world, int sx, int sy, int tx, int ty);

    bool fluss(World& world, int x, int y, int xDir);

    void updateDeltaTemp(World& world, int x, int y);
    void applyDeltaTemp(World& world);
    void updateVerticalPressure(World& world);
    void updateHorizontalPressure(World& world, int xDir);

    float getDensity(World& world, int x, int y);
};

