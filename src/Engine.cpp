#include "Engine.hpp"
#include "Cell.hpp"
#include <iostream>

void Engine::run(World& world) {
    bool shouldMoveToLeft = (m_frame % 2 == 0);
    int xStart = !shouldMoveToLeft ? world.getWorldW() - 1 : 0;
    int xDir = xStart == 0 ? 1 : -1;

    for (int y = world.getWorldH() - 1; y >= 0; y--) {
        
        for (int x = xStart; world.isInBound(x, y); x = x + xDir) {

            const Cells::Cell& cell = world.getCell(x, y);
            world.handleDeadCell(x, y);

            if (cell.frame >= m_frame) continue;
            world.reduceCellLife(x, y);
            
            switch (Matters::getProps(cell.type).phase) {
            case Matters::Phase::Powder:
                if (handleGravity(world, x, y)) break;
                handleParticle(world, x, y, shouldMoveToLeft);
                break;

            case Matters::Phase::Solid:
                handleGravity(world, x, y);
                break;

            case Matters::Phase::Liquid:
            case Matters::Phase::Gas:
                if (handleGravity(world, x, y)) break;
                if (handleParticle(world, x, y, shouldMoveToLeft)) break;
                handleFluid(world, x, y, shouldMoveToLeft);
                break;
                
            case Matters::Phase::Energy:
                handleEnergy(world, x, y);
                break;
            case Matters::Phase::Empty:
            default:
                break;
            }
        }
    }
    m_frame++;
}

bool Engine::handleGravity(World &world, int x, int y){

    const Cells::Cell& self = world.getCell(x, y);
    int yDir = (Matters::getProps(self.type).phase == Matters::Phase::Gas) ? -1 : +1;

    if (!world.isInBound(x, y + yDir)) return false;

    const Cells::Cell& belowCell = world.getCell(x, y + yDir);

    if (belowCell.type == Matters::Type::Empty) {
        world.swapCells(x, y, x, y + yDir, m_frame);
        return true;
    }   

    if(effect(world, x, y, x, y + yDir)) return true;

    if (belowCell.frame < m_frame) {
        if (canSink(self.type, belowCell.type)) {world.swapCells(x, y, x, y + yDir, m_frame); return true;}
    }

    return false;
}

bool Engine::handleParticle(World &world, int x, int y, bool shouldMoveToLeft){

    const Cells::Cell& self = world.getCell(x, y);
    int yDir = (Matters::getProps(self.type).phase == Matters::Phase::Gas) ? -1 : +1;
    if (!world.isInBound(x, y + yDir)) return false;

    bool canMoveToLeft = false, canMoveToRight = false;
    bool canSinkToLeft = false, canSinkToRight = false;

    if (x - 1 >= 0) {
        const Cells::Cell& left = world.getCell(x - 1, y + yDir);

        canMoveToLeft = (left.type == Matters::Type::Empty);
        if(left.frame < m_frame) canSinkToLeft = canSink(self.type, left.type);
    }
    if (x + 1 < world.getWorldW()) {
        const Cells::Cell& right = world.getCell(x + 1, y + yDir);

        canMoveToRight = (right.type == Matters::Type::Empty);
        if(right.frame < m_frame) canSinkToRight = canSink(self.type, right.type);
    }

    if (shouldMoveToLeft) {
        if (canMoveToLeft)  { world.swapCells(x, y, x - 1, y + yDir, m_frame); return true; }
        if (canMoveToRight) { world.swapCells(x, y, x + 1, y + yDir, m_frame); return true; }
    } else {
        if (canMoveToRight) { world.swapCells(x, y, x + 1, y + yDir, m_frame); return true; }
        if (canMoveToLeft)  { world.swapCells(x, y, x - 1, y + yDir, m_frame); return true; }
    }

    if(effect(world, x, y, x - 1, y + yDir)) return true;
    if(effect(world, x, y, x + 1, y + yDir)) return true;

    if (shouldMoveToLeft) {
        if (canSinkToLeft)  { world.swapCells(x, y, x - 1, y + yDir, m_frame); return true; }
        if (canSinkToRight) { world.swapCells(x, y, x + 1, y + yDir, m_frame); return true; }
    } else {
        if (canSinkToRight) { world.swapCells(x, y, x + 1, y + yDir, m_frame); return true; }
        if (canSinkToLeft)  { world.swapCells(x, y, x - 1, y + yDir, m_frame); return true; }
    }

    return false;
}

