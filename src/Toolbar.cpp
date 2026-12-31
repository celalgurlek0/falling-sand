#include "Toolbar.hpp"
#include "Matter.hpp"

namespace {
    constexpr float kMargin     = 8.0f;  
    constexpr float kPadding    = 12.0f; 
    constexpr float kRoundness  = 0.15f; 
    constexpr int   kSegments   = 8;    
    
    constexpr float kButtonW    = 25.0f;
    constexpr float kButtonH    = 25.0f;

    constexpr size_t kMatterCount = static_cast<size_t>(Matters::Type::Count);
}

Toolbar::Toolbar(int startX, int w, int h)
    : m_startX(startX), m_width(w), m_height(h)
{
    const float panelW  = static_cast<float>(m_width) - (2.0f * kMargin);
    const float usableW = panelW - (2.0f * kPadding);

    m_cols = static_cast<int>(usableW / kButtonW);
    m_rows = (static_cast<int>(kMatterCount) + m_cols - 1) / m_cols;

    const float gridW = m_cols * kButtonW;
    const float gridH = m_rows * kButtonH;

    m_matterPanelBg = {
        static_cast<float>(m_startX) + kMargin,
        kMargin,
        panelW,
        gridH + (2.0f * kPadding)
    };

    m_gridStartX = m_matterPanelBg.x + (m_matterPanelBg.width - gridW) * 0.5f;
    m_gridStartY = m_matterPanelBg.y + kPadding;

    m_matterLabelBg = {
        m_matterPanelBg.x,
        m_matterPanelBg.y + gridH + (2 * kPadding) + kMargin,
        panelW,
        20.0f
    };
}

Rectangle Toolbar::getButtonRect(size_t index) const
{
    const int col = static_cast<int>(index) % m_cols;
    const int row = static_cast<int>(index) / m_cols;

    return {
        m_gridStartX + (col * kButtonW),
        m_gridStartY + (row * kButtonH),
        kButtonW,
        kButtonH
    };
}

void Toolbar::update(ToolState& state)
{
    m_hoveredMatter = Matters::Type::Count;

    const Vector2 mouse = GetMousePosition();
    if (!CheckCollisionPointRec(mouse, m_matterPanelBg)) return;

    for (size_t i = 0; i < kMatterCount; ++i) {
        if (CheckCollisionPointRec(mouse, getButtonRect(i))) {
            m_hoveredMatter = static_cast<Matters::Type>(i);
            
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) 
                state.leftHand = m_hoveredMatter;
            else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) 
                state.rightHand = m_hoveredMatter;
        }
    }
}

void Toolbar::draw(const ToolState& state) const{
    Rectangle bg = {
        static_cast<float>(m_startX), 0.0f,
        static_cast<float>(m_width),  static_cast<float>(m_height)
    };
    DrawRectangleRec(bg, { 30, 30, 34, 255 });

    DrawRectangleRounded(m_matterPanelBg, kRoundness, kSegments, { 20, 20, 23, 255 });
    DrawRectangleRoundedLinesEx(m_matterPanelBg, kRoundness, kSegments, 1.5f, { 60, 60, 68, 255 });

    for (size_t i = 0; i < kMatterCount; ++i) {
        const auto type = static_cast<Matters::Type>(i);
        const Rectangle rect = getButtonRect(i);
        Color color = Matters::getColors(type).colors[0];
        color.a = 255; 
        
        DrawRectangleRec(rect, color);
        DrawRectangleLinesEx(rect, 1.0f, { 20, 20, 23, 255 });
    }

    if (m_hoveredMatter != Matters::Type::Count && m_hoveredMatter != state.leftHand) {
        const Rectangle hoverRect = getButtonRect(static_cast<size_t>(m_hoveredMatter));
        DrawRectangleRec(hoverRect, { 0, 0, 0, 120 });
    }

    const Rectangle selectedRect = getButtonRect(static_cast<size_t>(state.leftHand));
    DrawRectangleLinesEx(selectedRect, 2.0f, WHITE);

    const Matters::Type labelType =
        (m_hoveredMatter != Matters::Type::Count) ? m_hoveredMatter : state.leftHand;

    DrawRectangleRounded(m_matterLabelBg, kRoundness, kSegments, { 20, 20, 23, 255 });
    DrawRectangleRoundedLinesEx(m_matterLabelBg, kRoundness, kSegments, 1.5f, { 60, 60, 68, 255 });

    DrawText(
        Matters::getName(labelType),
        static_cast<int>(m_matterLabelBg.x + 5.f),
        static_cast<int>(m_matterLabelBg.y + 5.f),
        14,
        LIGHTGRAY
    );
}