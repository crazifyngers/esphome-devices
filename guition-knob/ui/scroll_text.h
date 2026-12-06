// Now Playing / Controls text: slower scrolling and a comma-joined artist.
//
// LVGL 9.6 scrolls a SCROLL / SCROLL_CIRCULAR label with the style property
// anim_duration (lv_label.c). Zero means LV_LABEL_DEF_SCROLL_SPEED =
// lv_anim_speed_clamped(40, 300, 10000): 40 px/s, but the whole trip is held
// between 0.3 s and 10 s, so any text wider than 400 px (the long artist
// lines) runs faster than 40 px/s: distance / 10 s. LVGL cannot encode a longer
// limit (10 bits of 10 ms), so a constant speed needs a plain duration in ms,
// worked out from the text width every time the text changes (set()).
#pragma once
#include <lvgl.h>
#include <cstdint>
#include <string>

namespace scroll_text {

// Scroll speed in px/s (LVGL default 40; half of it).
static constexpr int32_t kSpeed = 20;
// LV_LABEL_WAIT_CHAR_COUNT in lv_label.c: the gap (in spaces) between the end
// of the text and its repeat in SCROLL_CIRCULAR.
static constexpr int32_t kGapChars = 3;

// HA joins several artists with "/": show them as "A, B, C".
static inline std::string artist(const std::string &in) {
  std::string out;
  for (char c : in) {
    if (c == '/') {
      while (!out.empty() && out.back() == ' ') out.pop_back();
      out += ", ";
    } else if (c == ' ' && !out.empty() && out.back() == ' ') {
      continue;  // collapse doubled spaces
    } else {
      out += c;
    }
  }
  return out;
}

// Width of one line of text in px, like lv_text_get_width (UTF-8, kerning).
static inline int32_t text_width_(const std::string &t, const lv_font_t *font, int32_t letter_space) {
  int32_t w = 0;
  size_t i = 0;
  auto next_cp = [&](size_t at, size_t &len) -> uint32_t {
    const unsigned char c = (unsigned char) t[at];
    len = 1;
    if (c < 0x80) return c;
    uint32_t cp;
    size_t n;
    if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; n = 2; }
    else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; n = 3; }
    else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; n = 4; }
    else return c;
    if (at + n > t.size()) return c;
    for (size_t k = 1; k < n; k++) cp = (cp << 6) | ((unsigned char) t[at + k] & 0x3F);
    len = n;
    return cp;
  };
  while (i < t.size()) {
    size_t len, len2;
    const uint32_t cp = next_cp(i, len);
    const uint32_t nx = i + len < t.size() ? next_cp(i + len, len2) : 0;
    w += lv_font_get_glyph_width(font, cp, nx) + letter_space;
    i += len;
  }
  return w;
}

// Sets the text of a SCROLL / SCROLL_CIRCULAR label so that it scrolls at
// kSpeed px/s. A null label (LVGL not built yet) is ignored.
static inline void set(lv_obj_t *label, const std::string &text) {
  if (label == nullptr) return;
  const lv_font_t *font = lv_obj_get_style_text_font(label, LV_PART_MAIN);
  const int32_t ls = lv_obj_get_style_text_letter_space(label, LV_PART_MAIN);
  const int32_t dist = text_width_(text, font, ls) + kGapChars * lv_font_get_glyph_width(font, ' ', ' ');
  uint32_t ms = (uint32_t) ((int64_t) dist * 1000 / kSpeed);
  if (ms < 300) ms = 300;
  lv_obj_set_style_anim_duration(label, ms, LV_PART_MAIN);  // before the text: the scroll starts with it
  lv_label_set_text(label, text.c_str());
}

}  // namespace scroll_text
