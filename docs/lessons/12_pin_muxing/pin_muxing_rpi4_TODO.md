# Pin Muxing — Raspberry Pi 4 (TODO: content not yet authored)

> STATUS: Placeholder. The source course's lesson (`Pin_Muxing_BBB.md`) is entirely
> AM335x register-level pinmux content with no reuse value for RPi4. Needs a ground-up
> rework. No example directory exists yet for this lesson (matches the BBB source, which
> also had no example dir for this lesson).

## Original scope (BBB version)

Register-based pin muxing on AM335x: Control Module registers, `conf_*` pad config
registers, mode field selection, pull-up/down and slew rate control bits.

## Why this differs on RPi4

- BCM2711 does not expose pin muxing the same way — configuration goes through the
  **pinctrl-bcm2835** kernel driver, driven by device tree `pinctrl` properties (function
  select, pull state) rather than direct register documentation typically taught to
  students.
- The modern userspace path for GPIO access on RPi4 is the **GPIO character device**
  model (`/dev/gpiochip0`, accessed via `libgpiod`), replacing the deprecated sysfs GPIO
  interface — this is a good practical anchor for the lesson's hands-on portion.
- No direct register-level pad configuration exercise analogous to BBB's Control Module
  is planned; if desired later, it would require BCM2711 peripheral datasheet content
  (not yet present in this repo — see `docs/raspberrypi_docs/hw-docs/`).

## Concepts to cover (topic checklist for next authoring pass)

- [ ] Why pin muxing exists (conceptual intro — likely reusable from BBB lesson's intro)
- [ ] BCM2711 pinctrl-bcm2835 model overview
- [ ] Device tree `pinctrl` properties: function select, pull-up/down
- [ ] GPIO character device model: `/dev/gpiochipN`, `libgpiod` (`gpiod_*` API or CLI tools
      `gpioget`/`gpioset`/`gpioinfo`)
- [ ] Hands-on: toggle a GPIO line via libgpiod on the 40-pin header

## Reusable from BBB version

Little to none at the technical level — needs ground-up rework. The conceptual
"why pin muxing exists" intro (if present in the BBB source) may be adaptable.

## Reference material available in this repo

- `docs/raspberrypi_docs/hw-docs/index.md` (TODO: add pinctrl-bcm2835 binding docs,
  40-pin header pinout)
