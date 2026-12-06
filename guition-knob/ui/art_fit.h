// Album / artist art: remove the black bars the Sendspin server adds.
//
// aiosendspin letterboxes every cover into the size the knob asks for
// (server/roles/artwork/group.py _letterbox_image: resize to fit, paste centred
// on black). A cover that is not square therefore arrives as a square frame with
// black bars top/bottom (landscape) or left/right (portrait).
//
// cover() finds those bars and zooms the picture about the centre so it fills
// the whole frame again (like CSS object-fit: cover), cropping the long side.
// It works in place on the RGB565 frame buffer, before LVGL draws it:
//   dest (x, y) <- src (cx + (x - w/2) / s, cy + (y - h/2) / s), s >= 1.
// For a zoom about the centre the source row of every top-half row is at or
// below it and of every bottom-half row at or above it, so filling the top half
// top-down and the bottom half bottom-up never reads an overwritten row. Each
// source row is copied to a line buffer first, so the in-row stretch is safe too.
//
// Bars are only removed when they are near-black, at least 4 px, and the two
// sides match within 3 px (the server always centres), so a cover with its own
// dark border on one side is left alone.
#pragma once
#include <cstdint>
#include <cstring>

namespace art_fit {

static inline bool dark565_(uint16_t v) {
  // RGB565, little endian in memory. Channels scaled to 0..255.
  int r = ((v >> 11) & 0x1F) << 3, g = ((v >> 5) & 0x3F) << 2, b = (v & 0x1F) << 3;
  return r < 28 && g < 28 && b < 28;
}

static inline bool row_dark_(const uint16_t *px, int w, int y) {
  const uint16_t *row = px + y * w;
  for (int x = 0; x < w; x += 3)
    if (!dark565_(row[x])) return false;
  return true;
}

static inline bool col_dark_(const uint16_t *px, int w, int h, int x) {
  for (int y = 0; y < h; y += 3)
    if (!dark565_(px[y * w + x])) return false;
  return true;
}

// Returns true if the frame was changed.
static inline bool cover(uint8_t *data, int w, int h) {
  if (data == nullptr || w <= 0 || h <= 0 || w > 512) return false;
  uint16_t *px = reinterpret_cast<uint16_t *>(data);
  int top = 0, bottom = 0, left = 0, right = 0;
  while (top < h / 2 && row_dark_(px, w, top)) top++;
  while (bottom < h / 2 && row_dark_(px, w, h - 1 - bottom)) bottom++;
  while (left < w / 2 && col_dark_(px, w, h, left)) left++;
  while (right < w / 2 && col_dark_(px, w, h, w - 1 - right)) right++;
  bool bars_v = top >= 4 && bottom >= 4 && (top - bottom <= 3 && bottom - top <= 3);
  bool bars_h = left >= 4 && right >= 4 && (left - right <= 3 && right - left <= 3);
  if (bars_v == bars_h) return false;  // none, or an all-dark / framed cover: leave it
  int cw = bars_h ? w - left - right : w;
  int ch = bars_v ? h - top - bottom : h;
  if (cw < w / 4 || ch < h / 4) return false;
  // Zoom so the short content side fills the frame (cover).
  float s = bars_v ? (float) h / ch : (float) w / cw;
  // Zoom about the frame centre (the server centres the picture; using the
  // exact centre keeps the in-place order safe).
  float cx = w / 2.0f, cy = h / 2.0f;
  uint16_t line[512];
  auto fill_row = [&](int y) {
    int sy = (int) (cy + (y + 0.5f - h / 2.0f) / s);
    if (sy < 0) sy = 0;
    if (sy >= h) sy = h - 1;
    memcpy(line, px + sy * w, w * sizeof(uint16_t));
    uint16_t *dst = px + y * w;
    for (int x = 0; x < w; x++) {
      int sx = (int) (cx + (x + 0.5f - w / 2.0f) / s);
      if (sx < 0) sx = 0;
      if (sx >= w) sx = w - 1;
      dst[x] = line[sx];
    }
  };
  for (int y = 0; y < h / 2; y++) fill_row(y);
  for (int y = h - 1; y >= h / 2; y--) fill_row(y);
  return true;
}

}  // namespace art_fit
