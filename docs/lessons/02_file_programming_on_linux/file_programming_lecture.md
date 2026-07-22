# Bài giảng: Lập trình File trên Linux
**Khóa học:** Lập trình trên Linux — 60 giờ / 20 buổi
**Giảng viên:** Lưu An Phú | FPT Software - Corporate Training Center
**Thời lượng:** 4 giờ (có thể chia 2 buổi)
**Đối tượng:** Embedded developer chuyển sang Linux
**Tài liệu gốc:** *The Linux Programming Interface* (TLPI) — chương 4, 5, 13, 15, 18

---

## Phần 1 — File descriptor & Universal I/O Model (45 phút)

### 1.0 Vấn đề ban đầu — Vì sao Linux coi "mọi thứ đều là file"?

Trên MCU, mỗi loại ngoại vi (UART, SPI, GPIO, flash...) có một cách truy cập riêng: thanh ghi riêng, địa chỉ riêng, driver riêng, API riêng. Muốn đọc UART thì gọi `UART_Read()`, muốn ghi flash thì gọi `Flash_Write()` — không có điểm chung nào giữa hai API này.

Linux giải quyết bài toán "hàng trăm loại thiết bị khác nhau" bằng một ý tưởng rất đơn giản nhưng mạnh mẽ: **mọi tài nguyên I/O — file thường, thiết bị, pipe, socket, terminal — đều được truy cập qua đúng 4 system call**: `open()`, `read()`, `write()`, `close()`. Đây gọi là **universal I/O model**.

> Chương trình chỉ dùng 4 system call này thì có thể chạy được trên bất kỳ loại file nào, không cần biết phía sau là ổ đĩa, terminal hay ổ USB.

```bash
$ ./copy test.txt test.bak       # copy file thường
$ ./copy a.txt /dev/tty          # copy vào terminal
$ ./copy /dev/tty b.txt          # copy từ terminal vào file
```

Cả 4 lệnh trên dùng chung một binary `copy`, không có dòng code nào biết trước đối số là ổ đĩa hay terminal. Việc "hiểu" thiết bị cụ thể là việc của kernel (thông qua device driver), không phải việc của ứng dụng.

### 1.1 Góc nhìn từ embedded developer

| | MCU (bare-metal) | Linux |
|---|---|---|
| Truy cập UART | Ghi trực tiếp thanh ghi `UART->DR` | `write(fd, buf, len)` trên `/dev/ttyAMA0` |
| API cho từng thiết bị | Mỗi thiết bị một bộ hàm riêng | Cùng 4 system call cho mọi thiết bị |
| Ai "hiểu" phần cứng | Code ứng dụng | Kernel driver (ẩn sau file descriptor) |
| Muốn thao tác đặc thù | Viết thẳng vào register | `ioctl()` — cửa thoát hiểm ngoài universal model |

> **Câu hỏi thảo luận:** Nếu một ngày bạn đổi từ UART sang một loại cảm biến I2C hoàn toàn khác, code ứng dụng dùng `read()`/`write()` có cần sửa nhiều không? Vì sao?

### 1.2 File descriptor — con số đại diện cho "file đang mở"

Mỗi process có một **bảng file descriptor** riêng — mảng các số nguyên không âm, mỗi số trỏ tới một "file đang mở". Theo quy ước, 3 descriptor đầu tiên luôn được shell mở sẵn trước khi chương trình chạy:

| FD | Ý nghĩa | Tên POSIX |
|----|---------|-----------|
| 0 | standard input | `STDIN_FILENO` |
| 1 | standard output | `STDOUT_FILENO` |
| 2 | standard error | `STDERR_FILENO` |

`open()` luôn trả về **file descriptor nhỏ nhất đang chưa dùng** — đây là quy tắc SUSv3, và ta có thể lợi dụng nó: đóng fd 0 rồi mở file mới, file đó chắc chắn nhận fd 0.

### 1.3 Bốn system call cốt lõi

```c
#include <fcntl.h>
#include <unistd.h>

int fd = open(pathname, flags, mode);   /* mode chỉ cần khi có O_CREAT */
ssize_t n = read(fd, buffer, count);    /* trả về 0 khi EOF, -1 khi lỗi */
ssize_t n = write(fd, buffer, count);   /* có thể ghi ít hơn count byte */
int status = close(fd);
```

**Bảng flags của `open()`** (nhóm quan trọng nhất trong training này):

