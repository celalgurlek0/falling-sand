#include "World.hpp"
#include "Painter.hpp"

World::World(int simW, int simH)
    : m_width(simW),
      m_height(simH),
      m_grid(simW * simH),
      m_pixels(simW * simH, Matters::getColors(Matters::Type::Air).colors[0])
{
}

void World::setCell(int x, int y, Matters::Type type) {
    if (!isInBound(x, y)) return;

    Cells::Cell newCell = Cells::create(type, m_rng);

    m_grid[getIndexAt(x, y)] = newCell;
    setPixelColor(x, y);
}

void World::changeCell(int x, int y, Matters::Type type, uint32_t frame){
    assert(static_cast<size_t>(x) < m_width && "x out of bounds!");
    assert(static_cast<size_t>(y) < m_height && "y out of bounds!");

    Cells::Cell newCell = Cells::create(type, m_rng);
    uint32_t v = Matters::getMechanical(type).viscosity;
    
    newCell.frame = frame + v;

    m_grid[getIndexAt(x, y)] = newCell;
    setPixelColor(x, y);
}

void World::transformCell(int x, int y, Matters::Type type, uint32_t frame){

    float temp = m_grid[getIndexAt(x, y)].temp;
    Cells::Cell newCell = Cells::create(type, m_rng);
    uint32_t v = Matters::getMechanical(type).viscosity;
    
    newCell.frame = frame + v;
    newCell.temp = temp;

    m_grid[getIndexAt(x, y)] = newCell;
    setPixelColor(x, y);
}

void World::swapCells(int x1, int y1, int x2, int y2, uint32_t frame) {
    assert(isInBound(x1, y1) && "Coordinates out of bounds!");
    assert(isInBound(x2, y2) && "Coordinates out of bounds!");

    int i1 = getIndexAt(x1, y1);
    int i2 = getIndexAt(x2, y2);

    swapCells(i1, i2, frame);
}

void World::swapCells(int i1, int i2, uint32_t frame){

    assert(static_cast<size_t>(i1) < m_grid.size() && "i1 out of bounds!");
    assert(static_cast<size_t>(i2) < m_grid.size() && "i2 out of bounds!");

    auto& c1 = m_grid[i1];
    auto& c2 = m_grid[i2];

    c1.frame = frame + Matters::getMechanical(c1.type).viscosity;
    c2.frame = frame + Matters::getMechanical(c2.type).viscosity;

    std::swap(c1, c2);
    std::swap(m_pixels[i1], m_pixels[i2]);
}

void World::addTemp(int x, int y, float temp, uint32_t frame){
    int i = getIndexAt(x, y);
    m_grid[i].temp += temp;

    const Matters::ThermalProps& p = Matters::getThermal(m_grid[i].type);

    if(p.onCool.target != Matters::Type::Count){
        if(m_grid[i].temp < p.onCool.threshold){
            transformCell(x, y, p.onCool.target, frame);
            return;
        }
    }
    if( p.onHeat.target != Matters::Type::Count){
        if(m_grid[i].temp >= p.onHeat.threshold){
            transformCell(x, y, p.onHeat.target, frame);
            return;
        }
    }

    setPixelColor(x, y);
}

void World::reduceCellLife(int x, int y) {
    int idx = getIndexAt(x, y);
    Cells::Cell& cell = m_grid[idx];
    if (cell.life_frame <= 0) return;

    cell.life_frame--;
}

void World::handleDeadCell(int x, int y){
    const Cells::Cell& cell = m_grid[getIndexAt(x, y)];
    if(cell.life_frame != 0) return;

    if(cell.type == Matters::Type::Fire) {setCell(x, y, Matters::Type::Smoke); return;}
    setCell(x, y, Matters::Type::Air);
}

void World::setPixelColor(int x, int y) {

    const int idx = getIndexAt(x, y);
    const Cells::Cell& cell = m_grid[idx];

    if (cell.type == Matters::Type::Air) {
        m_pixels[idx] = cell.color;
        return;
    }

    m_pixels[idx] = Painter::applyThermalGlow(cell.color, cell.temp);
}
