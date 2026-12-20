#pragma once

#include <vector>
#include "raylib.h"
#include "Cell.hpp"

class World {
public:
    World(int simW, int simH);
    
    void setCell(int x, int y, CellType type);
    void swapCells(int x1, int y1, int x2, int y2, uint32_t frame);
     void swapCells(int i1, int i2, uint32_t frame);

    Cell& getCell(int x, int y);
    Color* getPixels();
    int getIndexAt(int x, int y);

    int getWorldW();
    int getWorldH();

private:
    Color getColorForType(CellType type);
    
    int m_width;
    int m_height;

    std::vector<Cell> m_grid;  
    std::vector<Color> m_pixels; 
};
