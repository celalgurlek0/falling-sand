#pragma once
#include "raylib.h"
#include <array>
#include <cstdint>

namespace Matters {

    enum class Phase : uint8_t { Empty, Solid, Powder, Liquid, Gas, Energy, Count };
    enum class Type : uint8_t { 
        Empty, 
        Sand, 
        Stone, 
        Water, 
        Steam, Lava, Obsidian, Smoke, Wood, Fire, 
        Count 
    };

    inline constexpr float kNoCool = -1e9f;
    inline constexpr float kNoHeat =  1e9f;

    struct PhaseChange {
        float threshold;
        Type target;
    };

    inline constexpr PhaseChange kNoCoolChange{ kNoCool, Type::Count };
    inline constexpr PhaseChange kNoHeatChange{ kNoHeat, Type::Count };

    struct Props {
        float density;
        uint32_t viscosity;
        int lifetime;

        Phase phase;
        bool isFlammable;
    };

    struct ThermalProps {
        float baseTemp;
        float specificHeat; 
        float conductivity;

        PhaseChange onCool;
        PhaseChange onHeat;
    };

    struct ColorPalette {
        std::array<Color, 4> colors;
        size_t count;
    };

    inline constexpr std::array<Props, static_cast<size_t>(Type::Count)> kTable = {{
        // dens,  visc, life, phase,         flammable
        { 0.00f,    0,   -1,  Phase::Empty,  false }, // Empty
        { 1.40f,    0,   -1,  Phase::Powder, false }, // Sand
        { 2.50f,    0,   -1,  Phase::Solid,  false }, // Stone
        { 1.00f,    0,   -1,  Phase::Liquid, false }, // Water
        { 0.05f,    0,   -1,  Phase::Gas,    false }, // Steam
        { 2.20f,    2,   -1,  Phase::Liquid, false }, // Lava
        { 2.60f,    0,   -1,  Phase::Solid,  false }, // Obsidian
        { 0.08f,    0,  180,  Phase::Gas,    false }, // Smoke
        { 0.70f,    0,   -1,  Phase::Solid,  true  }, // Wood
        { 0.02f,    1,   45,  Phase::Energy, false }  // Fire
    }};

    inline constexpr std::array<ThermalProps, static_cast<size_t>(Type::Count)> kThermalTable = {{
        // baseTemp, specHeat,  cond,       onCool,                  onHeat
        {    20.0f,    1.00f,  0.03f,  kNoCoolChange,           kNoHeatChange           }, // Empty 
        {    20.0f,    0.80f,  0.15f,  kNoCoolChange,           kNoHeatChange           }, // Sand
        {    20.0f,    0.90f,  0.25f,  kNoCoolChange,           { 1000.0f, Type::Lava } }, // Stone
        {    20.0f,    4.20f,  0.15f,  kNoCoolChange,           {  100.0f, Type::Steam} }, // Water
        {   130.0f,    2.00f,  0.08f,  {   95.0f, Type::Water}, kNoHeatChange           }, // Steam
        {  1200.0f,    1.20f,  0.30f,  {  700.0f, Type::Stone}, kNoHeatChange           }, // Lava
        {    20.0f,    1.00f,  0.35f,  kNoCoolChange,           kNoHeatChange           }, // Obsidian
        {   250.0f,    1.00f,  0.05f,  kNoCoolChange,           kNoHeatChange           }, // Smoke
        {    20.0f,    1.70f,  0.04f,  kNoCoolChange,           kNoHeatChange           }, // Wood
        {   600.0f,    1.00f,  0.20f,  kNoCoolChange,           kNoHeatChange           }  // Fire
    }};

    inline constexpr std::array<ColorPalette, static_cast<size_t>(Type::Count)> kColorTable = {{
        { {{ BLACK }}, 1 }, // Empty
        { {{ {218,195,145,255}, {210,185,134,255}, {226,204,155,255}, {202,178,128,255} }}, 4 }, // Sand
        { {{ {128,128,128,255}, {118,120,124,255}, {138,138,136,255}, {108,110,114,255} }}, 4 }, // Stone
        { {{ { 41,144,215,255}, { 36,138,210,255}, { 46,150,220,255} }}, 3 }, // Water
        { {{ {225,232,238,175}, {240,244,248,155}, {205,215,225,190}, {218,228,236,165} }}, 4 }, // Steam
        { {{ {255, 85,  0,255}, {235, 55,  0,255}, {255,135, 15,255}, {205, 35,  0,255} }}, 4 }, // Lava
        { {{ { 24, 18, 36,255}, { 34, 24, 52,255}, { 16, 12, 24,255}, { 46, 32, 68,255} }}, 4 }, // Obsidian
        { {{ { 65, 65, 68,190}, { 82, 82, 86,170}, { 50, 50, 54,205}, { 98, 98,102,155} }}, 4 }, // Smoke
        { {{ {138, 90, 43,255}, {122, 78, 36,255}, {154,102, 50,255}, {108, 68, 30,255} }}, 4 }, // Wood
        { {{ {255,215, 40,240}, {255,130, 15,235}, {255, 65,  5,225}, {225, 30,  0,210} }}, 4 }  // Fire
    }};

    inline const Props& getProps(Type type) {
        return kTable[static_cast<size_t>(type)];
    }

    inline const ThermalProps& getThermal(Type type) {
        return kThermalTable[static_cast<size_t>(type)];
    }

    inline const ColorPalette& getColors(Type type) {
        return kColorTable[static_cast<size_t>(type)];
    }

}