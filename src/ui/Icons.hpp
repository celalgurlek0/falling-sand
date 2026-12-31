#pragma once
#include "raylib.h"
#include "../Matter.hpp"
#include <algorithm>
#include <cstdint>

enum class Icon : uint8_t {
    None,
    Pencil,
    Eraser,
    Lighter,
    Minus,
    Play,
    Pause,
    Plus
};

namespace Icons {

    inline void drawTri(Vector2 a, Vector2 b, Vector2 c, Color color) {
        const float cross = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
        if (cross > 0.0f) {
            std::swap(b, c);
        }
        DrawTriangle(a, b, c, color);
    }

    inline void drawPencil(float cx, float cy, float s) {
        const float shaftThick = s * 0.20f;
        const float halfPerp = shaftThick * 0.5f * 0.7071f;

        const Vector2 tip    = { cx - 0.31f * s, cy + 0.31f * s };
        const Vector2 cone   = { cx - 0.13f * s, cy + 0.13f * s };
        const Vector2 band   = { cx + 0.15f * s, cy - 0.15f * s };
        const Vector2 eraser = { cx + 0.20f * s, cy - 0.20f * s };
        const Vector2 end    = { cx + 0.27f * s, cy - 0.27f * s };

        DrawLineEx(cone, band, shaftThick, { 245, 200, 66, 255 });
        DrawLineEx(band, eraser, shaftThick, { 195, 200, 210, 255 });
        DrawLineEx(eraser, end, shaftThick, { 235, 118, 132, 255 });

        const Vector2 c1 = { cone.x - halfPerp, cone.y - halfPerp };
        const Vector2 c2 = { cone.x + halfPerp, cone.y + halfPerp };
        drawTri(tip, c1, c2, { 235, 198, 150, 255 });

        const Vector2 g1 = { tip.x + (c1.x - tip.x) * 0.42f, tip.y + (c1.y - tip.y) * 0.42f };
        const Vector2 g2 = { tip.x + (c2.x - tip.x) * 0.42f, tip.y + (c2.y - tip.y) * 0.42f };
        drawTri(tip, g1, g2, { 35, 35, 42, 255 });
    }

    inline void drawEraser(float cx, float cy, float s) {
        const float thick = s * 0.28f;

        const Vector2 a   = { cx - 0.17f * s, cy + 0.13f * s };
        const Vector2 mid = { cx - 0.02f * s, cy - 0.02f * s };
        const Vector2 b   = { cx + 0.17f * s, cy - 0.21f * s };

        DrawLineEx(a, mid, thick, { 228, 228, 236, 255 });
        DrawLineEx(mid, b, thick, { 240, 122, 145, 255 });

        DrawLineEx(
            { cx - 0.28f * s, cy + 0.29f * s },
            { cx + 0.28f * s, cy + 0.29f * s },
            std::max(1.5f, s * 0.07f),
            { 165, 165, 180, 255 }
        );
    }

    inline void drawLighter(float cx, float cy, float s) {
        const Color outer = { 255, 112, 32, 255 };
        const Color inner = { 255, 225, 85, 255 };

        DrawCircleV({ cx, cy + 0.10f * s }, 0.22f * s, outer);
        drawTri(
            { cx - 0.21f * s, cy + 0.05f * s },
            { cx + 0.21f * s, cy + 0.05f * s },
            { cx + 0.02f * s, cy - 0.34f * s },
            outer
        );

        DrawCircleV({ cx, cy + 0.15f * s }, 0.11f * s, inner);
        drawTri(
            { cx - 0.10f * s, cy + 0.13f * s },
            { cx + 0.10f * s, cy + 0.13f * s },
            { cx,             cy - 0.10f * s },
            inner
        );
    }

    inline void drawMinus(float cx, float cy, float s) {
        const float w = 0.50f * s;
        const float h = std::max(2.0f, 0.14f * s);
        DrawRectangleRounded({ cx - w * 0.5f, cy - h * 0.5f, w, h }, 0.5f, 4, { 235, 235, 242, 255 });
    }

