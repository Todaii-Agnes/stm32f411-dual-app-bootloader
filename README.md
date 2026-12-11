# STM32F411 dual-app bootloader

Demo chọn một trong hai firmware trên STM32F411VETx bằng nút PA0 khi khởi động.

| Project | Địa chỉ Flash | Kích thước | Vai trò |
| --- | --- | --- | --- |
| `Bootloader` | `0x08000000` | 16 KiB | Đọc PA0 và chọn ứng dụng |
| `App1` | `0x08004000` | 16 KiB | PA0 mức cao, nháy LED đỏ |
| `App2` | `0x08008000` | 16 KiB | PA0 mức thấp, nháy LED xanh |

## Build và chạy thử

1. Import ba project vào STM32CubeIDE bằng **Existing Projects into Workspace**.
2. Build từng project với linker script `STM32F411VETX_FLASH.ld` của project đó.
3. Dùng STM32CubeProgrammer với ST-LINK để nạp ba file ELF theo địa chỉ đã link. Khi nạp từng file, tránh chế độ xóa toàn bộ Flash để giữ các firmware đã nạp.
4. Đặt mức PA0 theo ứng dụng cần chọn rồi reset board.

Bootloader hiện gọi trực tiếp `Reset_Handler` của ứng dụng. Việc thiết lập MSP và VTOR khi chuyển ứng dụng còn thiếu. Bản này chưa được kiểm tra bằng cách build lại và chạy trên board.

`examples/` chứa ghi chú mã rời cho Flash, GPIO, UART và watchdog. Các file này nằm ngoài cấu hình build của ba project. Điều khoản cho CMSIS và HAL nằm trong các file `LICENSE.txt` tương ứng dưới `Drivers/`.
