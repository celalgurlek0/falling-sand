#include "Engine.hpp"
#include "Cell.hpp"

#include <cmath>
#include <algorithm>

namespace {
    constexpr float kThermalRate = 0.10f;
    constexpr float kGlobalCoolRatio = 0.02f;
    constexpr float kRoomTemp = 20.f;
    constexpr float kKelvinOffset      = 273.15f;
    constexpr float kMinKelvin         = 50.0f;

    constexpr float kSolidCohesion     = 1.0f;  // Sabit duran katılar
    constexpr float kMaxFlowFriction   = 0.5f;  // Yatay akabilen üst sürtünme sınırı
    constexpr float kGasDensityLimit   = 0.1f;  // Gaz / sıvı ayrım yoğunluğu
    constexpr float kPressureEps       = 1e-3f;
    constexpr float kDensityEps        = 1e-4f;
    constexpr float kBlockedPressure   = 1e9f;
}

Engine::Engine(int w, int h) 
    : m_deltaTemp(static_cast<size_t>(w) * h, 0.0f),
      m_pressure(static_cast<size_t>(w) * h, 0.0f)
{
}

void Engine::run(World& world) {
    bool shouldMoveToLeft = (m_frame % 2 == 0);
    int xStart = !shouldMoveToLeft ? world.getWorldW() - 1 : 0;
    int xDir = (xStart == 0) ? 1 : -1;

    updateVerticalPressure(world);
    updateHorizontalPressure(world, 1);
    updateHorizontalPressure(world, -1);

    for (int y = world.getWorldH() - 1; y >= 0; y--) {
        for (int x = xStart; world.isInBound(x, y); x = x + xDir) {

            const Cells::Cell& cell = world.getCell(x, y);
            world.handleDeadCell(x, y);

            if (cell.frame >= m_frame) continue;
            world.reduceCellLife(x, y);
            
            moveCell(world, x, y, shouldMoveToLeft);     
        }
    }

    m_deltaTemp.assign(m_deltaTemp.size(), 0.0f);
    for (int y = world.getWorldH() - 1; y >= 0; y--) {
        for (int x = xStart; world.isInBound(x, y); x = x + xDir) {
            updateDeltaTemp(world, x, y);
        }
    }
    applyDeltaTemp(world);
    m_frame++;
}

void Engine::moveCell(World &world, int x, int y, bool shouldMoveLeft)
{
    const auto& self = world.getCell(x, y);
    const auto& selfMech = Matters::getMechanical(self.type);

    if(selfMech.cohesion >= 1.0f) return;

    // 1. Aşağı yönlü hareket
    if(canMoveInto(world, x, y, x, y + 1)) { world.swapCells(x, y, x, y + 1, m_frame); return; }
    // 2. Çapraz aşağı yönlü hareket
    if (shouldMoveLeft) {
        bool canMoveLeft = canMoveInto(world, x, y, x - 1, y + 1);
        if (canMoveLeft)  { world.swapCells(x, y, x - 1, y + 1, m_frame); return; }

        bool canMoveRight = canMoveInto(world, x, y, x + 1, y + 1);
        if (canMoveRight) { world.swapCells(x, y, x + 1, y + 1, m_frame); return; }
    } else {
        bool canMoveRight = canMoveInto(world, x, y, x + 1, y + 1);
        if (canMoveRight) { world.swapCells(x, y, x + 1, y + 1, m_frame); return; }

        bool canMoveLeft = canMoveInto(world, x, y, x - 1, y + 1);
        if (canMoveLeft)  { world.swapCells(x, y, x - 1, y + 1, m_frame); return; }
    }
    // 3. Yatay yönlü hareket
    if(selfMech.friction >= 0.5f) return;
    
    int firstDir = shouldMoveLeft ? -1 : 1;
    float leftPress = kBlockedPressure, rightPress = kBlockedPressure; 
    if(world.isInBound(x - 1, y)) leftPress = m_pressure[world.getIndexAt(x - 1, y)];
    if(world.isInBound(x + 1, y)) rightPress = m_pressure[world.getIndexAt(x + 1, y)];

    if(leftPress < rightPress - kPressureEps) firstDir = -1;
    else if(leftPress > rightPress + kPressureEps) firstDir = +1;

    if (fluss(world, x, y, firstDir)) return;
    if (fluss(world, x, y, -firstDir)) return;
}

bool Engine::canMoveInto(World& world, int sx, int sy, int tx, int ty){
    if(!world.isInBound(tx, ty)) return false;

    const Cells::Cell& target = world.getCell(tx, ty);
    const Matters::MechanicalProps& pTarget = Matters::getMechanical(target.type);
    if(pTarget.cohesion >= 1.0f) return false;

    float sDens = getDensity(world, sx, sy);
    float tDens = getDensity(world, tx, ty);
    if(sDens <= tDens + 1e-4f) return false;

    bool lift = (target.frame < m_frame) || 
                (sDens > 0.1f && target.type == Matters::Type::Air);

    return lift;
}

