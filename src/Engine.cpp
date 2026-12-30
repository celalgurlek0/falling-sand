#include "Engine.hpp"
#include "Cell.hpp"

#include <cmath>
#include <algorithm>
#include <utility>

namespace {
    constexpr float kThermalRate = 0.25f;
    constexpr float kGlobalCoolRatio = 0.015f;
    constexpr float kRoomTemp = 20.f;
    constexpr float kKelvinOffset      = 273.15f;
    constexpr float kMinKelvin         = 50.0f;

    constexpr float kSolidCohesion     = 1.0f;  // Sabit duran katılar
    constexpr float kMaxFlowFriction   = 0.5f;  // Yatay akabilen üst sürtünme sınırı
    constexpr float kGasDensityLimit   = 0.1f;  // Gaz / sıvı ayrım yoğunluğu

    constexpr float kBasePressureLoss     = 0.001f; // sıvılar için temel basınç kaybı
    constexpr float kFrictionPressureLoss = 0.30f; // sürtünme basınç kaybı çarpanı

    constexpr float kPressureEps       = 1e-5f;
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
    updateCombustion(world);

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

    if(selfMech.cohesion >= kSolidCohesion) return;

    // 1. Aşağı yönlü hareket
    if(canMoveInto(world, x, y, x, y + 1)) { world.swapCells(x, y, x, y + 1, m_frame); return; }

    // 2. Çapraz aşağı yönlü hareket
    int firstDir = shouldMoveLeft ? -1 : 1;
    bool canMove = canMoveInto(world, x, y, x + firstDir, y + 1);
    if (canMove) { world.swapCells(x, y, x + firstDir, y + 1, m_frame); return; }
    canMove = canMoveInto(world, x, y, x - firstDir, y + 1);
    if (canMove) { world.swapCells(x, y, x - firstDir, y + 1, m_frame); return; }

    // 3. Yatay yönlü hareket
    if(selfMech.friction >= kMaxFlowFriction) return;
    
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

    const auto& target = world.getCell(tx, ty);
    const auto& targetMech = Matters::getMechanical(target.type);

    if(targetMech.cohesion >= kSolidCohesion) return false;

    float selfDens = getDensity(world, sx, sy);
    float targetDens = getDensity(world, tx, ty);
    if(selfDens <= targetDens + kDensityEps) return false;

    bool canDisplace =  (target.frame < m_frame) || 
                        ((selfDens > kGasDensityLimit) && target.type == Matters::Type::Air);
    return canDisplace;
}

bool Engine::fluss(World &world, int x, int y, int xDir){
    if(!canMoveInto(world, x, y, x + xDir, y)) return false;

    float selfDens = getDensity(world, x, y);
    float selfPress = m_pressure[world.getIndexAt(x, y)];
    float targetPress = m_pressure[world.getIndexAt(x + xDir, y)];

    // akışkanımız sıvı ise
    if (selfDens >= kGasDensityLimit) {
        // yüksek basınca doğru akışı reddediyoruz
        if (selfPress <= targetPress + kPressureEps) return false;

        // sıvıyı hareket ettirebilecek bir basınç var mı ?
        float airDens = Matters::getMechanical(Matters::Type::Air).baseDensity;
        float ownWeight = std::max(0.0f, selfDens - airDens);
        float baselinePress = (world.getCell(x + xDir, y).type == Matters::Type::Air) ? 0.0f : targetPress;

        if ((selfPress - ownWeight) - baselinePress <= 0.05f) return false;
    } else {
        if (selfPress < targetPress - kPressureEps) return false;

        // Hedef gazın üstünde daha yoğun hava varsa önce dikey yükselmesine izin veriyoruz
        if (world.isInBound(x + xDir, y - 1) &&
            canMoveInto(world, x + xDir, y - 1, x + xDir, y)) {
            return false;
        }
    }
    world.swapCells(x, y, x + xDir, y, m_frame);
    return true;
}

void Engine::updateDeltaTemp(World &world, int x, int y){
    const auto& self = world.getCell(x, y);
    const auto& selfThermal = Matters::getThermal(self.type);
    int selfIndx = world.getIndexAt(x, y);

    auto exchangeWith = [&](int nx, int ny) {
        if (!world.isInBound(nx, ny)) return;

        const auto& target = world.getCell(nx, ny);
        const auto& targetThermal = Matters::getThermal(target.type);

        float k = std::min(selfThermal.conductivity, targetThermal.conductivity);
        float Q = k * (target.temp - self.temp) * kThermalRate;

        m_deltaTemp[world.getIndexAt(nx, ny)] -= Q / targetThermal.specificHeat;
        m_deltaTemp[selfIndx] +=  Q / selfThermal.specificHeat;
    };
    
    exchangeWith(x + 1, y);
    exchangeWith(x, y + 1);
}

