#include "World.hpp"

World::World(int simW, int simH)
    : m_width(simW),
      m_height(simH),
      m_grid(simW * simH),
      m_pixels(simW * simH, Matters::getProps(Matters::Type::Empty).palette[0])
{
}

void World::setCell(int x, int y, Matters::Type type) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;

    Cells::Cell newCell = Cells::create(type, m_rng);

    m_grid[getIndexAt(x, y)] = newCell;
    m_pixels[getIndexAt(x, y)] = newCell.color;
}

void World::swapCells(int x1, int y1, int x2, int y2, uint32_t frame) {
    int i1 = getIndexAt(x1, y1);
    int i2 = getIndexAt(x2, y2);

    swapCells(i1, i2, frame);
}

void World::swapCells(int i1, int i2, uint32_t frame){

    Cells::Cell c1 = m_grid[i1];
    Cells::Cell c2 = m_grid[i2];

    if(c1.type != Matters::Type::Empty) c1.frame = frame;
    if(c2.type != Matters::Type::Empty) c2.frame = frame;

    m_grid[i1] = c2;
    m_pixels[i1] = c2.color;
    m_grid[i2] = c1;
    m_pixels[i2] = c1.color;
}

const Cells::Cell& World::getCell(int x, int y){
    return m_grid[getIndexAt(x, y)];
}

Color* World::getPixels() {
    return m_pixels.data();
}

int World::getIndexAt(int x, int y) {
    return y * m_width + x;
}

int World::getWorldW(){
    return m_width;
}

int World::getWorldH(){
    return m_height;
}

bool World::isInBound(int x, int y){
    return (x >= 0 && x < m_width) && (y >= 0 && y < m_height);
}
