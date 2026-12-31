#pragma once
#include "raylib.h"
#include "Icons.hpp"

struct Button
{
    Color color = WHITE;
    Color selectedColor = WHITE;
    Rectangle rect{};
    Icon icon = Icon::None;
    Matters::Type matter = Matters::Type::Count;

    bool isSelected = false;
    bool isHovered = false; 
    
    Button(Color color, const Rectangle& rect, Icon icon = Icon::None) :
        color(color), rect(rect), icon(icon)
    {
    }

    Button(Matters::Type matter, const Rectangle& rect) :
        color(BLACK), rect(rect), matter(matter)
    {
    }

    bool update(Vector2 mouse) {
        isHovered = CheckCollisionPointRec(mouse, rect);
        return isHovered;
    }

    void clearSelected(){
        isSelected = false;
    }
    void setSelected(Color deltaColor){
        isSelected = true;
        selectedColor = deltaColor;
    }

    void draw() const{
        DrawRectangleRec(rect, color);
        if(matter != Matters::Type::Count) Icons::drawMatter(matter, rect);
        if(icon != Icon::None) Icons::draw(icon, rect);
        DrawRectangleLinesEx(rect, 1.0f, { 20, 20, 23, 255 });

        if(isHovered) {
            DrawRectangleRec(rect, { 255, 255, 255, 40 });
            DrawRectangleLinesEx(rect, 1.5f, { 200, 200, 215, 180 });
        }
        if(isSelected) DrawRectangleLinesEx(rect, 2.0f, selectedColor);
    }
};
