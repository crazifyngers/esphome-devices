// Now Playing from Home Assistant: small helpers for the room player's data.
//
// parse_utc_ms(): HA sends media_position_updated_at as str(datetime), e.g.
// "2026-12-02 14:02:46.058156+00:00" (a "T" in place of the space and a "Z"
// are accepted too). It returns milliseconds since 1970 in UTC, worked out
// with days_from_civil (no time zone or timegm needed, so the device's own
// time zone does not matter).
//
// art_key(): entity_picture is "/api/media_player_proxy/<entity>?token=...&cache=...".
// HA changes the token every few minutes while the picture stays the same, so
// pictures are compared without the token.
#pragma once
#include <cstdint>
#include <string>

namespace room_np {

// Days since 1970-01-01 for a date in the proleptic Gregorian calendar
// (Howard Hinnant's days_from_civil).
static inline int64_t days_from_civil(int64_t y, int m, int d) {
  y -= m <= 2;
  const int64_t era = (y >= 0 ? y : y - 399) / 400;
  const int64_t yoe = y - era * 400;
  const int64_t doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
  const int64_t doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + doe - 719468;
}

// Reads n digits at s[pos]; false if any is not a digit.
static inline bool digits_(const std::string &s, size_t pos, size_t n, int &out) {
  if (pos + n > s.size()) return false;
  int v = 0;
  for (size_t i = 0; i < n; i++) {
    const char c = s[pos + i];
    if (c < '0' || c > '9') return false;
    v = v * 10 + (c - '0');
  }
  out = v;
  return true;
}

// "YYYY-MM-DD[ T]HH:MM:SS[.fff...][Z|+HH:MM|-HH:MM|+HHMM]" -> ms since 1970 UTC.
// No offset means UTC. False if the text does not have that shape.
static inline bool parse_utc_ms(const std::string &s, int64_t &out_ms) {
  int y, mo, d, h, mi, se;
  if (!digits_(s, 0, 4, y) || s.size() < 19 || s[4] != '-' || !digits_(s, 5, 2, mo) || s[7] != '-' ||
      !digits_(s, 8, 2, d) || (s[10] != ' ' && s[10] != 'T') || !digits_(s, 11, 2, h) || s[13] != ':' ||
      !digits_(s, 14, 2, mi) || s[16] != ':' || !digits_(s, 17, 2, se))
    return false;
  if (mo < 1 || mo > 12 || d < 1 || d > 31 || h > 23 || mi > 59 || se > 60) return false;
  size_t pos = 19;
  int ms = 0;
  if (pos < s.size() && s[pos] == '.') {
    pos++;
    int k = 0;
    while (pos < s.size() && s[pos] >= '0' && s[pos] <= '9') {
      if (k < 3) ms = ms * 10 + (s[pos] - '0');
      k++;
      pos++;
    }
    if (k == 0) return false;
    for (; k < 3; k++) ms *= 10;
  }
  int offset_min = 0;
  if (pos < s.size()) {
    const char c = s[pos];
    if (c == 'Z' || c == 'z') {
      pos++;
    } else if (c == '+' || c == '-') {
      int oh, om;
      if (!digits_(s, pos + 1, 2, oh)) return false;
      size_t mpos = pos + 3;
      if (mpos < s.size() && s[mpos] == ':') mpos++;
      if (!digits_(s, mpos, 2, om)) return false;
      if (oh > 23 || om > 59) return false;
      offset_min = (c == '+' ? 1 : -1) * (oh * 60 + om);
      pos = mpos + 2;
    } else {
      return false;
    }
  }
  if (pos != s.size()) return false;
  const int64_t secs = days_from_civil(y, mo, d) * 86400 + h * 3600 + mi * 60 + se - (int64_t) offset_min * 60;
  out_ms = secs * 1000 + ms;
  return true;
}

// The URL without its "token=" query parameter.
static inline std::string art_key(const std::string &url) {
  const size_t q = url.find('?');
  if (q == std::string::npos) return url;
  size_t start = url.find("token=", q + 1);
  while (start != std::string::npos && url[start - 1] != '?' && url[start - 1] != '&')
    start = url.find("token=", start + 1);
  if (start == std::string::npos) return url;
  size_t end = url.find('&', start);
  if (end == std::string::npos) {
    // Last parameter: drop it with the '?' or '&' before it.
    return url.substr(0, start - 1);
  }
  return url.substr(0, start) + url.substr(end + 1);
}

}  // namespace room_np
