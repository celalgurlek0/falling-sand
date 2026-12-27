#include "World.hpp"
#include "Painter.hpp"
#include <cassert>

World::World(int simW, int simH)
    : m_width(simW),
      m_height(simH),
      m_grid(simW * simH),
      m_pixels(simW * simH, Matters::getColors(Matters::Type::Empty).colors[0])
{
}

void World::setCell(int x, int y, Matters::Type type) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;

    Cells::Cell newCell = Cells::create(type, m_rng);

    m_grid[getIndexAt(x, y)] = newCell;
    m_pixels[getIndexAt(x, y)] = newCell.color;
}

void World::changeCell(int x, int y, Matters::Type type, uint32_t frame){
    assert(static_cast<size_t>(x) < m_width && "x out of bounds!");
    assert(static_cast<size_t>(y) < m_height && "y out of bounds!");

    Cells::Cell newCell = Cells::create(type, m_rng);
    uint32_t v = Matters::getProps(type).viscosity;
    
    newCell.frame = frame + v;

    m_grid[getIndexAt(x, y)] = newCell;
    setPixelColor(x, y);
}

void World::transformCell(int x, int y, Matters::Type type, uint32_t frame){

    float temp = m_grid[getIndexAt(x, y)].temp;
    Cells::Cell newCell = Cells::create(type, m_rng);
    uint32_t v = Matters::getProps(type).viscosity;
    
    newCell.frame = frame + v;
    newCell.temp = temp;

    m_grid[getIndexAt(x, y)] = newCell;
    setPixelColor(x, y);
}

void World::swapCells(int x1, int y1, int x2, int y2, uint32_t frame) {
    assert(static_cast<size_t>(x1) < m_width && "x1 out of bounds!");
    assert(static_cast<size_t>(y1) < m_height && "y1 out of bounds!");
    assert(static_cast<size_t>(x2) < m_width && "x2 out of bounds!");
    assert(static_cast<size_t>(y2) < m_height && "y2 out of bounds!");

    int i1 = getIndexAt(x1, y1);
    int i2 = getIndexAt(x2, y2);

    swapCells(i1, i2, frame);
}

void World::swapCells(int i1, int i2, uint32_t frame){

    assert(static_cast<size_t>(i1) < m_grid.size() && "i1 out of bounds!");
    assert(static_cast<size_t>(i2) < m_grid.size() && "i2 out of bounds!");

    Cells::Cell c1 = m_grid[i1];
    Cells::Cell c2 = m_grid[i2];


    uint32_t v1 = Matters::getProps(c1.type).viscosity;
    uint32_t v2 = Matters::getProps(c2.type).viscosity;

    if(c1.type != Matters::Type::Empty) c1.frame = frame + v1;
    if(c2.type != Matters::Type::Empty) c2.frame = frame + v2;
  

    m_grid[i1] = c2;
    m_pixels[i1] = c2.color;
    m_grid[i2] = c1;
    m_pixels[i2] = c1.color;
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

const Cells::Cell& World::getCell(int x, int y){
    assert(static_cast<size_t>(x) < m_width && "x out of bounds!");
    assert(static_cast<size_t>(y) < m_height && "y out of bounds!");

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

void World::reduceCellLife(int x, int y) {
    int idx = getIndexAt(x, y);
    Cells::Cell& cell = m_grid[idx];
    if (cell.life_frame <= 0) return;

    cell.life_frame--;
    const Matters::Props& props = Matters::getProps(cell.type);

    if (props.phase == Matters::Phase::Gas || props.phase == Matters::Phase::Energy) {
        if (props.lifetime < 0) return;

        float ratio = static_cast<float>(cell.life_frame) / props.lifetime;
        cell.color.a = static_cast<unsigned char>(170.f * ratio);
        m_pixels[idx] = cell.color;
    }
}

void World::handleDeadCell(int x, int y){
    const Cells::Cell& cell = m_grid[getIndexAt(x, y)];
    if(cell.life_frame != 0) return;

    if(cell.type == Matters::Type::Fire) {setCell(x, y, Matters::Type::Smoke); return;}
    setCell(x, y, Matters::Type::Empty);
}

void World::setPixelColor(int x, int y) {

    const int idx = getIndexAt(x, y);
    const Cells::Cell& cell = m_grid[idx];

    if (cell.type == Matters::Type::Empty) {
        m_pixels[idx] = cell.color;
        return;
    }

    m_pixels[idx] = Painter::applyThermalGlow(cell.color, cell.temp);
}
