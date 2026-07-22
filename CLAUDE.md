# Embedded Linux Training - AI-First (Raspberry Pi 4)

Repo chứa học liệu chương trình đào tạo Embedded Linux (Raspberry Pi 4) theo hướng AI-first.
Giảng viên: Lưu An Phú | FPT Software - Corporate Training Center.

> Repo này là bản song song của khóa BeagleBone Black (`embedded_linux_ai_first`), tái sử dụng
> các bài lý thuyết chung, sách tham khảo, và project mini_edr. Một số bài gắn chặt phần cứng
> AM335x/BBB (device tree, pin muxing, Yocto, U-Boot) hiện là **placeholder TODO**, cần viết lại
> nội dung cho BCM2711/RPi4 — xem file `*_rpi4_TODO.md` trong từng thư mục bài tương ứng.

## Cấu trúc thư mục

```
.
├── conversations/                  # Log các cuộc hội thoại với Claude Code
├── docs/
│   ├── lessons/<NN>_<topic>/       # Học liệu từng bài (markdown, tạo bằng AI)
│   ├── linux_programming_interface_book/  # Sách TLPI tham khảo
│   ├── linux_device_drivers_3rd_book/     # Sách LDD3 (Corbet, Rubini, Kroah-Hartman)
│   ├── essential_linux_device_drivers_book/ # Sách ELDD (Venkateswaran)
│   ├── yocto_docs/                 # Tài liệu chính thức Yocto Project (chia chapter)
│   └── raspberrypi_docs/
│       └── hw-docs/                # Tài liệu phần cứng RPi4 (TODO: đang là placeholder)
├── examples/
│   ├── lessons/<NN>_<topic>/       # Example code & bài thực hành
│   └── projects/                   # Sample projects hoàn chỉnh (source + docs)
│       └── mini_edr/               # Mini EDR agent (kprobe + netlink), board-agnostic
└── CLAUDE.md
```

Mỗi bài học gồm: file markdown học liệu trong `docs/lessons/` + example code trong `examples/lessons/`.

## Conversation logs

- Mọi cuộc hội thoại với Claude Code được lưu trong `conversations/`
- Cuối mỗi cuộc hội thoại, tạo file log tóm tắt nội dung trao đổi và kết quả đạt được
- Đặt tên file: `YYYY-MM-DD_<chủ-đề-ngắn>.md`

## Target board

- Board: **Raspberry Pi 4** (SoC: Broadcom BCM2711)
- OS: Raspberry Pi OS / Debian GNU/Linux 13 (trixie), kernel `6.18.33+rpt-rpi-v8`, **aarch64 (64-bit)**
- IP: `192.168.1.7` (mạng local)
- SSH/SCP: `ssh ydt@192.168.1.7` / `scp <file> ydt@192.168.1.7:/home/ydt/`
  (đã cấu hình key-based auth, không cần password)
- Thư mục làm việc trên target: `/home/ydt`

## Coding convention

Source code C tuân theo **Linux kernel coding style**:
- Indent bằng tab, tab width = 8
- Mở ngoặc nhọn `{` cùng dòng với statement (trừ function definition)
- Tên biến, hàm: `snake_case`, viết thường
- Tên macro, constant: `UPPER_CASE`
- Dòng không quá 80 ký tự (linh hoạt đến 100 nếu cần)
- Không dùng `typedef` che giấu struct/pointer trừ khi có lý do rõ ràng
- Comment dùng `/* */` cho block, `//` cho inline ngắn

Tham khảo: https://www.kernel.org/doc/html/latest/process/coding-style.html

## Build

- **"compile"** = dùng `gcc` của host (chạy trên máy host, x86_64)
- **"cross compile"** = dùng `aarch64-linux-gnu-gcc` cho RPi4 (aarch64)

Toolchain đã cài sẵn trên host qua gói `crossbuild-essential-arm64` — gọi trực tiếp từ PATH,
không cần path riêng như setup BBB trước đây. Các công cụ liên quan cũng đã cài sẵn:
`gdb-multiarch` (remote debug), `qemu-aarch64-static` (chạy thử binary aarch64 ngay trên host
qua QEMU user-mode), `dtc` (device-tree-compiler).

```bash
# Compile cho host
gcc -g -O0 -Wall -Wextra -std=c99 -o <output> <source>.c

# Cross compile cho RPi4 (aarch64)
aarch64-linux-gnu-gcc -g -O0 -Wall -Wextra -std=c99 -o <output> <source>.c

# Deploy + chạy trên target qua SSH
scp <output> ydt@192.168.1.7:/home/ydt/
ssh ydt@192.168.1.7 '/home/ydt/<output>'

# Compile với Address Sanitizer (host)
gcc -g -O1 -fsanitize=address -fno-omit-frame-pointer -o <output> <source>.c

# Kiểm tra memory leak (host)
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./<program>
```

## RPi4 Kernel module build (TODO)

Chưa có kernel source tree cross-compile sẵn cho RPi4 trên host (khác BBB, không có
path build sẵn). Cách build kernel module hiện tại: build **trực tiếp trên target**
(native build) bằng header khớp với kernel đang chạy:

