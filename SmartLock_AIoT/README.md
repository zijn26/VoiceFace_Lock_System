# HỆ THỐNG KHÓA THÔNG MINH AIOT ĐA PHƯƠNG THỨC

Dự án xây dựng hệ thống khóa cửa thông minh sử dụng ESP32-S3-CAM với wake-word detection và face recognition hoạt động hoàn toàn offline.

## 📋 Tính năng

- ✅ Wake-word detection ("Hey Boo")
- ✅ Nhận diện khuôn mặt offline
- ✅ Quản lý năng lượng thông minh (Deep Sleep)
- ✅ Hiển thị nhiệt độ/độ ẩm
- ✅ Live stream camera
- ✅ Điều khiển khóa cửa qua Relay
- ✅ Bảo vệ chống xâm nhập (Cooldown sau 3 lần sai)

## 🔧 Phần cứng

### Vi điều khiển
- **ESP32-S3-WROOM-1-Cam** (N16R8: 16MB Flash, 8MB PSRAM)

### Camera
- **OV2640** (tích hợp sẵn trong module ESP32-CAM)

### Hiển thị
- **TFT LCD 1.54"** (ST7789, SPI)

### Âm thanh
- **INMP441** - Microphone I2S
- **MAX98357A** - DAC I2S + Loa 3W-5W

### Cảm biến
- **DHT11** - Nhiệt độ/Độ ẩm

### Điều khiển
- **Relay 1 kênh** - Điều khiển khóa cửa
- **Domino 3 chân** - VCC, GND, Signal (3.3V)

## 📚 Thư viện cần cài đặt

Mở Arduino IDE → Tools → Manage Libraries, tìm và cài:

1. **esp32-camera** (Espressif)
2. **TFT_eSPI** (Bodmer)
3. **DHT sensor library** (Adafruit)
4. **Adafruit Unified Sensor** (dependency của DHT)

### Cấu hình Board ESP32

1. File → Preferences → Additional Boards Manager URLs
2. Thêm: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
3. Tools → Board → Boards Manager → tìm "esp32" và cài đặt
4. Chọn board: **ESP32S3 Dev Module**

### Cấu hình TFT_eSPI

Sau khi cài thư viện TFT_eSPI, cần chỉnh file cấu hình:

1. Tìm thư mục thư viện: `Arduino/libraries/TFT_eSPI/`
2. Mở file `User_Setup.h`
3. Uncomment dòng: `#define ST7789_DRIVER`
4. Cấu hình pins theo mạch của bạn

## 🔌 Sơ đồ kết nối

### Camera OV2640 (tích hợp sẵn)
```
Đã tích hợp trong module ESP32-S3-CAM
```

### TFT ST7789 (SPI)
```
TFT_MOSI → GPIO 11
TFT_SCLK → GPIO 12
TFT_CS   → GPIO 10
TFT_DC   → GPIO 9
TFT_RST  → GPIO 8
TFT_BL   → GPIO 7 (backlight)
```

### DHT11
```
DHT_PIN → GPIO 4
VCC     → 3.3V
GND     → GND
```

### INMP441 (Microphone I2S)
```
BCK  → GPIO 41
WS   → GPIO 42
SD   → GPIO 2
VCC  → 3.3V
GND  → GND
```

### MAX98357A (Speaker I2S)
```
BCK  → GPIO 45
WS   → GPIO 46
DIN  → GPIO 21
VCC  → 5V
GND  → GND
```

### Relay
```
RELAY_PIN → GPIO 5
VCC       → 5V
GND       → GND
```

**Lưu ý:** Các GPIO pins có thể thay đổi tùy theo mạch của bạn. Chỉnh trong các file `.h` tương ứng.

## 🚀 Cách sử dụng

### 1. Upload code

1. Mở file `SmartLock_AIoT.ino` trong Arduino IDE
2. Chọn đúng board: **ESP32S3 Dev Module**
3. Cấu hình Partition Scheme: **Huge APP (3MB No OTA/1MB SPIFFS)**
4. Chọn đúng COM port
5. Click Upload

### 2. Kiểm tra Serial Monitor

Mở Serial Monitor (115200 baud) để xem log:

```
=================================
HỆ THỐNG KHÓA THÔNG MINH AIOT
=================================

PSRAM found: 8388608 bytes
Camera initialized successfully!
TFT display initialized
DHT11 sensor initialized
I2S Microphone initialized
I2S Speaker initialized
Relay initialized

System ready!
Current state: IDLE
```

### 3. Luồng hoạt động

#### Chế độ IDLE
- Camera ở chế độ Deep Sleep
- Màn hình hiển thị nhiệt độ/độ ẩm
- Hệ thống nghe wake-word "Hey Boo"