    inline void drawPlus(float cx, float cy, float s) {
        const float len = 0.50f * s;
        const float t   = std::max(2.0f, 0.14f * s);
        const Color col = { 235, 235, 242, 255 };
        DrawRectangleRounded({ cx - len * 0.5f, cy - t * 0.5f, len, t }, 0.5f, 4, col);
        DrawRectangleRounded({ cx - t * 0.5f, cy - len * 0.5f, t, len }, 0.5f, 4, col);
    }

    inline void drawPlay(float cx, float cy, float s) {
        drawTri(
            { cx - 0.17f * s, cy - 0.25f * s },
            { cx - 0.17f * s, cy + 0.25f * s },
            { cx + 0.26f * s, cy },
            { 120, 228, 138, 255 }
        );
    }

    inline void drawPause(float cx, float cy, float s) {
        const float w   = std::max(2.5f, 0.14f * s);
        const float h   = 0.48f * s;
        const float gap = 0.12f * s;
        const Color col = { 235, 235, 242, 255 };

        DrawRectangleRounded({ cx - gap * 0.5f - w, cy - h * 0.5f, w, h }, 0.3f, 4, col);
        DrawRectangleRounded({ cx + gap * 0.5f,     cy - h * 0.5f, w, h }, 0.3f, 4, col);
    }

    inline uint32_t hashCell(uint32_t x, uint32_t y, uint32_t seed) {
        uint32_t h = x * 374761393u + y * 668265263u + seed * 1442695041u;
        h = (h ^ (h >> 13)) * 1274126177u;
        return h ^ (h >> 16);
    }

    inline void drawMatter(Matters::Type type, Rectangle rect) {
        const auto& palette = Matters::getColors(type);
        if (palette.count == 0) return;

        if (palette.count == 1) {
            DrawRectangleRec(rect, palette.colors[0]);
            return;
        }

        constexpr int kGrid = 5;
        const float cellW = rect.width / static_cast<float>(kGrid);
        const float cellH = rect.height / static_cast<float>(kGrid);
        const uint32_t seed = static_cast<uint32_t>(type) + 1u;
        const bool isGas = Matters::getMechanical(type).baseDensity < 0.05f;
        for (int gy = 0; gy < kGrid; ++gy) {
            for (int gx = 0; gx < kGrid; ++gx) {
                const uint32_t h = hashCell(static_cast<uint32_t>(gx), static_cast<uint32_t>(gy), seed);

                const Color c = palette.colors[(h >> 8) % palette.count];
                const float x0 = rect.x + static_cast<float>(gx) * cellW;
                const float y0 = rect.y + static_cast<float>(gy) * cellH;
                const float x1 = rect.x + static_cast<float>(gx + 1) * cellW;
                const float y1 = rect.y + static_cast<float>(gy + 1) * cellH;

                DrawRectangleRec({ x0, y0, x1 - x0, y1 - y0 }, c);
            }
        }
    }

    inline void draw(Icon icon, Rectangle rect) {
        const float cx = rect.x + rect.width * 0.5f;
        const float cy = rect.y + rect.height * 0.5f;
        const float s  = std::min(rect.width, rect.height);

        switch (icon) {
        case Icon::Pencil:  drawPencil(cx, cy, s);  break;
        case Icon::Eraser:  drawEraser(cx, cy, s);  break;
        case Icon::Lighter: drawLighter(cx, cy, s); break;
        case Icon::Minus:   drawMinus(cx, cy, s);   break;
        case Icon::Play:    drawPlay(cx, cy, s);    break;
        case Icon::Pause:   drawPause(cx, cy, s);   break;
        case Icon::Plus:    drawPlus(cx, cy, s);    break;
        case Icon::None:
        default:
            break;
        }
    }

}