| Flag | Ý nghĩa |
|------|---------|
| `O_RDONLY` / `O_WRONLY` / `O_RDWR` | Chế độ truy cập — bắt buộc chọn đúng 1 trong 3, không OR với nhau |
| `O_CREAT` | Tạo file nếu chưa tồn tại (bắt buộc kèm `mode`) |
| `O_EXCL` | Kết hợp với `O_CREAT`: tạo file phải là "duy nhất" — lỗi `EEXIST` nếu đã tồn tại |
| `O_TRUNC` | Nếu file đã tồn tại, cắt về 0 byte |
| `O_APPEND` | Mọi lần `write()` luôn ghi vào cuối file (atomic — xem Phần 2) |
| `O_NONBLOCK` | Không block khi mở/đọc/ghi (dùng cho pipe, FIFO, socket) |
| `O_DIRECTORY` | Lỗi nếu pathname không phải thư mục |
| `O_CLOEXEC` | Tự đóng fd khi `exec()` — nên bật mặc định trong code hiện đại |

```c
/* Mở/tạo file mới, ghi/đọc, cắt về 0 byte nếu đã tồn tại */
fd = open("myfile", O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
```

> Quyền thật sự đặt lên file mới **không chỉ** phụ thuộc `mode` truyền vào, mà còn bị `umask` của process lọc bớt — chi tiết ở Phần 4.

### 1.4 File offset và lseek()

Kernel giữ một **file offset** cho mỗi file đang mở — vị trí byte sẽ được đọc/ghi tiếp theo. `read()`/`write()` tự động dịch offset này về phía trước. `lseek()` cho phép dịch chuyển offset một cách tường minh mà **không** đụng tới thiết bị vật lý:

```c
#include <unistd.h>
off_t lseek(int fd, off_t offset, int whence);
```

| whence | Ý nghĩa |
|--------|---------|
| `SEEK_SET` | offset tính từ đầu file |
| `SEEK_CUR` | offset tính từ vị trí hiện tại (có thể âm) |
| `SEEK_END` | offset tính từ cuối file (có thể âm) |

```c
off_t cur = lseek(fd, 0, SEEK_CUR);   /* lấy vị trí hiện tại, không dịch chuyển */
```

**File hole:** nếu `lseek()` vượt quá cuối file rồi `write()`, khoảng trống ở giữa gọi là **hole** — đọc ra toàn byte 0, nhưng **không** chiếm dung lượng đĩa thật cho tới khi có dữ liệu ghi vào. Core dump là ví dụ file có hole rất lớn.

> `lseek()` không áp dụng được cho pipe, FIFO, socket, terminal — gọi sẽ lỗi `ESPIPE`. Đây là hệ quả tự nhiên của universal I/O: không phải mọi "file" đều có khái niệm vị trí tuần tự.

### 1.5 Vì sao `read()` không tự thêm ký tự `'\0'`?

```c
char buf[BUF_SIZE + 1];
ssize_t n = read(fd, buf, BUF_SIZE);
buf[n] = '\0';           /* phải tự thêm — read() không biết đây là text hay binary */
```

`read()` chỉ chuyển byte thô — nó không có khái niệm "chuỗi kết thúc bằng null". Đây là điểm khác biệt lớn với các hàm string của C mà embedded developer quen dùng.

### Example code

Chương trình `file_io_demo.c` (trong `examples/lessons/02_file_programming_on_linux/`) minh họa toàn bộ Phần 1: `open()`, `write()`, `sync()`, `lseek()` (SEEK_SET/SEEK_END), `read()`, `close()` trên cùng một file. Biên dịch và chạy:

```bash
gcc -g -O0 -Wall -Wextra -std=c99 -o file_io_demo file_io_demo.c
./file_io_demo
cat testfile.txt
```

---

## Phần 2 — Atomicity, fcntl() và quan hệ file descriptor ↔ open file (45 phút)

### 2.1 Race condition khi tạo file "độc quyền"

Giả sử ta muốn đảm bảo **chính process của mình** là người tạo ra file (không phải process khác đã tạo trước). Cách làm "tưởng như đúng":

```c
fd = open(path, O_WRONLY);              /* Bước 1: kiểm tra file đã tồn tại chưa */
if (fd == -1 && errno == ENOENT) {
	/* KHOẢNG HỞ: process khác có thể tạo file ngay tại đây */
	fd = open(path, O_WRONLY | O_CREAT, mode);   /* Bước 2: tạo file */
}
```

