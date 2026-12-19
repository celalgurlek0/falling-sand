#pragma once

#include <vector>
#include <cstdint>
#include "raylib.h"

enum class CellType : uint8_t {
    Empty,
    Sand,
};

class World {
public:
    World(int simW, int simH);
    
    void setCell(int x, int y, CellType type);
    Color* getPixels();

    void run();
    void handleSand(int x, int y);

private:
    Color getColorForType(CellType type);
    int getIndexAt(int x, int y);

    int m_width;
    int m_height;

    std::vector<CellType> m_grid;  
    std::vector<Color> m_pixels; 
};
