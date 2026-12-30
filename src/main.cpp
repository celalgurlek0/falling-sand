#include "raylib.h"
#include "Engine.hpp"
#include "World.hpp"
#include "Matter.hpp"
#include <algorithm> 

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

enum class PaintMode : uint8_t{
    Paint,
    Erase,
    Heat
};

constexpr int kMaxSimSpeed = 8; 

int main() {
    constexpr int kSimWidth = 240;
    constexpr int kSimHeight = 160;
    constexpr int kScale = 4;

    InitWindow(kSimWidth * kScale, kSimHeight * kScale, "Falling Sand - C++");
    SetTargetFPS(60);

    Image canvas = GenImageColor(kSimWidth, kSimHeight, BLANK);
    ImageFormat(&canvas, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Texture2D screenTex = LoadTextureFromImage(canvas);
    UnloadImage(canvas);
    SetTextureFilter(screenTex, TEXTURE_FILTER_POINT);
    
    World world(kSimWidth, kSimHeight);
    Engine engine(kSimWidth, kSimHeight);
    
    Matters::Type leftHand = Matters::Type::Sand;
    PaintMode paintMode = PaintMode::Paint;
    
    int brushRadius = 3;
    int simSpeed = 1;
    bool isSimActive = true;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ONE))   leftHand = Matters::Type::Wood;
        if (IsKeyPressed(KEY_TWO))   leftHand = Matters::Type::Sand;
        if (IsKeyPressed(KEY_THREE)) leftHand = Matters::Type::Water;
        if (IsKeyPressed(KEY_FOUR))  leftHand = Matters::Type::Lava;
        if (IsKeyPressed(KEY_FIVE))  leftHand = Matters::Type::Stone;

        if (IsKeyPressed(KEY_E))     paintMode = PaintMode::Heat;
        if (IsKeyPressed(KEY_Q))     paintMode = PaintMode::Paint;

        if (IsKeyPressed(KEY_W)) { if(simSpeed < kMaxSimSpeed) simSpeed++; }
        if (IsKeyPressed(KEY_S)) { if(simSpeed > 1) simSpeed--; }
        if (IsKeyPressed(KEY_SPACE)) isSimActive = !isSimActive;

        const float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            brushRadius = std::clamp(brushRadius + static_cast<int>(wheel), 0, 25);
        }

        for (int step = 1; step <= simSpeed; step++){
            if(isSimActive) engine.run(world);
        }

        const Vector2 mouse = GetMousePosition();
        const int gx = static_cast<int>(mouse.x) / kScale;
        const int gy = static_cast<int>(mouse.y) / kScale;

        if (world.isInBound(gx, gy)) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                switch (paintMode){
                case PaintMode::Paint:
                    paintCircle(world, gx, gy, brushRadius, leftHand);
                    break;
                case PaintMode::Heat:
                    heatCircle(world, gx, gy, brushRadius, engine.getFrame());
                    break;
                default:
                    break;
                }
            }
            else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                paintCircle(world, gx, gy, brushRadius, Matters::Type::Air);
            }
        }

        UpdateTexture(screenTex, world.getPixels());
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTextureEx(screenTex, { 0.0f, 0.0f }, 0.0f, static_cast<float>(kScale), WHITE);

        DrawCircleLines(
            static_cast<int>(mouse.x),
            static_cast<int>(mouse.y),
            static_cast<float>(brushRadius * kScale),
            Fade(WHITE, 0.5f)
        );

        EndDrawing();
    }

    UnloadTexture(screenTex);
    CloseWindow();
    return 0;
}
