#include "World.hpp"

namespace {
    constexpr Color kEmptyColor = BLACK;
    constexpr Color kSandColor  = { 218, 195, 145, 255 };
    constexpr Color kStoneColor = { 128, 128, 128, 255 };
    constexpr Color kWaterColor = {  41, 144, 215, 255 };
}

World::World(int simW, int simH)
    : m_width(simW),
      m_height(simH),
      m_grid(simW * simH, CellType::Empty),
      m_pixels(simW * simH, kEmptyColor)
{
}

void World::setCell(int x, int y, CellType type) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;

    int index = getIndexAt(x, y);
    m_grid[index] = type;
    m_pixels[index] = getColorForType(type);
}

void World::swapCells(int x1, int y1, int x2, int y2) {
    CellType obj1 = m_grid[getIndexAt(x1, y1)];
    setCell(x1, y1, m_grid[getIndexAt(x2, y2)]);
    setCell(x2, y2, obj1);
}

CellType World::getCell(int x, int y){
    return m_grid[getIndexAt(x, y)];
}

Color* World::getPixels() {
    return m_pixels.data();
}

int World::getIndexAt(int x, int y) {
    return y * m_width + x;
}

Color World::getColorForType(CellType type) {
    switch (type) {
        case CellType::Sand:  return kSandColor;
        case CellType::Stone: return kStoneColor;
        case CellType::Water: return kWaterColor;
        case CellType::Empty:
        default:              return kEmptyColor;
    }
}