#### Chế độ WAKE
- Khi phát hiện "Hey Boo" → đánh thức camera
- Màn hình hiển thị live stream
- Người dùng căn chỉnh khuôn mặt

#### Chế độ AI PROCESSING
- Hệ thống sample frame mỗi 1 giây
- Chạy model nhận diện khuôn mặt
- Nếu đúng → chuyển sang ACTION
- Nếu sai → thử lại (tối đa 3 lần)

#### Chế độ ACTION
- Phát âm thanh "Pass"
- Mở khóa cửa trong 3 giây
- Tự động đóng và quay về IDLE

#### Chế độ COOLDOWN
- Kích hoạt sau 3 lần nhận diện sai
- Vô hiệu hóa mic và camera trong 15 phút
- Hiển thị đếm ngược trên màn hình

## 🤖 Tích hợp AI Models (Edge Impulse)

Hiện tại code đang sử dụng **placeholder functions** cho AI. Để tích hợp model thật:

### 1. Train Wake-word Model

1. Truy cập [Edge Impulse](https://edgeimpulse.com/)
2. Tạo project mới → chọn "Audio"
3. Thu thập dataset:
   - 100+ mẫu "Hey Boo" (nhiều giọng nói khác nhau)
   - 100+ mẫu background noise
4. Train model
5. Export → Arduino library
6. Giải nén vào `Arduino/libraries/`
7. Mở `ai_placeholder.h` và thay thế `detectWakeWord()`

### 2. Train Face Recognition Model

1. Tạo project mới → chọn "Images"
2. Thu thập dataset:
   - 200+ ảnh khuôn mặt được phép (nhiều góc độ, ánh sáng)
   - 100+ ảnh khuôn mặt khác
3. Train model với Transfer Learning (MobileNetV2)
4. Export → Arduino library
5. Giải nén vào `Arduino/libraries/`
6. Mở `ai_placeholder.h` và thay thế `recognizeFace()`

### 3. Test AI Models

Trong `ai_placeholder.h` có 2 test functions:
- `testWakeWord()` - Giả lập wake-word được phát hiện
- `testFaceRecognition()` - Giả lập khuôn mặt được nhận diện

Uncomment các dòng test trong `SmartLock_AIoT.ino` để kiểm tra luồng hoạt động.

## 📊 Cấu trúc Project

```
BTLNhung_arduino/
├── SmartLock_AIoT.ino      # File chính
├── ai_placeholder.h         # AI mock functions
├── dht_sensor.h            # DHT11 module
├── tft_display.h           # TFT display module
├── i2s_audio.h             # I2S audio module
├── relay_control.h         # Relay control module
├── Ytuong.md               # Tài liệu ý tưởng
└── README.md               # File này
```

## ⚙️ Tối ưu năng lượng

### Deep Sleep cho Camera
- Camera tự động ngủ ở chế độ IDLE
- Chỉ đánh thức khi phát hiện wake-word
- Tiết kiệm ~200mA

### CPU Clock Scaling
- Có thể giảm clock xuống 80MHz khi IDLE
- Tăng lên 240MHz khi xử lý AI

### DMA cho TFT
- Sử dụng DMA để stream video
- Giảm CPU usage xuống ~20%

## 🐛 Troubleshooting

### Camera không khởi tạo
- Kiểm tra PSRAM: `psramFound()` phải trả về true
- Thử giảm `config.frame_size` xuống `FRAMESIZE_QQVGA`
- Kiểm tra kết nối camera

### TFT không hiển thị
- Kiểm tra file `User_Setup.h` trong thư viện TFT_eSPI
- Đảm bảo đã chọn đúng driver `ST7789_DRIVER`
- Kiểm tra kết nối SPI

### I2S không hoạt động
- Đảm bảo pins BCK, WS, DATA đúng
- Kiểm tra sample rate (16000Hz)
- Test với `playBeep()` function

### Relay không kích hoạt
- Kiểm tra `RELAY_ACTIVE_HIGH` (true/false)
- Đo điện áp GPIO khi kích hoạt
- Đảm bảo relay có nguồn đủ (5V)

## 📝 TODO

- [ ] Tích hợp Edge Impulse wake-word model
- [ ] Tích hợp Edge Impulse face recognition model
- [ ] Implement FreeRTOS multitasking (Core 0 + Core 1)
- [ ] Tối ưu năng lượng (CPU scaling, DMA)
- [ ] Test thời lượng pin
- [ ] Thiết kế vỏ hộp 3D

## 📄 License

MIT License

## 👤 Tác giả

[Tên bạn]

---

**Lưu ý:** Đây là dự án giáo dục. Không sử dụng cho mục đích thương mại mà không có sự cho phép.
