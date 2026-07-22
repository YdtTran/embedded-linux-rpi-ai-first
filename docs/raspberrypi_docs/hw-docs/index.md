# hw-docs — Index (Raspberry Pi 4 / BCM2711) — PLACEHOLDER

> STATUS: This directory is a scaffold only. No BCM2711 hardware reference material has
> been added yet. Populate before teaching lesson 10 (Device Tree) and lesson 12 (Pin
> Muxing).

## TODO: material to add

1. BCM2711 peripherals datasheet (Broadcom/Raspberry Pi Foundation "BCM2711 ARM
   Peripherals" document) — split into chapters, mirroring the
   `am33xx_reference_manual/` pattern used in the BBB course.
2. RPi4 GPIO 40-pin header pinout (single header, unlike BBB's separate P8/P9 headers).
3. RPi4 device tree overlay examples — fetch via
   `ssh ydt@192.168.1.7 'ls /boot/overlays/'` and pull relevant `.dtbo`/source references,
   or decompile a `.dtbo` with `dtc -I dtb -O dts`.
4. pinctrl-bcm2835 driver binding documentation (kernel
   `Documentation/devicetree/bindings/pinctrl/brcm,bcm2835-gpio.txt` or equivalent).
5. RPi4 schematic — note: unlike BeagleBone Black, the Raspberry Pi Foundation does not
   publish a full schematic for RPi4 publicly; only a reduced schematic PDF is available.
   Adjust expectations vs. BBB's full `beagle_bone_black_schematic.json`.

## Recommended reading order once populated

`bcm2711_reference_manual/index.md` → GPIO 40-pin pinout → pinctrl bindings guide →
device tree overlay examples.

## Target board reference (already confirmed this session)

- Board: Raspberry Pi 4, SoC Broadcom BCM2711
- OS: Raspberry Pi OS / Debian GNU/Linux 13 (trixie), kernel `6.18.33+rpt-rpi-v8`, aarch64
- SSH: `ydt@192.168.1.7`