Nếu hai process cùng chạy đoạn code này, cả hai đều có thể đi qua "khoảng hở" và cùng tin rằng mình là người tạo file — đây là **race condition**: kết quả phụ thuộc vào thứ tự CPU lập lịch hai process, chứ không phải logic chương trình.

**Giải pháp:** một lệnh `open()` duy nhất với `O_CREAT | O_EXCL`. Kernel đảm bảo kiểm tra "đã tồn tại chưa" và "tạo file" là **một thao tác nguyên tử (atomic)** — không thể bị process khác chen vào giữa.

```c
fd = open(path, O_WRONLY | O_CREAT | O_EXCL, S_IRUSR | S_IWUSR);
if (fd == -1 && errno == EEXIST)
	printf("File đã tồn tại — không phải mình tạo\n");
```

> **Atomicity** là khái niệm sẽ gặp lại nhiều lần: mọi system call đều được kernel thực thi trọn vẹn, không bị ngắt giữa chừng bởi process/thread khác.

### 2.2 Race condition khi nhiều process cùng append log

Tưởng tượng nhiều tiến trình cùng ghi log vào một file chung:

```c
lseek(fd, 0, SEEK_END);   /* Bước 1: seek tới cuối file */
write(fd, buf, len);      /* Bước 2: ghi dữ liệu */
```

Nếu process A bị ngắt giữa 2 bước, process B cũng seek-rồi-ghi, sau đó A chạy tiếp và ghi đè lên đúng vị trí B vừa ghi — **mất dữ liệu**. Đây chính là lý do tồn tại flag `O_APPEND`: nó gộp "seek tới cuối" + "ghi" thành **một bước atomic** ở tầng kernel.

```c
fd = open("app.log", O_WRONLY | O_CREAT | O_APPEND, 0644);
```

> Một vài file system (ví dụ NFS cũ) không hỗ trợ `O_APPEND` atomic — kernel âm thầm quay lại chuỗi lseek+write không an toàn. Trên ext4 của Raspberry Pi OS, `O_APPEND` hoạt động đúng như mô tả.

### 2.3 fcntl() — đọc/sửa flags của file đang mở

```c
#include <fcntl.h>
int fcntl(int fd, int cmd, ...);
```

Dùng khi ta **không** phải người mở file (ví dụ fd 0/1/2 do shell mở sẵn), hoặc fd đến từ `pipe()`/`socket()` (không đi qua `open()`):

```c
int flags = fcntl(fd, F_GETFL);
flags |= O_APPEND;
fcntl(fd, F_SETFL, flags);
```

Chỉ một số flag sửa được qua `F_SETFL`: `O_APPEND`, `O_NONBLOCK`, `O_ASYNC`, `O_DIRECT`, `O_NOATIME`. Các flag "creation" như `O_CREAT`, `O_EXCL` chỉ có ý nghĩa lúc `open()`, không đọc/sửa lại được.

### 2.4 Ba tầng cấu trúc kernel: fd table → open file description → i-node

Đây là phần hay bị hiểu sai nhất khi mới học Linux I/O. Có **ba** bảng riêng biệt:

```
Process A                  Open File Table            I-node Table
(per-process)              (system-wide)               (system-wide)

fd 0 ──┐
fd 1 ──┼──> entry #23 (offset, status flags) ──> i-node #1976
fd 20 ─┘

Process B
fd 2 ────> entry #73 (offset, status flags) ──> i-node #1976
```

- **File descriptor table** (mỗi process một bảng riêng): chỉ giữ 1 flag — close-on-exec — và con trỏ tới open file description.
- **Open file description** (toàn hệ thống): giữ **file offset**, **status flags** (`O_APPEND`, `O_NONBLOCK`...), access mode.
- **I-node** (toàn hệ thống): giữ metadata thật của file — type, permission, size, timestamps (xem Phần 4).

**Hệ quả quan trọng:**
1. Hai fd cùng trỏ tới **một** open file description (do `dup()`/`dup2()`/`fork()`) → **chia sẻ file offset**. Đổi offset qua fd này thì fd kia cũng thấy thay đổi.
2. Hai fd mở **độc lập** cùng một file (2 lần gọi `open()`) → 2 open file description khác nhau → **offset riêng biệt**, dù cùng trỏ tới 1 i-node.

```c
int newfd = dup(oldfd);        /* fd mới, thấp nhất đang trống, cùng open file description */
dup2(oldfd, 2);                 /* ép fd 2 trỏ tới cùng open file description với oldfd */
```

