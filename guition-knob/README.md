# guition-knob

> **Created by [RealDeco](https://github.com/RealDeco).** This configuration is RealDeco's Guition knob firmware from **[RealDeco/sendspin-guition](https://github.com/RealDeco/sendspin-guition)**, used under the MIT licence ([LICENSE.realdeco](LICENSE.realdeco)). This folder carries local changes on top of it; the original design and most of the code are his.

> **Use of AI.** RealDeco wrote the original firmware. The changes in this folder on top of his work (the voice overlay, the redesigned screens and navigation, the `ui/` headers, the comments and this documentation) were written by an AI coding agent (Anthropic's Claude) under the maintainer's direction, and tested by the maintainer on the device. See [Use of AI](../README.md#use-of-ai) in the main README.

ESPHome firmware for the Guition JC3636K718C knob (1.85" round 360x360 display, ESP32-S3, rotary encoder, LED ring).
It is a Home Assistant voice satellite and room controller:

- Clock, Now Playing, Controls and Playlists pages for a Home Assistant (Music Assistant) media player; swipe carousel Clock / Music / Lights; knob sets speaker or group volume.
- One Lights list (lights and scenes), a GROUP picker (join / leave a speaker group), timers, and an Assistant page.
- A plain voice screen (Listening / Thinking / Responding, no characters) and quiet boot.
- Diagnostic sensors (Wi-Fi signal, BSSID, uptime, loop time).
- The fallback AP and captive portal of the base are removed.

## Navigation

[![Guition knob navigation: every screen, swipe, tap, knob action and automatic change](docs/navigation.png)](docs/navigation.png)

Every screen at its real 360x360 size, drawn from the firmware code. Click for full size. Artwork credits and licences: [docs/ARTWORK-CREDITS.md](docs/ARTWORK-CREDITS.md) (the picture contains CC BY-SA artwork and is shared under CC BY-SA 4.0).

Started from [RealDeco/sendspin-guition](https://github.com/RealDeco/sendspin-guition) (MIT, see `LICENSE.realdeco` and `base/README.md`); it is now its own firmware and does not follow upstream.

## Layout

| Path | What |
|---|---|
| `guition-knob.yaml` | The whole firmware as one package (base + overlays + diagnostics). Pull this file. |
| `base/` | The firmware base (imported from RealDeco @9549f9b, now maintained here) |
| `guition-incubator/` | Voice Incubator voice, plain voice screen (with its quiet boot), GROUP button, timers |
| `ui/` | C++ helpers included by the firmware (theme colours, album-art fit, scrolling text, Now Playing) |

All includes and file paths are relative to the YAML file that uses them, so the package works when downloaded as a remote package.

## Substitutions (set in the device file)

| Substitution | Default | Example |
|---|---|---|
| `music_player_entity` | `""` (no seeking) | `media_player.example` |
| `speaker_entity` | `""` | `media_player.example_speaker` |
| `room_track_entity` | `sensor.unused` | `sensor.example_track` |
| `group_options_entity` | `sensor.unused` | `sensor.example_group_options` |
| `pulldown1_entity` ... `pulldown8_entity` | `light.unused` (slot hidden) | `light.example` |
| `scene1_entity` ... `scene4_entity` | `scene.unused` (slot hidden) | `scene.example` |
| `ha_weather_entity` | `weather.forecast_home` | `weather.example` |
| `ha_base_url` | `https://homeassistant.local:8123` | `https://homeassistant.local:8123` |
| `satellite` | `""` | `my_knob` (name used in the voice events Home Assistant reads) |
| `vi_timer_area` | `""` | a Home Assistant area id |
| `vi_model` | `guition-jc3636k718c` | model name the knob reports to the Voice Incubator app (`voice_incubator: model:`) |
| `vi_stt_gain` | `"2"` | gain on the microphone stream the app transcribes (fixed at build time) |
| `vi_wake_gain` | `"1"` | gain on the microphone stream the app's wake word hears (fixed at build time) |
| `controls_timeout_ms` | `3000` | Controls returns to Now Playing this long after the last touch while music plays |
| `name`, `friendly_name` | | set in the device file |

Playlist slots show the URIs set in the device's "Playlist N URI" entities in Home Assistant.

## Attribution

Based on [RealDeco/sendspin-guition](https://github.com/RealDeco/sendspin-guition), MIT licence (`LICENSE.realdeco`).
