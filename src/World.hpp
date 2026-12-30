#pragma once

#include "raylib.h"
#include "Cell.hpp"
#include "Matter.hpp"

#include <cstdint>
#include <random>
#include <vector>
#include <cassert>

class World {
public:
    World(int simW, int simH);
    
    void setCell(int x, int y, Matters::Type type);
    void changeCell(int x, int y, Matters::Type type, uint32_t frame);
    void transformCell(int x, int y, Matters::Type type, uint32_t frame);
    void swapCells(int x1, int y1, int x2, int y2, uint32_t frame);
    void swapCells(int i1, int i2, uint32_t frame);

    void addTemp(int x, int y, float deltaTemp, uint32_t frame);
    void heatCell(int x, int y, float deltaTemp, float maxTemp, uint32_t frame);

    const Cells::Cell& getCell(int x, int y);
    Color* getPixels();
    int getIndexAt(int x, int y);

    int getWorldW();
    int getWorldH();
    bool isInBound(int x, int y);

    void reduceCellLife(int x, int y);
    void consumeFuel(int x, int y, float deltaFuel, uint32_t frame);
    void handleDeadCell(int x, int y);

private:

    int m_width;
    int m_height;

    std::mt19937 m_rng{ std::random_device{}() };

    std::vector<Cells::Cell> m_grid;  
    std::vector<Color> m_pixels; 

    void setPixelColor(int x, int y);
};


inline const Cells::Cell& World::getCell(int x, int y){
    assert(isInBound(x, y) && "Coordinates out of bounds!");

    return m_grid[getIndexAt(x, y)];
}

inline Color* World::getPixels() {
    return m_pixels.data();
}

inline int World::getIndexAt(int x, int y) {
    return y * m_width + x;
}

inline int World::getWorldW(){
    return m_width;
}

inline int World::getWorldH(){
    return m_height;
}

inline bool World::isInBound(int x, int y){
    return (x >= 0 && x < m_width) && (y >= 0 && y < m_height);
}