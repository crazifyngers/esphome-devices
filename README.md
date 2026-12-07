# esphome-devices

ESPHome firmware packages for home devices. Each folder is one device type; a device's own file (name, secrets, Wi-Fi, entity ids) lives in the ESPHome Builder config folder and pulls the folder's main YAML as a remote package.

| Folder | Device |
|---|---|
| [`guition-knob/`](guition-knob/) | Guition JC3636K718C rotary knob with a 1.85" round display (ESP32-S3) |

## Example device file

The ready-to-copy example is [`guition-knob/device-template.yaml`](guition-knob/device-template.yaml). Save it in the ESPHome Builder config folder as `<your-device-name>.yaml` and fill in its REQUIRED block; the setup steps are in [`guition-knob/README.md`](guition-knob/README.md#set-up-your-own-knob). All values in it are placeholders.

Its `packages:` block pulls this repository as a remote package. A private Git server also needs `username:` and `password: !secret git_token`. `refresh: 1d` makes the Builder re-fetch the repository once a day; use `refresh: 0s` to fetch on every build.

## Updating and rolling back

`ref: main` tracks the branch: there is no pinning, so every Install builds the current `main`.
To roll back a bad change, `git revert` it on `main`, push, then press Install again.

Secrets (`!secret ...`) live only in the Builder's `secrets.yaml`, never in this repo.

## Checks before every push

Run `esphome config` on a copy of the tree with stub secrets (no compile; the Builder compiles).

## Use of AI

The code, comments and documentation in this repository were written by an AI coding agent (Anthropic's Claude), working from the maintainer's instructions. The maintainer decided what to build, approved each change and tested the firmware on the real devices; the AI wrote the changes. Not every line has been reviewed by hand, so read and test the code before you rely on it.

Pictures in `docs/` folders, such as the knob navigation overview, were drawn by scripts the AI wrote. The album covers shown in them are real, Creative Commons licensed artwork (see each folder's `ARTWORK-CREDITS.md`), not AI-generated images.

Third-party code a folder is based on was written by its original authors; see that folder's README for credit.

## Licence

MIT, see `LICENSE`, except where a folder says otherwise:

- `guition-knob/` started from RealDeco/sendspin-guition (MIT, `guition-knob/LICENSE.realdeco`).
- `guition-knob/docs/navigation.png` contains CC BY-SA artwork and is shared under CC BY-SA 4.0 (`guition-knob/docs/ARTWORK-CREDITS.md`).
- Components fetched at build time (for example OHF-Voice/firmware-voice-incubator) keep their own licences.