void Engine::applyDeltaTemp(World &world){
    for (int y = world.getWorldH() - 1; y >= 0; y--) {
        for (int x = 0; x < world.getWorldW(); x++) {
            int indx = world.getIndexAt(x, y);

            float deltaTemp = m_deltaTemp[indx];

            if(world.getCell(x, y).type == Matters::Type::Air){
                deltaTemp += (kRoomTemp - world.getCell(x, y).temp) * kGlobalCoolRatio;
            }

            world.addTemp(x, y, deltaTemp, m_frame);
        }
    }
}

void Engine::updateVerticalPressure(World &world){
    float airDens = Matters::getMechanical(Matters::Type::Air).baseDensity;

    for (int y = 0; y < world.getWorldH(); y++) {
        for (int x = 0; x < world.getWorldW(); x++) {
            const auto& cell = world.getCell(x, y);
            const auto& mech = Matters::getMechanical(cell.type);
            
            int indx = world.getIndexAt(x, y);
            if(mech.cohesion >= kSolidCohesion) { m_pressure[indx] = 0.0f; continue;}

            float topPress = 0.0f;
            if(world.isInBound(x, y - 1)) topPress = m_pressure[world.getIndexAt(x, y - 1)];

            float gaugeWeight = std::max(0.0f, getDensity(world, x, y) - airDens);
            m_pressure[indx] = topPress + gaugeWeight;     
        }
    }
}
void Engine::updateHorizontalPressure(World &world, int xDir){
    int xStart = xDir == -1 ? world.getWorldW() - 2 : 1;

    for (int y = 0; y < world.getWorldH(); y++) {
        for (int x = xStart; world.isInBound(x, y); x += xDir) {
            if(!world.isInBound(x - xDir, y)) continue;

            const auto& self = world.getCell(x, y);
            const auto& selfMech = Matters::getMechanical(self.type);
            const auto& neighbor = world.getCell(x - xDir, y);
            const auto& neighborMech = Matters::getMechanical(neighbor.type);
            
            if(selfMech.cohesion >= kSolidCohesion || neighborMech.cohesion >= kSolidCohesion) continue;
            if(selfMech.friction >= kMaxFlowFriction || neighborMech.friction >= kMaxFlowFriction) continue;

            float selfDens = getDensity(world, x, y);
            if((selfDens >= kGasDensityLimit) != (getDensity(world, x - xDir, y) >= kGasDensityLimit)) continue;

            float loss = 0.0f;
            if(selfDens >= kGasDensityLimit) 
                loss = kBasePressureLoss + (kFrictionPressureLoss * selfMech.friction);
            
            float neighborPress = m_pressure[world.getIndexAt(x - xDir, y)];
            int indx = world.getIndexAt(x, y);
            m_pressure[indx] = std::max(m_pressure[indx], neighborPress - loss);
        }
    }
}

void Engine::updateCombustion(World &world){
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);

    for (int y = 0; y < world.getWorldH(); y++) {
        for (int x = 0; x < world.getWorldW(); x++) {
            const auto& cell = world.getCell(x, y);
            const auto& chem = Matters::getChemical(cell.type);

            if(cell.fuel <= 0.0f || cell.temp < chem.ignitionTemp) continue;
            int oxidizerX = -1, oxidizerY = -1;

            auto isOxidizer = [&](int nx, int ny) -> bool{
                if(!world.isInBound(nx, ny)) return false;
                const auto& isOxidizer = 
                    Matters::getChemical(world.getCell(nx, ny).type).isOxidizer;
                if(isOxidizer) {oxidizerX = nx; oxidizerY = ny; return true;}
                return false;
            };

            if(isOxidizer(x, y - 1));
            else if(isOxidizer(x - 1, y));
            else if(isOxidizer(x + 1, y));
            else if(isOxidizer(x, y + 1));
            else continue;

            world.heatCell(x, y, chem.heatOutput, chem.flameTemp, m_frame);

            if (chem.byproduct != Matters::Type::Count && dist(m_rng) < 0.12f) {
                world.changeCell(oxidizerX, oxidizerY, chem.byproduct, m_frame);
                world.heatCell(
                    oxidizerX, oxidizerY, chem.flameTemp, chem.flameTemp, m_frame
                );
            } else {
                world.heatCell(
                    oxidizerX, oxidizerY, chem.heatOutput, chem.flameTemp, m_frame
                );
            }
            world.consumeFuel(x, y, chem.burnRate, m_frame);
        }
    }
}

float Engine::getDensity(World& world, int x, int y){
    const auto& cell = world.getCell(x, y);
    const auto& mech = Matters::getMechanical(cell.type);
    
    if(mech.thermalExpansion == 0.0f) return mech.baseDensity;

    float r = (kRoomTemp + kKelvinOffset) / std::max(cell.temp + kKelvinOffset, kMinKelvin);
    return mech.baseDensity * (1.0f + (mech.thermalExpansion * (r - 1.0f)));
}
