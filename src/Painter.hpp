#pragma once
#include "raylib.h"
#include <cstdint>

namespace Painter {

    inline constexpr float kGlowStart   = 400.0f;  
    inline constexpr float kGlowMid     = 850.0f;  
    inline constexpr float kGlowMax     = 1300.0f;
    inline constexpr float kInvGlowLow  = 1.0f / (kGlowMid - kGlowStart);
    inline constexpr float kInvGlowHigh = 1.0f / (kGlowMax - kGlowMid);

    inline constexpr Color kGlowRed     = { 255,  60,  10, 255 };
    inline constexpr Color kGlowYellow  = { 255, 240, 160, 255 };

    inline constexpr Color lerpColor(Color a, Color b, float t) {
        return {
            static_cast<uint8_t>(a.r + (b.r - a.r) * t),
            static_cast<uint8_t>(a.g + (b.g - a.g) * t),
            static_cast<uint8_t>(a.b + (b.b - a.b) * t),
            a.a
        };
    }

    inline Color applyThermalGlow(Color baseColor, float temp) {
        if (temp < kGlowStart) {
            return baseColor;
        }

        if (temp < kGlowMid) {
            float t = (temp - kGlowStart) * kInvGlowLow;
            return lerpColor(baseColor, kGlowRed, t * 0.85f);
        }

        float t = (temp - kGlowMid) * kInvGlowHigh;
        if (t > 1.0f) t = 1.0f;
        return lerpColor(kGlowRed, kGlowYellow, t);
    }

}