> Đây là cơ chế đứng sau `2>&1` trong shell: fd 2 được `dup2()` để trỏ chung open file description với fd 1 — không phải mở lại file, vì nếu mở lại thì 2 fd sẽ có 2 offset riêng và có thể ghi đè lẫn nhau.

### 2.5 pread()/pwrite() và readv()/writev()

`pread()`/`pwrite()` đọc/ghi tại một offset chỉ định **mà không đổi file offset hiện tại** — tương đương lseek + read/write nhưng **atomic** (rất quan trọng khi nhiều thread share cùng fd, tránh race condition trên offset — liên hệ bài Multithread).

```c
ssize_t pread(int fd, void *buf, size_t count, off_t offset);
ssize_t pwrite(int fd, const void *buf, size_t count, off_t offset);
```

`readv()`/`writev()` gom nhiều buffer rời rạc thành 1 system call (scatter-gather I/O), tránh phải cấp phát buffer trung gian và copy dữ liệu 2 lần:

```c
struct iovec iov[3] = {
	{ .iov_base = &header, .iov_len = sizeof(header) },
	{ .iov_base = payload, .iov_len = payload_len },
	{ .iov_base = &crc,    .iov_len = sizeof(crc) },
};
writev(fd, iov, 3);   /* ghi cả 3 vùng nhớ trong 1 lệnh, atomic */
```

### 2.6 truncate()/ftruncate() và tạo file tạm an toàn

```c
int truncate(const char *pathname, off_t length);   /* qua tên file */
int ftruncate(int fd, off_t length);                /* qua fd đang mở */
```

Tạo file tạm an toàn (tránh race condition và tên trùng) dùng `mkstemp()`:

```c
char template[] = "/tmp/applogXXXXXX";
int fd = mkstemp(template);    /* tạo + mở atomic, quyền 0600, O_EXCL ngầm định */
unlink(template);              /* xóa tên ngay — file vẫn tồn tại tới khi close() */
```

> **Câu hỏi kiểm tra:** Sau `unlink()`, nếu chương trình crash mà chưa `close(fd)`, file tạm có bị rò rỉ (leak) trên đĩa không? Vì sao? (Gợi ý: xem lại Phần 5.4 — file chỉ thật sự bị xóa khi *toàn bộ* fd tham chiếu tới nó đã đóng, **và** kernel dọn fd của process khi nó kết thúc — kể cả crash.)

---

## Phần 3 — Buffering: kernel buffer cache và stdio (35 phút)

### 3.0 Vấn đề: vì sao 1 lệnh `write()` 1000 byte nhanh hơn 1000 lệnh `write()` 1 byte?

`read()`/`write()` trên file đĩa **không** đụng trực tiếp tới đĩa — chúng chỉ copy dữ liệu giữa buffer user-space và **buffer cache** trong kernel. Đĩa được đồng bộ ở một thời điểm khác, do kernel tự quyết định. Số lượng disk access là như nhau dù buffer to hay nhỏ, nhưng **số lượng system call** thì khác nhau rất nhiều — và mỗi system call có chi phí chuyển ngữ cảnh (user ↔ kernel) cố định.

TLPI đo thực nghiệm copy file 100MB với các `BUF_SIZE` khác nhau: buffer 1 byte mất ~107 giây, buffer 4096 byte chỉ mất ~2 giây — cải thiện hơn 50 lần chỉ bằng cách gộp write() thành khối lớn hơn.

> **Bài học thực hành:** luôn đọc/ghi theo khối (4KB trở lên), tránh gọi `read()`/`write()` từng byte trong vòng lặp.

### 3.1 Buffering ở tầng stdio (thư viện C, không phải kernel)

Khi dùng `fprintf()`, `fgets()`, `fputc()`... (không phải `read()`/`write()` trực tiếp), stdio còn thêm **một lớp buffer nữa** ở user-space, giảm tiếp số lượng system call.

| Mode | Ý nghĩa | Mặc định cho |
|------|---------|--------------|
| `_IONBF` | Không buffer — mỗi lời gọi ra ngay 1 system call | `stderr` |
| `_IOLBF` | Buffer theo dòng — flush khi gặp `\n` | stream nối terminal |
| `_IOFBF` | Buffer đầy đủ — flush khi buffer đầy | stream nối file đĩa |

```c
setvbuf(stdout, buf, _IOFBF, BUF_SIZE);   /* phải gọi trước bất kỳ thao tác I/O nào khác trên stream */
```

