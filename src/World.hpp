#pragma once

#include <vector>
#include <cstdint>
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
    CellType getCell(int x, int y);
    Color* getPixels();

private:
    Color getColorForType(CellType type);
    int getIndexAt(int x, int y);
    
    int m_width;
    int m_height;

    std::vector<CellType> m_grid;  
    std::vector<Color> m_pixels; 
};
