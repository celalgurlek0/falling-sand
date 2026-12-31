#pragma once
#include "raylib.h"
#include <algorithm>
#include <cmath>

struct Slider {
    Rectangle bg{};
    Rectangle track{};

    int minVal = 0;
    int maxVal = 25;

    bool isHovered = false;
    bool isDragging = false;

    Slider() = default;

    Slider(float x, float y, float w, float h, int minVal, int maxVal)
        : minVal(minVal), maxVal(maxVal)
    {
        constexpr float kPadX = 14.0f;
        constexpr float kTrackH = 6.0f;

        bg = { x, y, w, h };
        track = {
            x + kPadX,
            y + (h - kTrackH) * 0.5f,
            w - (2.0f * kPadX),
            kTrackH
        };
    }

    void update(Vector2 mouse, int& value) {
        isHovered = CheckCollisionPointRec(mouse, bg);

        if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            isDragging = true;
        }
        if (!IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            isDragging = false;
        }

        if (isDragging && track.width > 0.0f) {
            const float t = std::clamp((mouse.x - track.x) / track.width, 0.0f, 1.0f);
            const float mapped = static_cast<float>(minVal) + t * static_cast<float>(maxVal - minVal);
            value = static_cast<int>(std::lround(mapped));
        }
    }

    void draw(int value) const {
        constexpr float kBgRoundness = 0.15f;
        constexpr int   kBgSegments  = 8;

        const Color borderColor = isDragging
            ? WHITE
            : (isHovered ? Color{ 110, 110, 122, 255 } : Color{ 60, 60, 68, 255 });

        DrawRectangleRounded(bg, kBgRoundness, kBgSegments, { 20, 20, 23, 255 });
        DrawRectangleRoundedLinesEx(bg, kBgRoundness, kBgSegments, 1.5f, borderColor);

        const int clamped = std::clamp(value, minVal, maxVal);
        const float range = static_cast<float>(maxVal - minVal);
        const float t = (range > 0.0f) ? static_cast<float>(clamped - minVal) / range : 0.0f;

        const float fillW = t * track.width;
        const float knobX = track.x + fillW;
        const float centerY = track.y + track.height * 0.5f;

        DrawRectangleRounded(track, 1.0f, 6, { 48, 48, 56, 255 });

        if (fillW > 1.0f) {
            const Rectangle filled = { track.x, track.y, fillW, track.height };
            DrawRectangleRounded(filled, 1.0f, 6, LIGHTGRAY);
        }

        const float knobRadius = isDragging ? 7.5f : (isHovered ? 7.0f : 6.0f);
        DrawCircleV({ knobX, centerY }, knobRadius + 1.5f, { 20, 20, 23, 255 });
        DrawCircleV({ knobX, centerY }, knobRadius, WHITE);
    }
};