```bash
# Trên target (RPi4), một lần:
sudo apt install raspberrypi-kernel-headers

# Build module (Makefile dùng KDIR ?= /lib/modules/$(shell uname -r)/build)
# Từ host: rsync thư mục lesson sang target rồi build
rsync -avz examples/lessons/08_kernel_module/ ydt@192.168.1.7:/home/ydt/08_kernel_module/
ssh ydt@192.168.1.7 'cd /home/ydt/08_kernel_module && make'
```

TODO cho các bài sau (lesson 13 Yocto, lesson 15 boot process):
- Nếu cần cross-compile kernel module trên host: clone `https://github.com/raspberrypi/linux`,
  checkout tag khớp `6.18.33+rpt-rpi-v8`, build với `ARCH=arm64 CROSS_COMPILE=aarch64-linux-gnu-`.
- RPi4 mặc định **không dùng U-Boot** — boot qua GPU firmware
  (`bootcode.bin` / `start4.elf` + `config.txt`). U-Boot trên RPi4 là tùy chọn/nâng cao
  (thường dùng làm second-stage bootloader). Xem chi tiết trong
  `docs/lessons/15_uboot/uboot_rpi4_TODO.md`.

## Tài liệu tham khảo

> **Quy tắc ưu tiên**: Khi cần thông tin về Raspberry Pi 4, SoC BCM2711, hoặc Linux programming,
> **luôn tìm trong repo trước** (hw-docs, TLPI book, LDD3, ELDD). Tài liệu trong repo đã được
> kiểm chứng và chuẩn hơn nguồn trên mạng. Chỉ dùng kiến thức bên ngoài khi repo không cover.

### Hardware docs (Raspberry Pi 4 / BCM2711)

```
docs/raspberrypi_docs/hw-docs/index.md
```

**TODO**: thư mục này hiện chỉ có index placeholder — cần bổ sung tài liệu BCM2711
(peripherals datasheet, GPIO 40-pin pinout, ví dụ device tree overlay từ `/boot/overlays/`,
tài liệu binding pinctrl-bcm2835) trước khi dùng cho lesson 10 (Device Tree) và lesson 12
(Pin Muxing).

### Linux Programming Interface

Khi người dùng hỏi về lý thuyết hệ điều hành ở tầng user-space (system calls, file I/O, processes, threads, signals, IPC, sockets, memory management, scheduling, ...), **ưu tiên tra cứu** trong:

```
docs/linux_programming_interface_book/chapters/
```

Đây là sách *The Linux Programming Interface* (Michael Kerrisk) đã split thành 64 chapter.
- File index: `docs/linux_programming_interface_book/chapters/INDEX.md`
- Đọc INDEX.md để xác định chapter phù hợp, sau đó đọc chapter đó để trả lời.
- Chỉ dùng kiến thức bên ngoài khi sách không cover chủ đề được hỏi.

### Linux Device Drivers, 3rd Edition (LDD3)

Khi người dùng hỏi về **kernel module, device driver cơ bản** (char driver, block driver, network driver, PCI, USB, memory mapping, DMA, concurrency, interrupt handling, device model, debugging), **ưu tiên tra cứu** trong:

```
docs/linux_device_drivers_3rd_book/chapters/
```

Đây là sách *Linux Device Drivers, 3rd Edition* (Corbet, Rubini, Kroah-Hartman) đã split thành 18 chapter.
- File index: `docs/linux_device_drivers_3rd_book/chapters/INDEX.md`
- Đọc INDEX.md để xác định chapter phù hợp, sau đó đọc chapter đó để trả lời.
- Chỉ dùng kiến thức bên ngoài khi sách không cover chủ đề được hỏi.

### Essential Linux Device Drivers

Khi người dùng hỏi về **device driver cho các bus/thiết bị cụ thể** (serial/UART, input subsystem, I2C, SPI, PCMCIA, PCI, USB, video/framebuffer, MTD/flash, embedded Linux, user-space drivers, driver debugging), **ưu tiên tra cứu** trong:

```
docs/essential_linux_device_drivers_book/chapters/
```

Đây là sách *Essential Linux Device Drivers* (Sreekrishnan Venkateswaran) đã split thành 19 chapter (ch01-12, ch17-23).
- File index: `docs/essential_linux_device_drivers_book/chapters/INDEX.md`
- Đọc INDEX.md để xác định chapter phù hợp, sau đó đọc chapter đó để trả lời.
- Chỉ dùng kiến thức bên ngoài khi sách không cover chủ đề được hỏi.

### Yocto Project (tài liệu chính thức)

Khi cần tra cứu Yocto/BitBake, đọc `docs/yocto_docs/INDEX.md` trước, sau đó đọc file cụ thể.

## Ngôn ngữ

- Commit message: ưu tiên **tiếng Việt**
- Học liệu markdown: tiếng Việt xen tiếng Anh (thuật ngữ kỹ thuật giữ nguyên tiếng Anh)
- Code comment: tiếng Anh
