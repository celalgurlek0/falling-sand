#include "raylib.h"
#include "Engine.hpp"
#include "World.hpp"
#include "Matter.hpp"
#include "ui/Toolbar.hpp"
#include <algorithm> 

namespace {
    constexpr int kSimWidth = 240;
    constexpr int kSimHeight = 160;
    constexpr int kScale = 4;
    constexpr int kSidebarWidth = 200;
}

void paintCircle(World& world, int cx, int cy, int radius, Matters::Type type) {
    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            // Kare yerine daire şeklinde çizmek için Pisagor kontrolü
            if (dx * dx + dy * dy <= radius * radius) {
                int nx = cx + dx;
                int ny = cy + dy;
                if (world.isInBound(nx, ny)) world.setCell(nx, ny, type);
            }
        }
    }
}
void heatCircle(World& world, int cx, int cy, int radius, uint32_t frame) {
    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            if (dx * dx + dy * dy <= radius * radius) {
                int nx = cx + dx;
                int ny = cy + dy;
                if (world.isInBound(nx, ny)) 
                    world.heatCell(nx, ny, 80.f, 1200.f, frame);
            }
        }
    }
}

int main() {

    InitWindow(
        (kSimWidth * kScale) + kSidebarWidth, 
        kSimHeight * kScale, 
        "Falling Sand - C++"
    );
    SetTargetFPS(60);

    Image canvas = GenImageColor(kSimWidth, kSimHeight, BLANK);
    ImageFormat(&canvas, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Texture2D screenTex = LoadTextureFromImage(canvas);
    UnloadImage(canvas);
    SetTextureFilter(screenTex, TEXTURE_FILTER_POINT);
    
    World world(kSimWidth, kSimHeight);
    Engine engine(kSimWidth, kSimHeight);

    Toolbar toolbar(kSimWidth * kScale, kSidebarWidth, kSimHeight * kScale);
    ToolState toolState =  ToolState();
    
    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ONE))   toolState.leftHand = Matters::Type::Wood;
        if (IsKeyPressed(KEY_TWO))   toolState.leftHand = Matters::Type::Sand;
        if (IsKeyPressed(KEY_THREE)) toolState.leftHand = Matters::Type::Water;
        if (IsKeyPressed(KEY_FOUR))  toolState.leftHand = Matters::Type::Lava;
        if (IsKeyPressed(KEY_FIVE))  toolState.leftHand = Matters::Type::Stone;

        if (IsKeyPressed(KEY_P))     toolState.tool = Tool::Pencil;
        if (IsKeyPressed(KEY_H))     toolState.tool = Tool::Lighter;

        if (IsKeyPressed(KEY_UP))   { if(toolState.simSpeed < 8) toolState.simSpeed++; }
        if (IsKeyPressed(KEY_DOWN)) { if(toolState.simSpeed > 1) toolState.simSpeed--; }
        if (IsKeyPressed(KEY_SPACE)) toolState.isSimActive = !toolState.isSimActive;

        const float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            toolState.brushRadius = std::clamp(toolState.brushRadius + static_cast<int>(wheel), 0, 25);
        }

        for (int step = 1; step <= toolState.simSpeed; step++){
            if(toolState.isSimActive) engine.run(world);
        }

        toolbar.update(toolState);

        const Vector2 mouse = GetMousePosition();
        const int gx = static_cast<int>(mouse.x) / kScale;
        const int gy = static_cast<int>(mouse.y) / kScale;

        if (world.isInBound(gx, gy) && !toolbar.isInteracting()) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                switch (toolState.tool){
                case Tool::Pencil:
                    paintCircle(world, gx, gy, toolState.brushRadius, toolState.leftHand);
                    break;
                case Tool::Eraser:
                    paintCircle(world, gx, gy, toolState.brushRadius, Matters::Type::Air);
                    break;
                case Tool::Lighter:
                    heatCircle(world, gx, gy, toolState.brushRadius, engine.getFrame());
                    break;
                default:
                    break;
                }
            }
            else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                paintCircle(world, gx, gy, toolState.brushRadius, toolState.rightHand);
            }
        }

        UpdateTexture(screenTex, world.getPixels());
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTextureEx(screenTex, { 0.0f, 0.0f }, 0.0f, static_cast<float>(kScale), WHITE);

        if(world.isInBound(gx, gy)){
            DrawCircleLines(
                static_cast<int>(mouse.x),
                static_cast<int>(mouse.y),
                static_cast<float>(toolState.brushRadius * kScale),
                Fade(WHITE, 0.5f)
            );
        }

        toolbar.draw(toolState);
        EndDrawing();
    }

    UnloadTexture(screenTex);
    CloseWindow();
    return 0;
}
