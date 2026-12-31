#pragma once
#include "raylib.h"
#include "Button.hpp"
#include <vector>

namespace {
    constexpr float kPadding    = 12.0f; 
    constexpr float kRoundness  = 0.15f; 
    constexpr int   kSegments   = 8;    
}

struct SelectionPanel {

    Rectangle bg{};

    float x = 0;
    float y = 0;
    float width = 0;
    float buttonSize = 0.0f;

    int cols = 1;
    int rows = 1;
    float gridStartX = 0;
    float gridStartY = 0;

    int buttonCount = 0;

    std::vector<Button> buttons;

    SelectionPanel(float x, float y, float w, float buttonSize, int buttonCount) 
        : x(x), y(y), width(w), buttonSize(buttonSize), buttonCount(buttonCount)
    {   
        const float usableW = width - (2.0f * kPadding);

        cols = static_cast<int>(usableW / buttonSize);
        rows = (static_cast<int>(buttonCount) + cols - 1) / cols;

        const float gridW = cols * buttonSize;
        const float gridH = rows * buttonSize;

        bg = {
            x, y,
            width, gridH + (2.0f * kPadding)
        };

        gridStartX = bg.x + (bg.width - gridW) * 0.5f;
        gridStartY = bg.y + kPadding;
    }

    void updateY(float newY){
        bg.y = newY;
        y = newY;
        gridStartY = bg.y + kPadding;
    }

    void addButton(const Button& button) {
        buttons.push_back(button);
    }

    int update(const Vector2 mouse){

        int hoveredIndx = -1;
        for (int i = 0; i < buttons.size(); i++){
            if(buttons[i].update(mouse)) hoveredIndx = i;
        }
        return hoveredIndx;
    }

    const float getHight() const {
        return bg.height;
    }

    const Rectangle getRect(size_t indx) const {
        const int col = static_cast<int>(indx) % cols;
        const int row = static_cast<int>(indx) / cols;

        return {
            gridStartX + (col * buttonSize),
            gridStartY + (row * buttonSize),
            buttonSize,
            buttonSize
        };
    }

    void draw() const {
        DrawRectangleRounded(bg, kRoundness, kSegments, { 20, 20, 23, 255 });
        DrawRectangleRoundedLinesEx(bg, kRoundness, kSegments, 1.5f, { 60, 60, 68, 255 });

        for (const Button& button : buttons){
            button.draw();
        }
    }

    void clearSelection(){
        for (int i = 0; i < buttons.size(); i++){
            buttons[i].clearSelected();
        }
    }
    void selectButton(int indx, Color color){
        buttons[indx].setSelected(color);
    }
};