`fflush(stream)` đẩy buffer **user-space** của stdio xuống kernel buffer — **không** đảm bảo dữ liệu đã tới đĩa vật lý.

### 3.2 Ép dữ liệu xuống đĩa thật: fsync(), fdatasync(), sync(), O_SYNC

```c
int fsync(int fd);       /* flush cả data + metadata (timestamp, size...) */
int fdatasync(int fd);   /* chỉ flush data + metadata cần thiết để đọc lại đúng — nhanh hơn */
void sync(void);          /* flush toàn bộ buffer cache của hệ thống */
```

Mở file với `O_SYNC` thì **mọi** `write()` sau đó tự động đồng bộ xuống đĩa trước khi trả về — an toàn nhưng **chậm hơn tới hàng trăm/nghìn lần** so với buffered I/O (TLPI đo: buffer 1 byte, không `O_SYNC` mất 0.73s; có `O_SYNC` mất 1030s cho 1 triệu byte).

### 3.3 Liên hệ embedded: ghi log lên thẻ SD khi mất điện đột ngột

Trên MCU, ghi flash thường là thao tác đồng bộ, thấy ngay kết quả. Trên Linux, `write()` trả về "thành công" không có nghĩa dữ liệu đã nằm trên thẻ SD — nó có thể vẫn còn trong buffer cache của RAM. Nếu RPi4 mất điện đột ngột (rút nguồn, không shutdown đúng cách), dữ liệu trong buffer cache **chưa flush sẽ mất**, kể cả khi ứng dụng log đã in "ghi thành công".

> **Câu hỏi thảo luận:** Một watchdog daemon ghi log mỗi giây. Nếu gọi `fsync()` sau mỗi dòng log thì an toàn nhưng hao mòn thẻ SD nhanh và chậm hệ thống; nếu không gọi thì có thể mất log ngay trước sự cố. Bạn sẽ thiết kế trade-off này thế nào? (Gợi ý: `fdatasync()` định kỳ, hoặc chỉ `fsync()` với các bản ghi "quan trọng" như lỗi nghiêm trọng.)

---

## Phần 4 — File Attributes & Permissions (40 phút)

### 4.1 stat()/lstat()/fstat() — lấy metadata của file

```c
#include <sys/stat.h>
int stat(const char *pathname, struct stat *buf);    /* theo tên, đi theo symlink */
int lstat(const char *pathname, struct stat *buf);   /* theo tên, KHÔNG đi theo symlink */
int fstat(int fd, struct stat *buf);                 /* theo fd đang mở */
```

Các trường quan trọng trong `struct stat`:

```c
struct stat {
	dev_t     st_dev;     /* thiết bị chứa file */
	ino_t     st_ino;     /* số i-node — cùng st_dev+st_ino = cùng 1 file vật lý */
	mode_t    st_mode;    /* loại file + quyền truy cập */
	nlink_t   st_nlink;   /* số hard link tới file này */
	uid_t     st_uid;
	gid_t     st_gid;
	off_t     st_size;    /* dung lượng logic (byte) */
	blksize_t st_blksize; /* kích thước block I/O tối ưu, thường 4096 */
	blkcnt_t  st_blocks;  /* số block 512B THẬT SỰ cấp phát (có thể < st_size nếu có hole) */
	time_t    st_atime;   /* last access */
	time_t    st_mtime;   /* last modification (nội dung) */
	time_t    st_ctime;   /* last status change (metadata: quyền, chủ sở hữu...) */
};
```

Loại file được rút ra bằng macro (không tự AND với `S_IFMT`):

```c
if (S_ISREG(sb.st_mode))  printf("regular file\n");
if (S_ISDIR(sb.st_mode))  printf("directory\n");
if (S_ISLNK(sb.st_mode))  printf("symbolic link\n");   /* chỉ lstat() mới trả về loại này */
```

### 4.2 Permission bits trong st_mode

```
┌────────┬───┬───┬───┬───────────┬───────────┬───────────┐
│ (type) │ U │ G │ T │  owner    │  group    │  other    │
└────────┴───┴───┴───┴───────────┴───────────┴───────────┘
          suid sgid sticky  rwx        rwx         rwx
```

