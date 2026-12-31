#pragma once
#include "raylib.h"
#include "SelectionPanel.hpp"
#include "Slider.hpp"
#include "../Matter.hpp"
#include <cstddef>

enum class Tool : uint8_t{
    Pencil,
    Eraser,
    Lighter,
    Count
};

struct ToolState {
    Matters::Type leftHand = Matters::Type::Sand;
    Matters::Type rightHand = Matters::Type::Air;
    
    int brushRadius = 3;
    int simSpeed = 1;
    bool isSimActive = true;

    Tool tool = Tool::Pencil;
};

class Toolbar {
public:
    Toolbar(int startX, int w, int h);

    void update(ToolState& state);
    void draw(const ToolState& state) const;
    bool isInteracting() const { return m_brushSlider.isDragging; }

private:
    int m_startX;
    int m_width;
    int m_height;

    SelectionPanel matterPanel;
    Matters::Type m_hoveredMatter = Matters::Type::Count;

    Rectangle m_leftHandedMatterLabelBg{};
    Rectangle m_rightHandedMatterLabelBg{};

    SelectionPanel toolPanel;
    
    SelectionPanel runPanel;
    Rectangle m_speedLabel{};

    Slider m_brushSlider{};
    Rectangle m_brushLabel{};

    void drawLabel(Rectangle rect, const char* label, Color color) const;
};