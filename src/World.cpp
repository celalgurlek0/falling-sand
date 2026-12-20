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
      m_grid(simW * simH),
      m_pixels(simW * simH, kEmptyColor)
{
}

void World::setCell(int x, int y, CellType type) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;

    Color newColor = getColorForType(type);
    Cell newCell = {type, newColor};

    m_grid[getIndexAt(x, y)] = newCell;
    m_pixels[getIndexAt(x, y)] = newColor;
}

void World::swapCells(int x1, int y1, int x2, int y2, uint32_t frame) {
    int i1 = getIndexAt(x1, y1);
    int i2 = getIndexAt(x2, y2);

    swapCells(i1, i2, frame);
}

void World::swapCells(int i1, int i2, uint32_t frame){

    Cell c1 = m_grid[i1];
    Cell c2 = m_grid[i2];

    if(c1.type != CellType::Empty) c1.frame = frame;
    if(c2.type != CellType::Empty) c2.frame = frame;

    m_grid[i1] = c2;
    m_pixels[i1] = c2.color;
    m_grid[i2] = c1;
    m_pixels[i2] = c1.color;
}

Cell& World::getCell(int x, int y){
    return m_grid[getIndexAt(x, y)];
}

Color* World::getPixels() {
    return m_pixels.data();
}

int World::getIndexAt(int x, int y) {
    return y * m_width + x;
}

int World::getWorldW()
{
    return m_width;
}

int World::getWorldH()
{
    return m_height;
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