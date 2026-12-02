# Hệ thống đèn giao thông hai tuyến

## 1. Giới thiệu

Dự án là firmware cho vi điều khiển STM32F103RB trên bo mạch NUCLEO-F103RB. Hệ thống điều khiển hai module đèn giao thông, nhận thao tác từ bốn nút nhấn ngoài, đọc cảm biến nhiệt độ/độ ẩm DHT20, đồng thời hiển thị thông tin trên LCD ký tự 16x2 dùng bộ mở rộng I2C PCF8574T. Nút USER trên bo mạch (PC13) dùng để khôi phục thời gian mặc định khi chỉnh giờ hoặc dừng/chạy lại hệ thống ở các chế độ còn lại.

Chương trình dùng scheduler lập lịch theo tick 10 ms. Ngắt TIM2 chỉ cập nhật scheduler; các tác vụ ứng dụng được thực thi trong vòng lặp chính.

## 2. Phần cứng và chân kết nối

| Thiết bị / tín hiệu | Chân STM32 | Cấu hình trong dự án |
| --- | --- | --- |
| Đèn tuyến 1, tín hiệu A/B | PB3 / PB5 | Ngõ ra push-pull, nhãn `TL1_A`, `TL1_B` |
| Đèn tuyến 2, tín hiệu A/B | PB4 / PB10 | Ngõ ra push-pull, nhãn `TL2_A`, `TL2_B` |
| Nút BTN1 (Arduino D7) | PA8 | Ngõ vào, kéo lên; firmware giả định nhấn mức thấp |
| Nút BTN2 (Arduino D8) | PA9 | Ngõ vào, kéo lên; firmware giả định nhấn mức thấp |
| Nút BTN3 (Arduino D9) | PC7 | Ngõ vào, kéo lên; firmware giả định nhấn mức thấp |
| Nút BTN4 (Arduino D10) | PB6 | Ngõ vào, kéo lên; firmware giả định nhấn mức thấp |
| Nút USER trên bo mạch | PC13 | Ngõ vào, kéo xuống; nhấn mức cao |
| I2C1 SCL / SDA | PB8 / PB9 | LCD dùng PCF8574T và DHT20 dùng chung bus I2C |
| LED người dùng trên bo mạch | PA5 | Có cấu hình GPIO; không dùng trong luồng vận hành hiện tại |

Các chân D7–D10 và ánh xạ PB3, PB5, PB4, PB10 theo cấu hình bo mạch. Trước khi demo, cần kiểm tra thực tế mức nhấn của các nút ngoài và màu đèn ứng với từng tổ hợp A/B. Firmware hiện ánh xạ tín hiệu A/B như sau:

| A | B | Trạng thái firmware |
| --- | --- | --- |
| 0 | 0 | Tắt |
| 0 | 1 | Vàng |
| 1 | 0 | Xanh |
| 1 | 1 | Đỏ |

Kết quả quét I2C trên phần cứng hiện tại là `0x21` cho bộ mở rộng PCF8574T của LCD và `0x38` cho DHT20. Đây là địa chỉ 7-bit; khi gọi HAL, driver dịch địa chỉ sang trái một bit. Driver LCD hiện giả định ánh xạ PCF8574T phổ biến: P0=RS, P1=RW, P2=EN, P3=đèn nền, P4–P7=D4–D7.

## 3. Cách sử dụng

### Chuyển chế độ

Nhấn nút BTN1 ngoài (D7) để chuyển lần lượt:

`Tự động → Bằng tay → Chỉnh thời gian → Tự động`

Trong chế độ **Chỉnh thời gian**, nhấn nút USER (PC13) để đặt thời gian Đỏ/Xanh/Vàng về mặc định 10/7/3 giây; giá trị được áp dụng và LCD trở về mục Đỏ. Ở chế độ **Tự động** hoặc **Bằng tay**, nhấn PC13 để đặt cả hai tuyến đỏ và tạm dừng các FSM điều khiển đèn. Nhấn PC13 lần nữa để chạy lại ở chế độ tự động; hai tuyến giữ đỏ trong 1 giây trước khi chu trình bắt đầu.

