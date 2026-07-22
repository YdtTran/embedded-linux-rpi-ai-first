# Device Tree — Raspberry Pi 4 (TODO: content not yet authored)

> STATUS: Placeholder. The source course's device tree lesson is heavily AM335x/BBB DT
> structure specific and needs a full rework for BCM2711/RPi4. Do not use for teaching
> until authored.

## Original scope (BBB version)

Covers DTS syntax, node/property basics, the AM335x DT include hierarchy
(`am33xx.dtsi` → `am335x-bone-common.dtsi` → `am335x-boneblack-common.dtsi` →
`am335x-boneblack.dts`), compiling `.dts`/`.dtsi`, and binding a platform driver
(`hello_dt.c`) to a custom DT node.

## Why this differs on RPi4

- RPi4 firmware loads a single `.dtb` from `/boot/` at boot, generated from
  `bcm2711-rpi-4-b.dts` (upstream in `raspberrypi/linux`), rather than the layered
  `.dtsi` include chain used by BBB.
- RPi4's primary customization mechanism is **device tree overlays**: `.dtbo` files in
  `/boot/overlays/`, enabled via `dtoverlay=<name>` lines in `/boot/config.txt` (or
  `/boot/firmware/config.txt` on newer Raspberry Pi OS layouts) — no direct `.dts` edit
  + rebuild + reflash cycle is normally needed for simple pin/peripheral changes.
- `dtoverlay` command on-target can query/list active overlays at runtime.

## Concepts to cover (topic checklist for next authoring pass)

- [ ] RPi4 boot-time DT loading flow (firmware → `.dtb` → kernel)
- [ ] Overlay model: `.dts` overlay syntax (`/dts-v1/; /plugin/;` fragments), compiling
      with `dtc -@ -I dts -O dtb`, installing to `/boot/overlays/`
- [ ] Enabling an overlay via `config.txt` and verifying with `dtoverlay -l` /
      `vcgencmd get_config str`
- [ ] Re-validate `hello_dt.c` (already copied verbatim, generic platform driver code)
      against a matching RPi4 overlay that creates a compatible DT node

## Reusable from BBB version

DTS syntax/node/property fundamentals and general interrupt-binding concepts are
board-agnostic and reusable. `examples/lessons/10_device_tree/hello_dt/hello_dt.c` is
generic (`of_property_read_*`, platform driver `probe`) and already copied as-is; only
the accompanying DT overlay to exercise it needs to be authored for RPi4.

## Reference material available in this repo

- `docs/raspberrypi_docs/hw-docs/index.md` (TODO: BCM2711 hw docs to be added)
- `docs/linux_device_drivers_3rd_book/chapters/INDEX.md`
