#pragma once
// Knob design language. One colour per meaning, used on every screen.
// Lambdas use these names; YAML style keys use the same hex values.
#include <cstdint>

namespace theme {

// Surfaces and text
static constexpr uint32_t BG = 0x000000;
static constexpr uint32_t SURFACE = 0x151A22;   // pills, buttons, tiles
static constexpr uint32_t BORDER = 0x2A3240;    // 2 px outline
static constexpr uint32_t PRESSED = 0x2A3240;   // pressed fill
static constexpr uint32_t TEXT = 0xFFFFFF;      // primary text
static constexpr uint32_t TEXT2 = 0x9AA4B2;     // secondary text
static constexpr uint32_t TEXT3 = 0x6B7480;     // tertiary text
static constexpr uint32_t INK = 0x0B0E12;       // text on a colour fill
static constexpr uint32_t OFF = 0x5B6470;       // off / muted
static constexpr uint32_t DANGER = 0xFF5A4E;    // the one red
static constexpr uint32_t DANGER_BG = 0x4A1414; // dark red fill (cancel)

// Meanings (music uses the album colour, np_accent)
static constexpr uint32_t SPEAKER = 0x4DA3FF;
static constexpr uint32_t GROUP = 0xFF9F2E;
static constexpr uint32_t ASSIST = 0x3DD9C8;
static constexpr uint32_t LIGHTS = 0xFFC94D;
static constexpr uint32_t TIMER = 0xFF6FAE;

// Several running timers, soonest first: pink first; the others kept clear of
// Group orange, Speaker blue, Assistant teal, Lights amber and Danger red.
static constexpr int TIMER_PALETTE_N = 6;
static constexpr uint32_t TIMER_PALETTE[TIMER_PALETTE_N] = {
    TIMER,     // pink
    0xB48CFF,  // violet
    0x7CD992,  // green
    0xE6F06A,  // lemon
    0xC79A6B,  // tan
    0xF2F2F2,  // white
};

}  // namespace theme
