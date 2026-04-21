# ⚠️ QUAN TRỌNG: GPIO PINS CONFIGURATION

## Vấn đề xung đột GPIO

ESP32-S3-CAM có camera tích hợp sẵn với pins cố định. Bạn **PHẢI** kiểm tra pinout thực tế của module ESP32-S3-CAM của bạn.

## Camera Pins (Mặc định - CẦN KIỂM TRA)

```cpp
// Pins này có thể khác tùy module ESP32-S3-CAM
#define XCLK_GPIO_NUM     10
#define SIOD_GPIO_NUM     40
#define SIOC_GPIO_NUM     39
#define Y9_GPIO_NUM       48
#define Y8_GPIO_NUM       11
#define Y7_GPIO_NUM       12
// ... (xem SmartLock_AIoT.ino)
```

## Pins còn trống để sử dụng

Sau khi camera chiếm pins, các GPIO còn lại:
- GPIO 1, 3, 4, 5, 6, 7, 8, 9, 19, 20, 21, 35, 36, 37, 41, 42, 43, 44, 45, 46

## Đề xuất kết nối

### TFT ST7789 (SPI)
```
TFT_MOSI → GPIO 35
TFT_SCLK → GPIO 36
TFT_CS   → GPIO 37
TFT_DC   → GPIO 9
TFT_RST  → GPIO 8
TFT_BL   → GPIO 7 (backlight)
```

### DHT11
```
DHT_PIN → GPIO 4
```

### INMP441 (Microphone I2S)
```
BCK  → GPIO 41
WS   → GPIO 42
SD   → GPIO 2
```

### MAX98357A (Speaker I2S)
```
BCK  → GPIO 45
WS   → GPIO 46
DIN  → GPIO 21
```

### Relay
```
RELAY_PIN → GPIO 5
```

## Cách kiểm tra pinout của bạn

1. Tìm datasheet của module ESP32-S3-CAM bạn đang dùng
2. Xác định camera pins (thường in sẵn trên board)
3. Cập nhật pins trong `SmartLock_AIoT.ino` (dòng 21-38)
4. Cập nhật pins trong các file `.h` tương ứng

## Cấu hình TFT_eSPI

Sau khi xác định pins, cần config thư viện TFT_eSPI:

1. Tìm file: `Arduino/libraries/TFT_eSPI/User_Setup.h`
2. Uncomment: `#define ST7789_DRIVER`
3. Thêm pins:
```cpp
#define TFT_MOSI 35
#define TFT_SCLK 36
#define TFT_CS   37
#define TFT_DC   9
#define TFT_RST  8
```

## Test từng module riêng

Trước khi chạy full system, test từng module:

1. **Camera only**: Comment tất cả init khác, chỉ test camera
2. **TFT only**: Test hiển thị text đơn giản
3. **I2S only**: Test playBeep()
4. **DHT only**: Test đọc nhiệt độ
5. **Relay only**: Test bật/tắt

Điều này giúp phát hiện xung đột GPIO sớm!
