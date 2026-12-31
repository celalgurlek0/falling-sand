#pragma once
#include "raylib.h"
#include "Matter.hpp"
#include <cstddef>

struct ToolState {
    Matters::Type leftHand = Matters::Type::Sand;
    Matters::Type rightHand = Matters::Type::Air;
    
    int brushRadius = 3;
    int simSpeed = 1;
    bool isSimActive = true;
};

class Toolbar {
public:
    Toolbar(int startX, int w, int h);

    void update(ToolState& state);
    void draw(const ToolState& state) const;

private:
    int m_startX;
    int m_width;
    int m_height;

    int m_cols = 1;
    int m_rows = 1;
    float m_gridStartX = 0.0f;
    float m_gridStartY = 0.0f;

    Rectangle m_matterPanelBg{};
    Rectangle m_leftHandedMatterLabelBg{};
    Rectangle m_rightHandedMatterLabelBg{};

    Matters::Type m_hoveredMatter = Matters::Type::Count;

    Rectangle getButtonRect(size_t index) const;

    void drawMatterSelectionPanel(const ToolState& state) const;
    void drawSelectedMatterLabel(const ToolState& state) const;
};