- Khi vào **Bằng tay**, hệ thống giữ pha đèn hiện tại; các pha vẫn được giới hạn ở một tuyến xanh/vàng và tuyến còn lại đỏ.
- Khi vào **Chỉnh thời gian**, cả hai tuyến được đặt đỏ để tạo trạng thái an toàn trong lúc chỉnh.
- Khi trở lại **Tự động**, hai tuyến giữ đỏ trong 1 giây rồi chu trình bắt đầu từ Tuyến 1 đỏ – Tuyến 2 xanh.

### Chế độ bằng tay

- BTN2 chuyển sang pha kế tiếp.
- BTN4 quay về pha trước.
- Bốn pha lần lượt là: Tuyến 1 đỏ/Tuyến 2 xanh; Tuyến 1 đỏ/Tuyến 2 vàng; Tuyến 1 xanh/Tuyến 2 đỏ; Tuyến 1 vàng/Tuyến 2 đỏ.

### Chế độ chỉnh thời gian

- BTN2 chọn lần lượt thời gian Đỏ, Xanh, Vàng. Giữ BTN2 để lưu các giá trị đang chỉnh.
- BTN4 tăng thời gian đang chọn; BTN3 giảm thời gian.
- LCD hiển thị bản nháp; các giá trị đang chạy chỉ được cập nhật sau khi giữ BTN2 xác nhận. Rời chế độ chỉnh trước khi lưu sẽ bỏ bản nháp.
- Firmware giữ quan hệ `thời gian đỏ = thời gian xanh + thời gian vàng`.
- Mỗi khoảng thời gian tối thiểu là 1 giây; thời gian đỏ tối đa là 99 giây. Khi chỉnh Đỏ, thời gian Xanh thay đổi cùng chiều; khi chỉnh Xanh hoặc Vàng, thời gian Đỏ thay đổi theo để giữ quan hệ trên.

### LCD và cảm biến

Trong AUTO, LCD hiển thị đồng thời trạng thái pha và thời gian còn lại/tổng thời gian pha ở dòng trên; dòng dưới hiển thị nhiệt độ và độ ẩm. DHT20 bắt đầu phép đo định kỳ khoảng 2 giây một lần; kết quả được đọc sau khoảng 100 ms. Nếu cảm biến không khởi tạo được hoặc phép đo lỗi, dòng dưới hiển thị trạng thái tương ứng. Trong MANUAL và TUNING, LCD hiển thị nội dung thao tác của chế độ hiện tại.

## 4. Cấu trúc mã nguồn

| Tệp | Nhiệm vụ |
| --- | --- |
| `Core/Src/main.c` | Khởi tạo HAL, clock, GPIO, I2C, TIM2; gọi `app_init()` và chạy vòng lặp dispatch |
| `Core/Src/scheduler.c` | Thêm/xóa task, cập nhật tick trong ngắt và chạy task trong main loop |
| `Core/Src/software_timer.c` | Bộ định thời phần mềm, cập nhật theo tick 10 ms |
| `Core/Src/button.c` | Đọc nút, chống dội và tạo cờ nhấn |
| `Core/Src/traffic_light.c` | Ánh xạ trạng thái đèn sang các chân GPIO |
| `Core/Src/dht20.c` | Giao tiếp I2C, kiểm tra CRC và đổi dữ liệu DHT20 sang nhiệt độ/độ ẩm |
| `Core/Src/lcd.c` | Gửi lệnh LCD 16x2 qua bộ mở rộng PCF8574T trên I2C |
| `Core/Src/fsm_automatic.c` | Chu trình đèn tự động theo thời gian cài đặt |
| `Core/Src/fsm_manual.c` | Điều khiển chuyển pha bằng BTN2/BTN4 |
| `Core/Src/fsm_tuning.c` | Chọn và điều chỉnh thời gian Đỏ/Xanh/Vàng |
| `Core/Src/app.c` | Khởi tạo ứng dụng, đăng ký task, xử lý đổi chế độ và cập nhật LCD/cảm biến |
| `Core/Src/global.c`, `Core/Inc/global.h` | Trạng thái dùng chung và thời gian đèn |
| `Core/Inc/` | Khai báo giao diện các module |
| `Drivers/` | Thư viện HAL STM32F1 và CMSIS |
| `Traffic_Light_System.ioc` | Cấu hình CubeMX: chân, I2C1, TIM2, clock và chế độ debug |