bool Engine::fluss(World &world, int x, int y, int xDir){

    if(!canMoveInto(world, x, y, x + xDir, y)) return false;
    const Cells::Cell& self = world.getCell(x, y);
    const Matters::MechanicalProps& pSelf = Matters::getMechanical(self.type);
 
    float sPress = m_pressure[world.getIndexAt(x, y)];
    float tPress = m_pressure[world.getIndexAt(x + xDir, y)];
    if(sPress < tPress - 1e-3f) return false;

    float deltaP = std::max(0.0f, sPress - tPress);
    float speed = (1.0f + std::sqrt(deltaP)) * (1.0f - pSelf.friction);
    int maxStep = std::clamp(static_cast<int>(speed), 1, 12);
    int bestDist = 0;

    for(int step = 1; step <= maxStep; step++){
        int tx = x + (step * xDir);
        if(!world.isInBound(tx, y)) break;
        if(!canMoveInto(world, x, y, tx, y)) break;
        bestDist = step;
        if(world.getCell(tx, y).type != Matters::Type::Air) break;
    }

    if(bestDist != 0){
        int sx = world.getIndexAt(x, y);
        int tx = world.getIndexAt(x + bestDist * xDir, y);
        world.swapCells(tx, sx, m_frame);
        std::swap(m_pressure[sx], m_pressure[tx]);
        return true;
    }
    return false;
}

void Engine::updateDeltaTemp(World &world, int x, int y){
    const Cells::Cell& self = world.getCell(x, y);
    const Matters::ThermalProps& pSelf = Matters::getThermal(self.type);

    auto exchangeWith = [&](int nx, int ny) {
        if (!world.isInBound(nx, ny)) return;

        const Cells::Cell& cell = world.getCell(nx, ny);
        const Matters::ThermalProps& pTarget = Matters::getThermal(cell.type);

        float k = std::min(pSelf.conductivity, pTarget.conductivity);
        float Q = k * (cell.temp - self.temp) * kThermalRate;

        m_deltaTemp[world.getIndexAt(nx, ny)] -= Q / pTarget.specificHeat;
        m_deltaTemp[world.getIndexAt(x, y)] +=  Q / pSelf.specificHeat;
    };
    
    exchangeWith(x + 1, y);
    exchangeWith(x, y + 1);
}

void Engine::applyDeltaTemp(World &world){
    for (int y = world.getWorldH() - 1; y >= 0; y--) {
        for (int x = 0; x < world.getWorldW(); x++) {
            int i = world.getIndexAt(x, y);

            float deltaTemp = m_deltaTemp[i];

            if(world.getCell(x, y).type == Matters::Type::Air){
                deltaTemp += (kRoomTemp - world.getCell(x, y).temp) * kGlobalCoolRatio;
            }

            world.addTemp(x, y, deltaTemp, m_frame);
        }
    }
}

void Engine::updateVerticalPressure(World &world){
    for (int y = 0; y < world.getWorldH(); y++) {
        for (int x = 0; x < world.getWorldW(); x++) {
            const Cells::Cell& cell = world.getCell(x, y);
            const Matters::MechanicalProps& p = Matters::getMechanical(cell.type);
            
            int i = world.getIndexAt(x, y);
            if(p.cohesion >= 1.0f) { m_pressure[i] = 0.0f; continue;}

            float pressTop = 0.0f;
            if(world.isInBound(x, y - 1)) pressTop = m_pressure[world.getIndexAt(x, y - 1)];

            m_pressure[i] =  pressTop + getDensity(world, x, y);    
        }
    }
}
void Engine::updateHorizontalPressure(World &world, int xDir){
    int xStart = xDir == -1 ? world.getWorldW() - 2 : 1;

    for (int y = 0; y < world.getWorldH(); y++) {
        for (int x = xStart; world.isInBound(x, y); x += xDir) {
            if(!world.isInBound(x - xDir, y)) continue;

            const Cells::Cell& self = world.getCell(x, y);
            const Matters::MechanicalProps& pSelf = Matters::getMechanical(self.type);
            const Cells::Cell& neigh = world.getCell(x - xDir, y);
            const Matters::MechanicalProps& pNeigh = Matters::getMechanical(neigh.type);
            
            if(pSelf.cohesion >= 1.0f || pNeigh.cohesion >= 1.0f) continue;
            if(pSelf.friction >= 0.5f || pNeigh.friction >= 0.5f) continue;
            if((getDensity(world, x, y) >= 0.1f) != (getDensity(world, x - xDir, y) >= 0.1f)) continue;

            float loss = 0.0f;
            if(getDensity(world, x, y) >= 0.1f) loss = 0.02f + (0.30f * pSelf.friction);
            
            float pressNeigh = m_pressure[world.getIndexAt(x - xDir, y)];
            int i = world.getIndexAt(x, y);
            m_pressure[i] = std::max(m_pressure[i], pressNeigh - loss);
        }
    }
}

float Engine::getDensity(World& world, int x, int y){
    const Cells::Cell& cell = world.getCell(x, y);
    const Matters::MechanicalProps& p = Matters::getMechanical(cell.type);
    
    if(p.thermalExpansion == 0) return p.baseDensity;

    float r = (kRoomTemp + 273.15f) / std::max(cell.temp + 273.15f, 50.0f);
    return p.baseDensity * (1 + (p.thermalExpansion * (r - 1)));
}
