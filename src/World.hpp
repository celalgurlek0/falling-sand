#pragma once

#include "raylib.h"
#include "Cell.hpp"
#include "Matter.hpp"

#include <cstdint>
#include <random>
#include <vector>

class World {
public:
    World(int simW, int simH);
    
    void setCell(int x, int y, Matters::Type type);
    void changeCell(int x, int y, Matters::Type type, uint32_t frame);
    void transformCell(int x, int y, Matters::Type type, uint32_t frame);
    void swapCells(int x1, int y1, int x2, int y2, uint32_t frame);
    void swapCells(int i1, int i2, uint32_t frame);

    void addTemp(int x, int y, float temp, uint32_t frame);

    const Cells::Cell& getCell(int x, int y);
    Color* getPixels();
    int getIndexAt(int x, int y);

    int getWorldW();
    int getWorldH();
    bool isInBound(int x, int y);

    void reduceCellLife(int x, int y);
    void handleDeadCell(int x, int y);

private:

    int m_width;
    int m_height;

    std::mt19937 m_rng{ std::random_device{}() };

    std::vector<Cells::Cell> m_grid;  
    std::vector<Color> m_pixels; 

    void setPixelColor(int x, int y);
};
