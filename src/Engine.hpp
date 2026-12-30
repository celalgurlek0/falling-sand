#pragma once

#include "World.hpp"
#include "Matter.hpp"

#include <cstdint>
#include <random>

class Engine{
public:
    void run(World& world);
    Engine(int w, int h);
    uint32_t getFrame();

private:    
    uint32_t m_frame = 1;

    std::vector<float> m_deltaTemp;
    std::vector<float> m_pressure;

    std::mt19937 m_rng{ std::random_device{}() };

    void moveCell(World& world, int x, int y, bool shouldMoveLeft);
    bool canMoveInto(World& world, int sx, int sy, int tx, int ty);

    bool fluss(World& world, int x, int y, int xDir);

    void updateDeltaTemp(World& world, int x, int y);
    void applyDeltaTemp(World& world);

    void updateVerticalPressure(World& world);
    void updateHorizontalPressure(World& world, int xDir);

    void updateCombustion(World& world);

    float getDensity(World& world, int x, int y);
};

inline uint32_t Engine::getFrame()
{
    return m_frame;
}