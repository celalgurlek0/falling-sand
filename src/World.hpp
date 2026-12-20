#pragma once

#include <vector>
#include <cstdint>
#include <random>
#include "raylib.h"

enum class CellType : uint8_t {
    Empty,
    Sand,
    Stone,
    Water
};

class World {
public:
    World(int simW, int simH);
    
    void setCell(int x, int y, CellType type);
    void swapCells(int x1, int y1, int x2, int y2);
    Color* getPixels();

    void run();

private:
    Color getColorForType(CellType type);
    float getDensityForType(CellType type);
    int getIndexAt(int x, int y);
    
    bool handleGravity(int x, int y);
    bool handleParticule(int x, int y, bool dir);
    bool handleFluid(int x, int y, bool dir);
    bool flussToLeft(int x, int y);
    bool flussToRight(int x, int y);

    int m_width;
    int m_height;

    std::vector<CellType> m_grid;  
    std::vector<Color> m_pixels; 
    std::vector<uint8_t > m_handledPixels;

    std::mt19937 m_rng{ std::random_device{}() };
};
