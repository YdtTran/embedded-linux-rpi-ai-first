# Debugging Techniques on Linux — Raspberry Pi 4 (TODO: content not yet authored)

> STATUS: Placeholder. This lesson was BeagleBone Black-specific in the source course
> (target IP `192.168.137.2`) and needs a small rework for RPi4. Do not use for teaching
> until the worked example section is updated.

## Original scope (BBB version)

`debugging_on_linux.md` covers debug symbols, DWARF, GDB architecture, remote debugging
via gdbserver, AddressSanitizer, and Valgrind. Most of the content uses generic example
IPs (`192.168.1.100`) and mentions "BeagleBone, Raspberry Pi, custom board" generically.

## Why this differs on RPi4

- Target IP changes to `192.168.1.7` (SSH user `ydt`), replacing any BBB-specific
  `192.168.137.2` references.
- gdb-multiarch sysroot/architecture notes should mention aarch64 (RPi4, 64-bit) instead
  of armhf (BBB, 32-bit).
- `.vscode/launch.json`'s "Remote Debug RPi4" config already points at
  `192.168.1.7:2345` — the worked example in this lesson should walk through starting
  `gdbserver :2345 ./<program>` on the Pi over SSH and attaching from VS Code.

## Concepts to cover (topic checklist for next authoring pass)

- [ ] Update worked remote-debug example to use `ydt@192.168.1.7` and aarch64 binaries
- [ ] Confirm gdb-multiarch + `-gdb-set sysroot /` workflow against the RPi4 target
- [ ] Note any RPi4-specific quirks (e.g. Debian trixie's gdbserver version)

## Reusable from BBB version

Debug symbols/DWARF theory, ASan/Valgrind sections, and general GDB architecture
explanation are board-agnostic and directly reusable as-is. Only the worked remote-debug
example (target IP, architecture) needs updating.

## Reference material available in this repo

- `docs/linux_programming_interface_book/chapters/INDEX.md` (process/signal background, if referenced)