| Constant | Octal | Ý nghĩa |
|----------|-------|---------|
| `S_IRUSR`/`S_IWUSR`/`S_IXUSR` | 0400/0200/0100 | read/write/execute — owner |
| `S_IRGRP`/`S_IWGRP`/`S_IXGRP` | 040/020/010 | read/write/execute — group |
| `S_IROTH`/`S_IWOTH`/`S_IXOTH` | 04/02/01 | read/write/execute — other |
| `S_ISUID`/`S_ISGID`/`S_ISVTX` | 04000/02000/01000 | set-UID / set-GID / sticky bit |

**Với thư mục, ý nghĩa 3 bit khác hẳn với file thường:**

| Bit | Trên file | Trên thư mục |
|-----|-----------|--------------|
| read | đọc nội dung file | liệt kê được tên file trong thư mục (`ls`) |
| write | sửa nội dung file | tạo/xóa file trong thư mục |
| execute | chạy được (chương trình/script) | **search permission** — truy cập được file/i-node bên trong |

> Có execute nhưng không có read trên thư mục: biết tên file thì truy cập được, nhưng không liệt kê được danh sách — kỹ thuật ẩn nội dung thư mục công khai thường dùng.

### 4.3 Thuật toán kiểm tra quyền

Kernel kiểm tra theo **thứ tự cố định**, dừng ngay khi tìm được luật áp dụng:

1. Process có quyền root (privileged) → luôn được phép.
2. Effective UID của process == owner của file → áp dụng quyền **owner**.
3. Effective GID (hoặc supplementary group) khớp group của file → áp dụng quyền **group**.
4. Ngược lại → áp dụng quyền **other**.

> Hệ quả gây bối rối: nếu quyền group "rộng" hơn owner (ví dụ `chmod u-rw file` xong group vẫn có `r`), thì **owner** của file lại đọc file của chính mình **không được**, trong khi thành viên group thì đọc được — vì bước 2 áp dụng owner rule trước và dừng lại luôn, không "rơi xuống" thử group.

### 4.4 umask() — bộ lọc quyền khi tạo file mới

Quyền thật sự = `mode` truyền vào `open()`/`mkdir()` **AND NOT** `umask` của process.

```c
umask(022);   /* tắt write cho group và other trên MỌI file/dir tạo sau lệnh này */

fd = open("f", O_CREAT | O_RDWR, 0666);   /* xin 0666 (rw-rw-rw-) */
/* umask 022 loại bỏ w khỏi group+other -> kết quả thật: 0644 (rw-r--r--) */
```

Đây là lý do file mới tạo trên Linux mặc định là `644` dù code xin `666` — umask mặc định của shell thường là `022`.

### 4.5 access() và cạm bẫy TOCTOU

```c
int access(const char *pathname, int mode);   /* F_OK, R_OK, W_OK, X_OK */
```

`access()` kiểm tra theo **real UID/GID** (khác `open()` dùng effective UID/GID) — hữu ích cho chương trình set-user-ID muốn hỏi "user thật sự chạy tôi có quyền không". Nhưng có khoảng hở thời gian giữa lúc `access()` trả lời "có quyền" và lúc `open()` thực sự chạy — nếu ai đó tráo symlink trong khoảng đó, chương trình có thể bị lừa thao tác nhầm file. Đây là ví dụ kinh điển của **TOCTOU (time-of-check to time-of-use) race condition** — liên hệ trực tiếp tới chủ đề an toàn bộ nhớ/security đã học ở bài 1.

> **Khuyến nghị thực hành tốt:** tránh `access()` rồi `open()` riêng lẻ; thay vào đó `open()` thẳng và xử lý lỗi `EACCES` nếu có.

---

## Phần 5 — Directories & Links (35 phút)

### 5.1 Hard link vs symbolic link

Một file **không có tên** bên trong i-node — tên chỉ tồn tại như một entry ánh xạ *(tên → số i-node)* bên trong thư mục cha. Vì vậy nhiều tên có thể cùng trỏ tới một i-node — gọi là **hard link**.

| | Hard link | Symbolic link |
|---|---|---|
| Trỏ tới | i-node trực tiếp | tên đường dẫn (string) |
| Cùng file system? | Bắt buộc | Không bắt buộc |
| Link tới thư mục? | Không cho phép | Cho phép |
| Xóa target gốc | File vẫn còn (link count -1) | Trở thành **dangling link** |
| `st_nlink` tính không? | Có | Không |
| Lệnh tạo | `ln old new` | `ln -s old new` |

