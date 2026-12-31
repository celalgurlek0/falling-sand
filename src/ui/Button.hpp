#pragma once
#include "raylib.h"

struct Button
{
    Color color = WHITE;
    Color selectedColor = WHITE;
    Rectangle rect{};

    bool isSelected = false;
    bool isHovered = false; 
    
    Button(Color color, const Rectangle& rect) :
        color(color), rect(rect)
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
        DrawRectangleLinesEx(rect, 1.0f, { 20, 20, 23, 255 });

        if(isHovered) DrawRectangleRec(rect, { 0, 0, 0, 120 });
        if(isSelected) DrawRectangleLinesEx(rect, 2.0f, selectedColor);
    }
};