bool Engine::handleFluid(World &world, int x, int y, bool shouldMoveToLeft){

    int yDir = (Matters::getProps(world.getCell(x, y).type).phase == Matters::Phase::Gas) ? -1 : +1;

    if (!world.isInBound(x, y + yDir)) return false;

    if (shouldMoveToLeft) {
        if (fluss(world, x, y, -1, yDir)) return true;
        if (fluss(world, x, y,  1, yDir)) return true;
    } else {
        if (fluss(world, x, y,  1, yDir)) return true;
        if (fluss(world, x, y, -1, yDir)) return true;
    }

    if(effect(world, x, y, x - 1, y)) return true;
    if(effect(world, x, y, x + 1, y)) return true;

    return false;
}

bool Engine::fluss(World &world, int x, int y, int xDir, int yDir){
    int liquidChainEnd = -1;
    const Cells::Cell& self = world.getCell(x, y); 

    for (int indx = x; world.isInBound(indx + xDir, y + yDir); indx = indx + xDir) {
        const Cells::Cell& cell = world.getCell(indx, y + yDir);

        if (cell.type == self.type && cell.frame < m_frame) liquidChainEnd = indx; 
        else break;

    }
    if (liquidChainEnd != -1 && world.getCell(liquidChainEnd + xDir, y + yDir).type == Matters::Type::Empty) {
        for (int i = liquidChainEnd; i != x - xDir; i = i - xDir) {
            world.swapCells(i + xDir, y + yDir, i, y + yDir, m_frame);
        }
        world.swapCells(x, y, x, y + yDir, m_frame);
        return true;
    }
    
    return false;
}

bool Engine::handleEnergy(World& world, int x, int y){
    const Cells::Cell& self = world.getCell(x, y);

    switch (self.type){
    case Matters::Type::Fire:
        if(fire(world, x, y)) return true;
        break;
    
    default:
        break;
    }
    return false;
}

bool Engine::fire(World &world, int x, int y){
    for(int i = 1; i > -2; i--){
        for(int j = -1; j < 2; j++){
            if(!world.isInBound(x + j, y + i)) continue;

            bool isFlammable = Matters::getProps(world.getCell(x + j, y + i).type).isFlammable;
            if(isFlammable){
                std::uniform_real_distribution<float> dist(0.0f, std::nextafter(1.0f, 2.0f));
                bool canFlame = dist(m_rng) <= IGNITION_RATIO;
                if (canFlame) world.changeCell(x + j, y + i, Matters::Type::Fire, m_frame);  
            }
        }
    }

    return false;
}

bool Engine::effect(World &world, int x1, int y1, int x2, int y2){
    if(!world.isInBound(x1, y1)) return false;
    if(!world.isInBound(x2, y2)) return false;
    
    const Cells::Cell& self = world.getCell(x1, y1);
    const Cells::Cell& target = world.getCell(x2, y2);

    switch (self.type){
    case Matters::Type::Water:
        if(target.type == Matters::Type::Lava) {
            world.changeCell(x2, y2, Matters::Type::Obsidian, m_frame); 
            world.changeCell(x1, y1, Matters::Type::Steam, m_frame);
            return true;
        }
        break;
    case Matters::Type::Lava:
        if(target.type == Matters::Type::Water) {
            world.setCell(x2, y2, Matters::Type::Stone);
            world.setCell(x1, y1, Matters::Type::Steam);
            return true;
        }
        if(Matters::getProps(target.type).isFlammable) {
            world.changeCell(x2, y2, Matters::Type::Fire, m_frame);
            return false;
        }
        break;
    default:
        break;
    }
    return false;
}

bool Engine::canSink(Matters::Type self, Matters::Type target){
    Matters::Props targetProps = Matters::getProps(target);
    if(Matters::getProps(self).phase == Matters::Phase::Solid) return false;

    if(targetProps.phase == Matters::Phase::Liquid || targetProps.phase == Matters::Phase::Gas){
        return targetProps.density < Matters::getProps(self).density;
    }
    return false;
}