```c
int link(const char *oldpath, const char *newpath);      /* tạo hard link */
int symlink(const char *target, const char *linkpath);   /* tạo symbolic link */
int unlink(const char *pathname);                          /* xóa 1 tên (link) */
ssize_t readlink(const char *pathname, char *buf, size_t bufsiz);  /* đọc nội dung symlink */
int rename(const char *oldpath, const char *newpath);
```

`unlink()` giảm link count của i-node đi 1; **file vật lý và dữ liệu chỉ thật sự bị giải phóng khi link count về 0 VÀ không còn fd nào đang mở tới nó**.

### 5.2 Thủ thuật "unlink ngay sau khi mở" — file tạm tự dọn dẹp

```c
int fd = open(path, O_CREAT | O_EXCL | O_RDWR, 0600);
unlink(path);            /* tên biến mất khỏi thư mục ngay lập tức */
/* ... vẫn read()/write() bình thường qua fd ... */
close(fd);                /* CHỈ TỚI ĐÂY, dữ liệu và i-node mới thật sự bị xóa */
```

Đây chính xác là cách `tmpfile()` trong thư viện C hoạt động bên trong — đảm bảo file tạm không bao giờ "rò rỉ" ra ngoài kể cả khi chương trình crash giữa chừng (kernel tự đóng mọi fd còn mở khi process kết thúc).

### 5.3 Duyệt thư mục: opendir()/readdir()/closedir()

Thư mục **không** đọc được bằng `read()` thông thường — phải dùng API riêng:

```c
#include <dirent.h>

DIR *dirp = opendir(path);
struct dirent *entry;

errno = 0;
while ((entry = readdir(dirp)) != NULL) {
	printf("%s\n", entry->d_name);
}
if (errno != 0)
	perror("readdir");   /* phân biệt "hết thư mục" với "có lỗi" bằng errno */

closedir(dirp);
```

`readdir()` trả về theo thứ tự **không sắp xếp** (đúng thứ tự vật lý trong thư mục — giống `ls -f`). Muốn biết loại file (file/dir/symlink...) mà không tốn thêm lệnh `lstat()`, một số file system (ext2/3/4, Btrfs) hỗ trợ trường `d_type` không chuẩn hóa trong `struct dirent`.

### 5.4 mkdir()/rmdir()

```c
int mkdir(const char *pathname, mode_t mode);   /* mode cũng bị lọc bởi umask */
int rmdir(const char *pathname);                /* thư mục phải RỖNG */
```

`mkdir()` chỉ tạo được **thành phần cuối cùng** của đường dẫn — `mkdir("a/b/c", ...)` yêu cầu `a/b` đã tồn tại từ trước (tương ứng `mkdir -p` ở shell mới tự tạo hết các cấp trung gian).

---

## Phần 6 — Lab (60 phút)

### Lab 1: Chứng minh race condition và atomic append

**Mục tiêu:** Nhìn thấy tận mắt hậu quả của việc *không* dùng `O_APPEND`, và xác nhận `O_APPEND` giải quyết được vấn đề.

**Bước 1:** Biên dịch chương trình sau (đã có sẵn dưới dạng `atomic_append.c` trong `examples/lessons/02_file_programming_on_linux/`):

```c
/* atomic_append.c - Demonstrate the race condition that O_APPEND fixes */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	int fd, flags;
	long i, num_bytes;
	char byte = 'x';

	if (argc < 3) {
		fprintf(stderr, "Usage: %s file num-bytes [x]\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	num_bytes = atol(argv[2]);

	flags = O_WRONLY | O_CREAT;
	flags |= (argc > 3) ? 0 : O_APPEND;   /* default: atomic append */

	fd = open(argv[1], flags, 0644);
	if (fd == -1) {
		perror("open");
		exit(EXIT_FAILURE);
	}

	for (i = 0; i < num_bytes; i++) {
		if (argc > 3)
			lseek(fd, 0, SEEK_END);   /* the "wrong" way: race window here */
		if (write(fd, &byte, 1) != 1) {
			perror("write");
			exit(EXIT_FAILURE);
		}
	}

	close(fd);
	return 0;
}
```

**Bước 2:** Chạy 2 tiến trình song song, KHÔNG có tham số thứ 3 (đường an toàn, `O_APPEND`):

```bash
gcc -g -O0 -Wall -Wextra -std=c99 -o atomic_append atomic_append.c
rm -f f1
./atomic_append f1 1000000 & ./atomic_append f1 1000000
wait
ls -l f1        # kỳ vọng: đúng 2,000,000 byte
```

