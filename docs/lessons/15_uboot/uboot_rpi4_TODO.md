# U-Boot / Boot Process — Raspberry Pi 4 (TODO: content not yet authored)

> STATUS: Placeholder. The source course's lesson is an AM335x-specific U-Boot build
> (defconfig `am335x_evm_defconfig`, custom toolchain paths). RPi4's boot process is
> fundamentally different — this lesson needs a conceptual rework, not a straight port.
> Do not use for teaching until authored.

## Original scope (BBB version)

Building U-Boot for AM335x (`MLO`/SPL + `u-boot.img`) with a dedicated toolchain,
`am335x_evm_defconfig`, and stepping through BBB's ROM → SPL → U-Boot → kernel boot chain.

## Why this differs on RPi4

- RPi4 does **not** use U-Boot by default. It boots via the Broadcom/Raspberry Pi
  firmware bootloader: `bootcode.bin` (loaded from EEPROM on RPi4, pre-boot stage) →
  `start4.elf` (GPU firmware, reads `/boot/config.txt` and `/boot/cmdline.txt`) → loads
  the kernel and `.dtb` directly. There is no SPL/U-Boot stage in the default chain.
- U-Boot on RPi4 is optional/advanced: it can be installed as a second-stage bootloader
  (in place of the kernel image `start4.elf` loads) to gain U-Boot's scripting,
  network-boot, or multi-OS-selection capabilities — this is out of scope for the initial
  toolchain setup and should be marked as an advanced/optional topic if the course wants
  to cover it at all.
- No toolchain paths analogous to `/home/phula/work/bbb/u-boot` and
  `/home/phula/work/bbb/gcc-11.3.0-nolibc/...` exist for RPi4 yet — do not invent
  fictitious paths; if U-Boot-for-RPi4 is authored later, toolchain setup should reuse
  the already-installed `aarch64-linux-gnu-gcc` (verify against U-Boot's `rpi_4_defconfig`
  requirements first).

## Concepts to cover (topic checklist for next authoring pass)

- [ ] RPi4 default boot chain: EEPROM `bootcode.bin` → `start4.elf` → `config.txt`/
      `cmdline.txt` → kernel + `.dtb`
- [ ] Where this differs conceptually from a classic ROM → SPL → bootloader → kernel
      chain (staged bootloader concept is reusable, specifics are not)
- [ ] (Optional/advanced) Installing U-Boot as a second-stage bootloader on RPi4,
      `rpi_4_defconfig`, using `aarch64-linux-gnu-` as `CROSS_COMPILE`

## Reusable from BBB version

The general concept of a staged bootloader chain (why a boot process has multiple
stages) is reusable framing. Concrete demo commands (mmc/i2c probe, memory dump from a
U-Boot prompt) don't apply directly since RPi4 doesn't drop into a U-Boot prompt by
default — would need re-validation against the RPi4 firmware's boot menu / EEPROM config
tooling (`rpi-eeprom-config`) instead.

## Reference material available in this repo

- `docs/raspberrypi_docs/hw-docs/index.md` (TODO: add boot EEPROM/firmware config
  reference)
