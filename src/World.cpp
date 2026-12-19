#include "World.hpp"

namespace {
    constexpr Color kEmptyColor = BLACK;
    constexpr Color kSandColor  = { 218, 195, 145, 255 };
}

World::World(int simW, int simH)
    : m_width(simW),
      m_height(simH),
      m_grid(simW * simH, CellType::Empty),
      m_pixels(simW * simH, BLACK)
{
}

void World::setCell(int x, int y, CellType type) {
    int index = getIndexAt(x, y);

    m_grid[index] = type;
    m_pixels[index] = getColorForType(type);
}

Color* World::getPixels() {
    return m_pixels.data();
}

void World::run(){

    int index;

    for (int y = m_height - 1; y >= 0; y--){
        for(int x = 0; x < m_width; x++){

            index = getIndexAt(x, y);

            CellType type = m_grid[index];
            switch (type) {
            case CellType::Sand:
                handleSand(x, y);
                break;
            case CellType::Empty:
            default:
                break;
            }
        }
    }
}

void World::handleSand(int x, int y){

    if (y + 1 >= m_height) return;

    if(m_grid[getIndexAt(x, y+1)] == CellType::Empty){
        setCell(x, y, CellType::Empty);
        setCell(x, y+1, CellType::Sand);
        return;
    }
    
    if(x > 0 && m_grid[getIndexAt(x-1,y+1)] == CellType::Empty){
        setCell(x, y, CellType::Empty);
        setCell(x-1, y+1, CellType::Sand);
        return;
    }

    if(x < m_width - 1 && m_grid[getIndexAt(x+1,y+1)] == CellType::Empty){
        setCell(x, y, CellType::Empty);
        setCell(x+1, y+1, CellType::Sand);
    }
}

Color World::getColorForType(CellType type) {
    switch (type) {
        case CellType::Sand:  return kSandColor;
        case CellType::Empty:
        default:              return kEmptyColor;
    }
}

int World::getIndexAt(int x, int y){
    return y * m_width + x;
}
