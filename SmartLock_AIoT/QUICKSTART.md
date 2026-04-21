# HỆ THỐNG KHÓA THÔNG MINH AIOT - HƯỚNG DẪN NHANH

## 🚀 Bắt đầu nhanh

### Bước 1: Cài đặt thư viện Arduino

Mở Arduino IDE → Tools → Manage Libraries, tìm và cài:

1. **esp32** (Espressif) - Board support
2. **esp32-camera** (Espressif)
3. **TFT_eSPI** (Bodmer)
4. **DHT sensor library** (Adafruit)
5. **Adafruit Unified Sensor**

### Bước 2: Cấu hình Board

1. File → Preferences → Additional Boards Manager URLs:
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```

2. Tools → Board → ESP32S3 Dev Module

3. Tools → Partition Scheme → **Huge APP (3MB No OTA/1MB SPIFFS)**

4. Tools → PSRAM → **OPI PSRAM**

### Bước 3: Cấu hình TFT_eSPI

Sửa file: `Arduino/libraries/TFT_eSPI/User_Setup.h`

```cpp
#define ST7789_DRIVER
#define TFT_WIDTH  240
#define TFT_HEIGHT 240

#define TFT_MOSI 35
#define TFT_SCLK 36
#define TFT_CS   37
#define TFT_DC   9
#define TFT_RST  8
```

### Bước 4: Kết nối phần cứng

Xem file `GPIO_PINOUT.md` để biết chi tiết kết nối.

**Tóm tắt:**
- Camera: Tích hợp sẵn (GPIO 10-18, 38-40, 47-48)
- TFT: GPIO 35, 36, 37, 9, 8, 7
- DHT11: GPIO 4
- Mic: GPIO 41, 42, 2
- Speaker: GPIO 45, 46, 21
- Relay: GPIO 5

### Bước 5: Test từng module

**Test theo thứ tự:**

1. **Camera** → Upload `test_camera.ino`
   - Mở Serial Monitor (115200 baud)
   - Kiểm tra PSRAM found
   - Kiểm tra camera init OK
   - Xem frame capture thành công

2. **TFT** → Upload `test_tft.ino`
   - Xem màn hình hiển thị text
   - Xem dot nhấp nháy xanh/đỏ

3. **Speaker** → Upload `test_i2s_speaker.ino`
   - Nghe 3 beep (440Hz, 523Hz, 659Hz)
   - Nghe beep lặp lại mỗi 5 giây

### Bước 6: Upload code chính

Upload `SmartLock_AIoT.ino`

**Luồng hoạt động:**
1. Khởi động → Hiển thị IDLE (nhiệt độ/độ ẩm)
2. Sau 3 giây → Tự động trigger wake-word
3. Camera bật → Hiển thị live stream
4. Sau 1 giây → Chạy face recognition (test mode)
5. Nhận diện thành công → Mở khóa 3 giây
6. Quay về IDLE

## 🐛 Troubleshooting

### Camera không khởi tạo
```
✗ CAMERA INIT FAILED: 0x105
```
**Giải pháp:**
- Kiểm tra PSRAM enabled (Tools → PSRAM → OPI PSRAM)
- Kiểm tra camera pins đúng với board
- Kiểm tra camera module kết nối chắc chắn

### TFT không hiển thị
**Giải pháp:**
- Kiểm tra file `User_Setup.h` đã config đúng
- Kiểm tra kết nối SPI (MOSI, SCLK, CS, DC, RST)
- Thử giảm SPI speed trong User_Setup.h

### I2S không có âm thanh
**Giải pháp:**
- Kiểm tra MAX98357A có nguồn 5V
- Kiểm tra pins BCK, WS, DIN đúng
- Thử tăng volume (thay 10000 thành 20000 trong playBeep)

### Watchdog timeout
```
Task watchdog got triggered
```
**Giải pháp:**
- Đã có `delay(10)` trong loop
- Nếu vẫn lỗi, tăng lên `delay(50)`

## 📝 Chỉnh sửa test mode

Trong `ai_placeholder.h`:

```cpp
// Đổi thành false để test failed attempts → cooldown
bool testFaceRecognition() {
  Serial.println("[AI] TEST: Face recognized!");
  return true; // ← Đổi thành false
}
```

## 🎯 Tích hợp AI thực

Sau khi test xong phần cứng:

1. Train model trên [Edge Impulse](https://edgeimpulse.com/)
2. Export Arduino library
3. Thay thế functions trong `ai_placeholder.h`
4. Xem hướng dẫn chi tiết trong file đó

## 📚 Files trong project

```
BTLNhung_arduino/
├── SmartLock_AIoT.ino      # Code chính
├── ai_placeholder.h         # AI mock (thay sau)
├── dht_sensor.h            # DHT11
├── tft_display.h           # TFT ST7789
├── i2s_audio.h             # I2S audio
├── relay_control.h         # Relay
├── test_camera.ino         # Test camera
├── test_tft.ino            # Test TFT
├── test_i2s_speaker.ino    # Test speaker
├── GPIO_PINOUT.md          # Chi tiết GPIO
├── README.md               # File này
└── Ytuong.md               # Tài liệu ý tưởng
```

## ⚡ Tips

- **Test riêng lẻ trước** - Đừng upload full system ngay
- **Kiểm tra Serial Monitor** - Mọi lỗi đều có log
- **Nguồn đủ mạnh** - ESP32-S3 + Camera cần ít nhất 500mA
- **GPIO conflict** - Nếu lỗi lạ, xem lại GPIO_PINOUT.md

---

Chúc bạn thành công! 🎉
