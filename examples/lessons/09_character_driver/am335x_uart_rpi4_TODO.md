# am335x_uart example — Raspberry Pi 4 (TODO: content not yet authored)

> STATUS: Placeholder note. The BBB source example directory `am335x_uart/`
> (register-level AM335x UART overlay + driver, with a `deploy:` Makefile target scp-ing
> to `debian@192.168.137.2`) has been excluded from this repo entirely — it has zero
> portability to RPi4.

## Original scope (BBB version)

Register-level UART driver bound to a custom device tree overlay on AM335x, deployed via
`scp` to the BBB target.

## Why this differs on RPi4

- RPi4 UART hardware differs: the primary UART is typically PL011 (`/dev/ttyAMA0` or
  `/dev/serial0`, depending on `dtoverlay` / `enable_uart=1` config in `config.txt`), with
  a secondary "mini UART" also available — neither matches AM335x's UART register layout.
- A from-scratch example would need to target one of these UARTs via its own device tree
  overlay, or the lesson's hands-on section could pivot entirely to the GPIO character
  device model (see `docs/lessons/12_pin_muxing/pin_muxing_rpi4_TODO.md`) instead of
  register-level UART access.

## Concepts to cover (topic checklist for next authoring pass)

- [ ] Decide: reimplement as RPi4 PL011/mini-UART example, or pivot to GPIO character
      device for lesson 09's hands-on portion
- [ ] If UART: identify overlay needed to expose `/dev/ttyAMA0` vs `/dev/serial0` on this
      Pi's config, write matching platform driver
- [ ] Update deploy workflow to `scp`/`rsync` to `ydt@192.168.1.7` instead of BBB's
      `debian@192.168.137.2`

## Reusable from BBB version

None — register-level AM335x UART code has zero portability. Only the general "how to
write a UART platform driver" teaching pattern (if described in the main
`character_device_driver.md`, which is generic and already copied verbatim) carries over.
