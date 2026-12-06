# esphome-devices

ESPHome firmware packages for home devices. Each folder is one device type; a device's own file (name, secrets, Wi-Fi, entity ids) lives in the ESPHome Builder config folder and pulls the folder's main YAML as a remote package.

| Folder | Device |
|---|---|
| [`guition-knob/`](guition-knob/) | Guition JC3636K718C rotary knob with a 1.85" round display (ESP32-S3) |

## Guition knob: navigation

[![Guition knob navigation: every screen, swipe, tap, knob action and automatic change](guition-knob/docs/navigation.png)](guition-knob/docs/navigation.png)

Every screen at its real 360x360 size, drawn from the firmware code. Click for full size. Artwork credits and licences: [guition-knob/docs/ARTWORK-CREDITS.md](guition-knob/docs/ARTWORK-CREDITS.md) (the picture contains CC BY-SA artwork and is shared under CC BY-SA 4.0).

## Example device file

Saved in the ESPHome Builder config folder (e.g. `my-knob.yaml`). All values are placeholders.

```yaml
substitutions:
  name: my-knob
  friendly_name: My Knob
  music_player_entity: media_player.example
  pulldown1_entity: light.example
  ha_base_url: https://homeassistant.local:8123

esphome:
  name: ${name}
  friendly_name: ${friendly_name}
  name_add_mac_suffix: false

api:
  encryption:
    key: !secret my_knob_encryption_key

ota:
  - platform: esphome

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password

packages:
  knob:
    url: https://git.example.com/<owner>/esphome-devices
    ref: main
    username: <git user>
    password: !secret gitea_token
    files: [guition-knob/guition-knob.yaml]
    refresh: 0s
```

`refresh: 0s` makes the Builder re-fetch the repository on every build.

## Updating and rolling back

`ref: main` tracks the branch: there is no pinning, so every Install builds the current `main`.
To roll back a bad change, `git revert` it on `main`, push, then press Install again.

Secrets (`!secret ...`) live only in the Builder's `secrets.yaml`, never in this repo.

## Checks before every push

Run `esphome config` on a copy of the tree with stub secrets (no compile; the Builder compiles).
