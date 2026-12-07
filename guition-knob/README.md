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

## Set up your own knob

1. Copy [`device-template.yaml`](device-template.yaml) into your ESPHome Builder config folder as `<your-device-name>.yaml`.
2. Fill in the `REQUIRED` block (name, your Music Assistant player and speaker, the two Home Assistant sensors, your Home Assistant address, satellite name). Set the `RECOMMENDED` lights, scenes, weather entity and timer area. The `OPTIONAL` settings are commented out with their defaults.
3. Add the secrets the template names to the Builder's `secrets.yaml`: `knob_api_key` (`openssl rand -base64 32`), `wifi_ssid`, `wifi_password`. OTA updates reuse `knob_api_key`.
4. In Home Assistant, create what the firmware calls: the two template sensors (`room_track_entity`, `group_options_entity`) and the scripts `knob_group_join`, `knob_group_leave`, `knob_group_volume`, `voice_timers_in_area` and `voice_timer_cancel_soonest`, plus the Voice Incubator app for voice. The comment block at the end of the template says what each must do.
5. Press Install.

The template is the source of truth for every substitution and its default. Playlist slots show the URIs set in the device's "Playlist N URI" entities in Home Assistant.

## Navigation

[![Guition knob navigation: the main screens and gestures](docs/navigation.png)](docs/navigation.png)

The main screens and gestures. For every screen, tap and automatic change, see the [detailed overview](docs/navigation-detailed.png). Artwork credits and licences: [docs/ARTWORK-CREDITS.md](docs/ARTWORK-CREDITS.md) (the picture contains CC BY-SA artwork and is shared under CC BY-SA 4.0).

Started from [RealDeco/sendspin-guition](https://github.com/RealDeco/sendspin-guition) (MIT, see `LICENSE.realdeco` and `base/README.md`); it is now its own firmware and does not follow upstream.

## Layout

| Path | What |
|---|---|
| `guition-knob.yaml` | The whole firmware as one package (base + overlays + diagnostics). Pull this file. |
| `base/` | The firmware base (imported from RealDeco @9549f9b, now maintained here) |
| `guition-incubator/` | Voice Incubator voice, plain voice screen (with its quiet boot), GROUP button, timers |
| `ui/` | C++ helpers included by the firmware (theme colours, album-art fit, scrolling text, Now Playing) |

All includes and file paths are relative to the YAML file that uses them, so the package works when downloaded as a remote package.

## Attribution

Based on [RealDeco/sendspin-guition](https://github.com/RealDeco/sendspin-guition), MIT licence (`LICENSE.realdeco`).