## 5. Scheduler và thời gian

- Clock hệ thống dùng HSI 8 MHz.
- TIM2 có prescaler 7999 và chu kỳ đếm 10 (ARR=9), tạo ngắt mỗi 10 ms: `(7999 + 1) × (9 + 1) / 8.000.000 = 0,01 s`.
- Trong callback TIM2, `SCH_Update()` chỉ cập nhật task đầu danh sách delay tương đối, nên thời gian xử lý mỗi tick là O(1).
- `SCH_Dispatch_Tasks()` được gọi liên tục trong `while(1)` để chạy task đến hạn. Task có `PERIOD = 0` là one-shot và không được lập lịch lại.
- Bộ định thời phần mềm dùng đơn vị mili giây và được cập nhật bởi task chu kỳ 10 ms.

## 6. Mở, build và nạp chương trình

1. Mở STM32CubeIDE, chọn **File → Import → Existing Projects into Workspace**.
2. Chọn thư mục gốc chứa `Traffic_Light_System.ioc`, rồi hoàn tất import.
3. Kiểm tra project đang chọn cấu hình **Debug** và target là **NUCLEO-F103RB / STM32F103RB**.
4. Kết nối bo mạch qua cổng USB ST-LINK.
5. Chọn **Project → Build Project**. Nếu build thành công, chọn **Run** để chạy hoặc **Debug** (F11) để nạp và gỡ lỗi; trong phiên Debug, nhấn **Resume** để firmware chạy liên tục.
6. Trong CubeMX, giữ **SYS → Debug = Serial Wire** để dành chân SWD cho ST-LINK.

## 7. Kiểm tra trước khi demo

- Xác nhận cả hai module đèn hiển thị đúng bốn tổ hợp A/B theo bảng ở mục 2.
- Xác nhận BTN1–BTN4 là active-low và nút USER PC13 là active-high trên đúng phần cứng đang dùng.
- Quét I2C xác nhận DHT20 và hai địa chỉ điều khiển LCD.
- Thử cả ba chế độ, chuyển chế độ khi đèn đang xanh/vàng, kiểm tra giới hạn thời gian và chạy liên tục để phát hiện treo hoặc sai chu kỳ.
- Nếu kết quả thực tế khác các giả định trên, cập nhật cấu hình chân, mức nhấn hoặc địa chỉ I2C rồi build/nạp lại.

## 8. Xử lý lỗi thường gặp

| Hiện tượng | Việc cần kiểm tra |
| --- | --- |
| Nút không phản hồi hoặc tự kích hoạt | Kiểm tra chân, mức logic khi nhấn, điện trở kéo và bảng chỉ số nút trong `button.c` |
| Màu đèn sai | Đo/quan sát bốn tổ hợp A/B, sau đó sửa ánh xạ trong `traffic_light.c` |
| LCD không hiển thị | Kiểm tra nguồn, dây PB8/PB9, quét I2C và địa chỉ 7-bit trong `lcd.c` |
| DHT20 báo lỗi | Kiểm tra kết nối I2C, địa chỉ `0x38`, trạng thái cảm biến và dữ liệu CRC |
| Task chạy sai chu kỳ | Kiểm tra clock 8 MHz, PSC/ARR của TIM2, bật ngắt TIM2 và lời gọi `HAL_TIM_Base_Start_IT()` |
| Không nạp được sau khi đổi cấu hình | Kiểm tra đúng target NUCLEO-F103RB và `SYS → Debug = Serial Wire` |
