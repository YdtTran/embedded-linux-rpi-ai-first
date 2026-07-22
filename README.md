# Embedded Linux Training — AI-First (Raspberry Pi 4)

Học liệu chương trình đào tạo **Embedded Linux** trên nền tảng **Raspberry Pi 4** (SoC BCM2711),
theo phương pháp **AI-First**: tập trung hiểu bản chất, dùng AI hỗ trợ code, developer luôn
review & verify lại kết quả.

**Giảng viên:** Lưu An Phú | FPT Software - Corporate Training Center
**Thời lượng:** 60 giờ / 20 buổi

> Repo này là bản song song của khóa BeagleBone Black (`embedded_linux_ai_first`), tái sử dụng
> các bài lý thuyết chung, sách tham khảo, và project mẫu `mini_edr`. Một số bài gắn chặt phần cứng AM335x/BBB
> (device tree, pin muxing, Yocto, U-Boot) hiện còn là **placeholder TODO** cho tới khi được
> viết lại cho BCM2711/RPi4 — xem cột "Trạng thái" bên dưới và các file `*_rpi4_TODO.md`.

## Target board

| | |
|---|---|
| Board | Raspberry Pi 4 (SoC Broadcom BCM2711) |
| OS | Raspberry Pi OS / Debian 13 "trixie", kernel `6.18.33+rpt-rpi-v8`, aarch64 (64-bit) |
| Bootloader | GPU firmware (`bootcode.bin`/`start4.elf` + `config.txt`) — **không** dùng U-Boot mặc định |

## Cấu trúc thư mục

```
.
├── conversations/                    # Log các buổi làm việc với Claude Code
├── docs/
│   ├── lessons/<NN>_<topic>/         # Học liệu từng bài (markdown)
│   ├── linux_programming_interface_book/   # Sách TLPI (Kerrisk) — 64 chapter
│   ├── linux_device_drivers_3rd_book/      # Sách LDD3 (Corbet/Rubini/Kroah-Hartman) — 18 chapter
│   ├── essential_linux_device_drivers_book/ # Sách ELDD (Venkateswaran) — 19 chapter
│   ├── yocto_docs/                   # Tài liệu chính thức Yocto Project
│   └── raspberrypi_docs/hw-docs/     # Tài liệu phần cứng RPi4 (đang bổ sung)
├── examples/
│   ├── lessons/<NN>_<topic>/         # Example code & bài thực hành đi kèm mỗi bài
│   └── projects/mini_edr/            # Mini EDR agent (kprobe + netlink), không phụ thuộc board
└── CLAUDE.md                          # Quy ước làm việc với Claude Code trong repo này
```

## Danh sách bài học

| # | Chủ đề | Trạng thái |
|---|--------|:---:|
| 01 | Getting Familiar with Linux Programming | ✅ |
| 02 | Lập trình File trên Linux (TLPI ch4/5/13/15/18) | ✅ |
| 03 | Multi-thread Programming | ✅ |
| 04 | Process | ✅ |
| 05 | Virtual Memory | ✅ |
| 06 | Debugging Technique | 🚧 TODO (RPi4) |
| 07 | IPC | ✅ |
| 08 | Kernel Module | ✅ |
| 09 | Character Driver | ✅ |
| 10 | Device Tree | 🚧 TODO (RPi4) |
| 11 | I2C | ✅ |
| 12 | Pin Muxing | 🚧 TODO (RPi4) |
| 13 | Yocto | 🚧 TODO (RPi4) |
| 14 | Final Project | 🚧 TODO |
| 15 | U-Boot / Boot Process | 🚧 TODO (RPi4) |

## Build

```bash
# Compile trên host (x86_64)
gcc -g -O0 -Wall -Wextra -std=c99 -o <output> <source>.c

# Cross compile cho RPi4 (aarch64) — cần gói crossbuild-essential-arm64
aarch64-linux-gnu-gcc -g -O0 -Wall -Wextra -std=c99 -o <output> <source>.c

# Deploy + chạy trên target qua SSH (đã cấu hình key-based auth)
scp <output> ydt@192.168.1.7:/home/ydt/
ssh ydt@192.168.1.7 '/home/ydt/<output>'
```

Chi tiết đầy đủ về toolchain, build kernel module, debugging tools (ASan, Valgrind, gdb-multiarch,
qemu-aarch64-static)... xem trong [`CLAUDE.md`](CLAUDE.md).

## Coding convention

Source code C tuân theo **Linux kernel coding style** (tab indent, K&R brace style, `snake_case`,
dòng ≤ 80 ký tự). Chi tiết: [`CLAUDE.md`](CLAUDE.md) hoặc
[kernel.org coding-style](https://www.kernel.org/doc/html/latest/process/coding-style.html).

## Ngôn ngữ

Học liệu tiếng Việt xen thuật ngữ kỹ thuật tiếng Anh; code comment tiếng Anh; commit message
tiếng Việt.
