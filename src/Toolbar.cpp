#include "Toolbar.hpp"
#include "Matter.hpp"

namespace {
    constexpr size_t kMatterCount = static_cast<size_t>(Matters::Type::Count);

    constexpr float kMargin     = 8.0f;  
    constexpr float kPadding    = 12.0f; 
    constexpr float kRoundness  = 0.15f; 
    constexpr int   kSegments   = 8;    
    
    constexpr float kButtonW    = 25.0f;
    constexpr float kButtonH    = 25.0f;

    constexpr float kLabelH     = 25.0f;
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

    m_leftHandedMatterLabelBg = {
        m_matterPanelBg.x,
        m_matterPanelBg.y + m_matterPanelBg.height + kMargin,
        panelW,
        kLabelH
    };

    m_rightHandedMatterLabelBg = {
        m_matterPanelBg.x,
        m_leftHandedMatterLabelBg.y + kLabelH + kMargin,
        panelW,
        kLabelH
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
            return;
        }
    }
}

void Toolbar::draw(const ToolState& state) const{
    Rectangle bg = {
        static_cast<float>(m_startX), 0.0f,
        static_cast<float>(m_width),  static_cast<float>(m_height)
    };
    DrawRectangleRec(bg, { 30, 30, 34, 255 });

    drawMatterSelectionPanel(state);
    drawSelectedMatterLabel(state);
}

void Toolbar::drawMatterSelectionPanel(const ToolState &state) const
{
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

    const Rectangle leftHandSelectedRect = getButtonRect(static_cast<size_t>(state.leftHand));
    DrawRectangleLinesEx(leftHandSelectedRect, 2.0f, WHITE);
    const Rectangle rightHandSelectedRect = getButtonRect(static_cast<size_t>(state.rightHand));
    DrawRectangleLinesEx(rightHandSelectedRect, 2.0f, GOLD);
}

void Toolbar::drawSelectedMatterLabel(const ToolState &state) const
{
    const Matters::Type labelType =
        (m_hoveredMatter != Matters::Type::Count) ? m_hoveredMatter : state.leftHand;

    DrawRectangleRounded(m_leftHandedMatterLabelBg, kRoundness, kSegments, { 20, 20, 23, 255 });
    DrawRectangleRoundedLinesEx(m_leftHandedMatterLabelBg, kRoundness, kSegments, 1.5f, WHITE);

    const char* leftLabel = TextFormat("Left Hand: %s", Matters::getName(labelType));
    DrawText(
        leftLabel,
        static_cast<int>(m_leftHandedMatterLabelBg.x + 5.f),
        static_cast<int>(m_leftHandedMatterLabelBg.y + 5.f),
        14,
        LIGHTGRAY
    );

    DrawRectangleRounded(m_rightHandedMatterLabelBg, kRoundness, kSegments, { 20, 20, 23, 255 });
    DrawRectangleRoundedLinesEx(m_rightHandedMatterLabelBg, kRoundness, kSegments, 1.5f, GOLD);

    const char* rightLabel = TextFormat("Right Hand: %s", Matters::getName(state.rightHand));
    DrawText(
        rightLabel,
        static_cast<int>(m_rightHandedMatterLabelBg.x + 5.f),
        static_cast<int>(m_rightHandedMatterLabelBg.y + 5.f),
        14,
        LIGHTGRAY
    );
}