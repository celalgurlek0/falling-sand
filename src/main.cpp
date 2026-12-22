#include "raylib.h"
#include "Engine.hpp"
#include "World.hpp"
#include "Matter.hpp"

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
    Engine engine;
    
    Matters::Type leftHand = Matters::Type::Sand;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_ONE)) leftHand = Matters::Type::Sand;
        if (IsKeyPressed(KEY_TWO)) leftHand = Matters::Type::Water;
        if (IsKeyPressed(KEY_THREE)) leftHand = Matters::Type::Steam;
        if (IsKeyPressed(KEY_FOUR)) leftHand = Matters::Type::Stone;
        if (IsKeyPressed(KEY_FIVE)) leftHand = Matters::Type::Lava;
        if (IsKeyPressed(KEY_SPACE)){

        }

        engine.run(world);
        //const float wheel = GetMouseWheelMove();

        const Vector2 mouse = GetMousePosition();
        const int gx = static_cast<int>(mouse.x) / kScale;
        const int gy = static_cast<int>(mouse.y) / kScale;

        if (gx >= 0 && gx < kSimWidth && gy >= 0 && gy < kSimHeight) {

            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
                world.setCell(gx, gy, leftHand);
            }
            else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                world.setCell(gx, gy, Matters::Type::Empty);
            }

        }

        UpdateTexture(screenTex, world.getPixels());
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTextureEx(screenTex, { 0.0f, 0.0f }, 0.0f, static_cast<float>(kScale), WHITE);
        EndDrawing();
    }

    UnloadTexture(screenTex);
    CloseWindow();
    return 0;
}