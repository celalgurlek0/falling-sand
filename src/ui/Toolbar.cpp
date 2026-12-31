#include "Toolbar.hpp"
#include "../Matter.hpp"
#include <array>

namespace {
    constexpr size_t kMatterCount = static_cast<size_t>(Matters::Type::Count);
    constexpr size_t kToolCount = static_cast<size_t>(Tool::Count);

    constexpr float kMargin     = 8.0f;  
    constexpr float kButtonW    = 25.0f;
    constexpr float kButtonH    = 25.0f;

    constexpr float kLabelH     = 30.0f;
    constexpr float kSliderH    = 30.0f;

    constexpr int kMaxSimSpeed    = 8;
    constexpr int kMinBrushRadius = 0;
    constexpr int kMaxBrushRadius = 25;

    constexpr Color kToolButtonBg = { 42, 42, 50, 255 };

    constexpr std::array<Icon, kToolCount> kToolIcons = {
        Icon::Pencil,
        Icon::Eraser,
        Icon::Lighter
    };
    constexpr std::array<Icon, 3> kRunIcons = {
        Icon::Minus,
        Icon::Pause,
        Icon::Plus
    };
}

Toolbar::Toolbar(int startX, int w, int h) :   
    m_startX(startX), 
    m_width(w), 
    m_height(h),
    matterPanel(
        static_cast<float>(startX) + kMargin,
        kMargin,
        static_cast<float>(w) - (2.0f * kMargin),
        kButtonW,
        kMatterCount
    ),
    toolPanel(
        static_cast<float>(startX) + kMargin,
        0.0f, 
        static_cast<float>(w) - (2.0f * kMargin),
        kButtonW,
        kToolCount
    ),
    runPanel(
        static_cast<float>(startX) + kMargin,
        0.0f, 
        static_cast<float>(w) - (2.0f * kMargin),
        kButtonW,
        3        
    )
{
    const float panelW = static_cast<float>(m_width) - (2.0f * kMargin);

    m_leftHandedMatterLabelBg = {
        matterPanel.x,
        matterPanel.y + matterPanel.getHight() + kMargin,
        panelW,
        kLabelH
    };
    m_rightHandedMatterLabelBg = {
        matterPanel.x,
        m_leftHandedMatterLabelBg.y + kLabelH + kMargin,
        panelW,
        kLabelH
    };

    toolPanel.updateY(m_rightHandedMatterLabelBg.y + kLabelH + (3 * kMargin));
    runPanel.updateY(toolPanel.y + toolPanel.getHight() + (3 * kMargin));

    m_speedLabel = {
        matterPanel.x,
        runPanel.y + runPanel.getHight() + kMargin,
        panelW,
        kLabelH
    };

    m_brushSlider = Slider(
        matterPanel.x,
        m_speedLabel.y + kLabelH + (3 * kMargin),
        panelW,
        kSliderH,
        kMinBrushRadius,
        kMaxBrushRadius
    );
    m_brushLabel = {
        matterPanel.x,
        m_brushSlider.bg.y + kSliderH + kMargin,
        panelW,
        kLabelH
    };

    for (size_t i = 0; i < kMatterCount; ++i) {
        const auto type = static_cast<Matters::Type>(i);
        const Rectangle rect = matterPanel.getRect(i);

        Button button(type, rect);
        matterPanel.addButton(button);
    }
    for (size_t i = 0; i < kToolCount; ++i) {
        const Rectangle rect = toolPanel.getRect(i);
        
        Button button(kToolButtonBg, rect, kToolIcons[i]);
        toolPanel.addButton(button);
    }
    for (size_t i = 0; i < 3; ++i) {
        const Rectangle rect = runPanel.getRect(i);
        
        Button button(kToolButtonBg, rect, kRunIcons[i]);
        runPanel.addButton(button);
    }
}

void Toolbar::update(ToolState& state)
{
    m_hoveredMatter = Matters::Type::Count;

    matterPanel.clearSelection();
    toolPanel.clearSelection();

    const Vector2 mouse = GetMousePosition();
    int indx = matterPanel.update(mouse);
    if(indx != -1){
        m_hoveredMatter = static_cast<Matters::Type>(indx);

        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){ 
            state.leftHand = m_hoveredMatter;
            state.tool = Tool::Pencil;
        }else if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){ 
            state.rightHand = m_hoveredMatter;
            state.tool = Tool::Pencil;
        }
    }
    indx = toolPanel.update(mouse);
    if(indx != -1){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){ 
            state.tool = static_cast<Tool>(indx);
        }
    }
    indx = runPanel.update(mouse);
    if(indx != -1){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){ 
            switch (indx){
            case 0:
                if(state.simSpeed > 1) state.simSpeed--;
                break;
            case 1:
                state.isSimActive = !state.isSimActive;
                break;
            case 2:
                if(state.simSpeed < kMaxSimSpeed) state.simSpeed++;
                break;
            default:
                break;
            }
        }
    }

    m_brushSlider.update(mouse, state.brushRadius);
    runPanel.buttons[1].icon = state.isSimActive ? Icon::Pause : Icon::Play;

    matterPanel.selectButton(static_cast<int>(state.leftHand), WHITE);
    matterPanel.selectButton(static_cast<int>(state.rightHand), GOLD);
    toolPanel.selectButton(static_cast<int>(state.tool), WHITE);
}

void Toolbar::draw(const ToolState& state) const{
    Rectangle bg = {
        static_cast<float>(m_startX), 0.0f,
        static_cast<float>(m_width),  static_cast<float>(m_height)
    };
    DrawRectangleRec(bg, { 30, 30, 34, 255 });

    matterPanel.draw();
    const Matters::Type labelType =
        (m_hoveredMatter != Matters::Type::Count) ? m_hoveredMatter : state.leftHand;
    drawLabel(m_leftHandedMatterLabelBg,  Matters::getName(labelType), WHITE);
    drawLabel(m_rightHandedMatterLabelBg, Matters::getName(state.rightHand), GOLD);

    toolPanel.draw();
    runPanel.draw();
    const char* speedLabel = state.isSimActive ? TextFormat("x%d", state.simSpeed) : "Paused";
    Color color = state.isSimActive ? WHITE : RED;
    drawLabel(m_speedLabel, speedLabel, color);

    m_brushSlider.draw(state.brushRadius);
    drawLabel(m_brushLabel, TextFormat("Brush: %d", state.brushRadius), WHITE);
}

void Toolbar::drawLabel(Rectangle rect, const char *label, Color color) const
{
    DrawRectangleRounded(rect, kRoundness, kSegments, { 20, 20, 23, 255 });
    DrawRectangleRoundedLinesEx(rect, kRoundness, kSegments, 1.5f, color);

    const int fontSize = 20;
    const int textWidth = MeasureText(label, fontSize);

    const int posX = static_cast<int>(rect.x + (rect.width - textWidth) * 0.5f);
    const int posY = static_cast<int>(rect.y + (rect.height - fontSize) * 0.5f);

    DrawText(label, posX, posY, fontSize, LIGHTGRAY);
}
