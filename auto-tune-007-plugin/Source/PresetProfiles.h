#pragma once

#include <array>

namespace mixAuraPresets
{
struct Preset
{
    const char* name;
    float speedMs;
    float transitionMs;
    float toleranceCents;
    float toleranceMs;
    float correctionEnabled;
    float vibratoEnabled;
    float vibratoDepth;
    float humanize;
    float flexTune;
};

inline constexpr std::array<Preset, 10> profiles {{
    { u8"01 - AUTO-TUNE MATUÊ",       12.0f,  32.0f,  0.0f,  0.0f, 1.0f, 1.0f, 0.85f, 0.18f, 0.15f },
    { u8"02 - AUTO-TUNE TETO",          7.0f,  24.0f,  0.0f,  0.0f, 1.0f, 1.0f, 0.95f, 0.12f, 0.10f },
    { u8"03 - AUTO-TUNE WILL (REF. PENDENTE)", 38.0f, 85.0f, 5.0f, 20.0f, 1.0f, 1.0f, 1.00f, 0.35f, 0.30f },
    { u8"04 - AUTO-TUNE MC KEVIN",     16.0f,  45.0f,  0.0f,  0.0f, 1.0f, 1.0f, 0.80f, 0.22f, 0.20f },
    { u8"05 - AUTO-TUNE WIU",          18.0f,  55.0f,  0.0f,  0.0f, 1.0f, 1.0f, 1.05f, 0.24f, 0.22f },
    { u8"06 - AUTO-TUNE TRAVIS SCOTT",  1.0f,   1.0f,  0.0f,  0.0f, 1.0f, 1.0f, 0.15f, 0.00f, 0.00f },
    { u8"07 - AUTO-TUNE VEIGH",        25.0f,  70.0f,  3.0f, 20.0f, 1.0f, 1.0f, 1.00f, 0.30f, 0.28f },
    { u8"08 - AUTO-TUNE FUNK BR",       8.0f,  18.0f,  0.0f,  0.0f, 1.0f, 1.0f, 0.70f, 0.08f, 0.08f },
    { u8"09 - AUTO-TUNE TRAP ROBOTIC",  0.1f,   0.1f,  0.0f,  0.0f, 1.0f, 0.0f, 0.00f, 0.00f, 0.00f },
    { u8"10 - AUTO-TUNE NATURAL ARTIST",55.0f, 140.0f, 8.0f, 35.0f, 1.0f, 1.0f, 1.15f, 0.62f, 0.65f }
}};
} // namespace mixAuraPresets