**Bước 3:** Chạy lại với đường "sai" (tham số thứ 3 bất kỳ, dùng `lseek` + `write` tách rời):

```bash
rm -f f2
./atomic_append f2 1000000 x & ./atomic_append f2 1000000 x
wait
ls -l f2        # kỳ vọng: NHỎ HƠN 2,000,000 byte — dữ liệu bị ghi đè
```

**Câu hỏi kiểm tra:** Vì sao trường hợp `f2` cho kết quả *không ổn định* — chạy lại nhiều lần cho ra số byte khác nhau? Kết quả này có liên quan gì tới việc CPU lập lịch (schedule) hai process?

### Lab 2: Công cụ hiển thị file attributes (giống `stat(1)`)

**Mục tiêu:** Dùng `lstat()` để đọc và diễn giải toàn bộ `struct stat`, tương tự công cụ `t_stat.c` trong TLPI.

Chương trình `file_stat.c` (trong `examples/lessons/02_file_programming_on_linux/`) in ra loại file, quyền (dạng `rwxr-xr-x`), owner, kích thước, số block cấp phát, và 3 mốc thời gian.

```bash
gcc -g -O0 -Wall -Wextra -std=c99 -o file_stat file_stat.c
./file_stat testfile.txt
./file_stat /etc/passwd
ln -s testfile.txt link_to_test
./file_stat link_to_test          # theo symlink -> thấy thông tin của testfile.txt
```

**Câu hỏi kiểm tra:** Sửa chương trình để nhận thêm tùy chọn `-l` dùng `lstat()` thay vì `stat()`. Chạy lại với `link_to_test` — điểm khác biệt trong kết quả là gì? Vì sao `st_size` của một symlink lại là độ dài chuỗi đường dẫn, không phải kích thước file đích?

### Lab 3: Mini `ls -l` bằng opendir()/readdir()/lstat()

**Mục tiêu:** Kết hợp Phần 4 (permission string) và Phần 5 (duyệt thư mục) thành một công cụ hoàn chỉnh.

Chương trình `list_dir.c` liệt kê mọi entry trong một thư mục, với mỗi dòng gồm: chuỗi quyền (`rwxr-xr-x`), số hard link, kích thước, và tên file — tương tự `ls -l` (rút gọn, không có owner/group name, không sắp xếp).

```bash
gcc -g -O0 -Wall -Wextra -std=c99 -o list_dir list_dir.c
./list_dir .
./list_dir /etc
```

**Câu hỏi kiểm tra:**
1. Tại sao chương trình dùng `lstat()` chứ không phải `stat()` khi lấy thông tin từng entry? Nếu đổi sang `stat()`, một symlink hỏng (dangling) trong thư mục sẽ gây ra hiện tượng gì?
2. Thứ tự các dòng in ra có giống hệt lệnh `ls .` không? Giải thích dựa vào Phần 5.3.

---

## Tóm tắt

| Chủ đề | Điểm cốt lõi |
|--------|--------------|
| Universal I/O Model | 4 system call `open/read/write/close` áp dụng cho mọi loại file — nhờ file descriptor là lớp trừu tượng chung |
| File offset & lseek | Kernel giữ offset per open-file-description; `lseek` chỉ đổi con trỏ, không đụng đĩa; ghi vượt cuối tạo file hole |
| Atomicity | `O_EXCL` và `O_APPEND` biến chuỗi thao tác nhiều bước thành 1 bước không thể bị chen ngang — tránh race condition |
| fd table / open file description / i-node | 3 tầng dữ liệu kernel khác nhau; `dup()`/`fork()` chia sẻ offset, `open()` 2 lần thì không |
| Buffering | Kernel buffer cache (giữa read/write và đĩa) + stdio buffer (user-space); `fsync`/`O_SYNC` đánh đổi an toàn lấy tốc độ |
| File attributes | `stat`/`lstat`/`fstat` đọc i-node; permission check dừng ở luật đầu tiên khớp (owner → group → other) |
| umask | Quyền thật = mode AND NOT umask — lý do file mới luôn `644` chứ không phải `666` |
| Hard link vs symlink | Hard link trỏ i-node (cùng file system, không link được thư mục); symlink trỏ tên (khác file system được, có thể dangling) |
| Directory API | Thư mục không `read()` được trực tiếp — phải qua `opendir/readdir/closedir`; thứ tự trả về không sắp xếp |

---

**©FPT SOFTWARE - Corporate Training Center - Internal Use**
