#include "raylib.h"
#include "Engine.hpp"
#include "World.hpp"
#include "Matter.hpp"
#include <algorithm> 

// Dairesel fırça çizim yardımcısı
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
    int brushRadius = 3;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ONE))   leftHand = Matters::Type::Wood;
        if (IsKeyPressed(KEY_TWO))   leftHand = Matters::Type::Lava;
        if (IsKeyPressed(KEY_THREE)) leftHand = Matters::Type::Fire;
        if (IsKeyPressed(KEY_FOUR))  leftHand = Matters::Type::Sand;
        if (IsKeyPressed(KEY_FIVE))  leftHand = Matters::Type::Water;
        if (IsKeyPressed(KEY_SIX))   leftHand = Matters::Type::Stone;
        const float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            brushRadius = std::clamp(brushRadius + static_cast<int>(wheel), 0, 25);
        }

        engine.run(world);

        const Vector2 mouse = GetMousePosition();
        const int gx = static_cast<int>(mouse.x) / kScale;
        const int gy = static_cast<int>(mouse.y) / kScale;

        if (world.isInBound(gx, gy)) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                paintCircle(world, gx, gy, brushRadius, leftHand);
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
