# Yocto Project — Raspberry Pi 4 (TODO: content not yet authored)

> STATUS: Placeholder. The source course's Yocto lesson targets a BeagleBone Black BSP
> layer/machine config and needs the machine/layer sections reworked for RPi4. Do not use
> for teaching until the practical build steps are updated.

## Original scope (BBB version)

Covers why Yocto/BitBake exists, layer/recipe/workflow architecture, sstate cache, and a
practical build targeting BeagleBone Black's machine configuration.

## Why this differs on RPi4

- RPi4 uses the community BSP layer **`meta-raspberrypi`** instead of BBB's TI-specific
  layer.
- `local.conf` machine selection becomes `MACHINE = "raspberrypi4-64"` (64-bit, matching
  the aarch64 target confirmed on this Pi) instead of the BBB machine name.
- Testing the built image requires flashing a real SD card and booting the physical RPi4,
  same general workflow as BBB but with different image/flashing tooling.

## Concepts to cover (topic checklist for next authoring pass)

- [ ] Add `meta-raspberrypi` layer to `bblayers.conf`
- [ ] Set `MACHINE = "raspberrypi4-64"` in `local.conf`
- [ ] RPi4-specific `local.conf` tweaks (e.g. `ENABLE_UART`, GPU firmware handling)
- [ ] Build and flash `core-image-*` to SD card, boot-test on the physical Pi at
      `192.168.1.7`

## Reusable from BBB version

The conceptual sections (why Yocto, layer/recipe/workflow architecture, sstate cache
explanation) are board-agnostic and fully reusable as-is. Only the practical
machine/layer configuration and build-test steps need to be swapped for RPi4.

## Reference material available in this repo

- `docs/yocto_docs/INDEX.md` (official Yocto Project manuals, generic — already copied
  in full)
