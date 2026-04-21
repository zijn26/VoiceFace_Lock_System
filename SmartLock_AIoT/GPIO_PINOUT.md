# ESP32-S3-CAM GPIO PINOUT & CONFIGURATION
# Board: Freenove ESP32-S3-WROOM-1-CAM (N16R8)

## 📌 Camera Pins (CỐ ĐỊNH - KHÔNG THAY ĐỔI)

Pinout thực tế của **Freenove ESP32-S3-CAM** (khác AI-Thinker!):

```
Camera OV2640 – Freenove:
├─ XCLK  → GPIO 15  (CAM_XCLK)
├─ SIOD  → GPIO 4   (CAM_SIOD – I2C SDA)
├─ SIOC  → GPIO 5   (CAM_SIOC – I2C SCL)
├─ Y9    → GPIO 16  (CAM_Y9 – MSB)
├─ Y8    → GPIO 17  (CAM_Y8)
├─ Y7    → GPIO 18  (CAM_Y7)
├─ Y6    → GPIO 12  (CAM_Y6)
├─ Y5    → GPIO 10  (CAM_Y5)
├─ Y4    → GPIO 8   (CAM_Y4)
├─ Y3    → GPIO 9   (CAM_Y3)
├─ Y2    → GPIO 11  (CAM_Y2 – LSB)
├─ VSYNC → GPIO 6   (CAM_VSYNC)
├─ HREF  → GPIO 7   (CAM_HREF)
└─ PCLK  → GPIO 13  (CAM_PCLK)
```

**⚠️ QUAN TRỌNG:** Pins này là CỐ ĐỊNH trên board Freenove. KHÔNG thể thay đổi!

---

## 🔌 KẾT NỐI THỰC TẾ (đã cắm)

### TFT ST7789 1.54" (SPI) - Updated: Safe Pins
```
TFT_MOSI → GPIO 21  (Sạch 100%)
TFT_SCLK → GPIO 14  (Sạch 100%)
TFT_CS   → GPIO 1   (Sạch 100%)
TFT_DC   → GPIO 2   (Sạch 100%)
TFT_RST  → GPIO 46  (Sạch 100%)
BL       → 3.3V     (luôn bật)
```
⚠️ **Tuyệt đối tránh GPIO 19, 20 (chập USB) và 47, 48 (kênh 1.8V của Flash OPI).**

### DHT11 (Nhiệt độ/Độ ẩm)
```
DATA → GPIO 3  (JTAG_EN – an toàn khi không debug JTAG)
VCC  → 3.3V
GND  → GND
```

### INMP441 (Microphone I2S) – Dùng khi STATE_IDLE
```
BCK  → GPIO 41  (JTAG MTDI – an toàn khi không debug)
WS   → GPIO 42  (JTAG MTMS – an toàn khi không debug)
SD   → GPIO 43  (U0TXD – ⚠️ xem ghi chú bên dưới)
VCC  → 3.3V
GND  → GND
```

### MAX98357A (Speaker I2S) – Dùng khi STATE_WAKE/ACTION
```
BCK  → GPIO 41  (share với MIC – không dùng cùng lúc)
WS   → GPIO 42  (share với MIC – không dùng cùng lúc)
DIN  → GPIO 45  (Strapping VSPI – an toàn sau boot)
VCC  → 5V
GND  → GND
```

### Relay (Khóa cửa)
```
IN   → GPIO 44  (U0RXD – ⚠️ xem ghi chú bên dưới)
VCC  → 5V
GND  → GND
```

---

## 📋 BẢNG TỔNG HỢP

| Module | GPIO Pins | Ghi chú |
|--------|-----------|---------|
| Camera OV2640 | 4,5,6,7,8,9,10,11,12,13,15,16,17,18 | CỐ ĐỊNH, Freenove |
| TFT ST7789 | 21,14,1,2,46 | SPI, Sạch 100%, an toàn nhất |
| DHT11 | 3 | 1-Wire |
| Mic INMP441 | 41,42,19 | I2S RX (STATE_IDLE) - Đã giời ra 19 để nhả cổng Serial |
| Speaker MAX98357A | 41,42,45 | I2S TX (STATE_WAKE+) |
| Relay | 44 | Digital Out |

---

## ⚠️ Ghi chú quan trọng

### ⚠️ Chú ý về dây USB (Serial Log)
- Tuyệt đối **KHÔNG** cắm bất cứ module nào vào **GPIO 43** và **GPIO 44**. Đây là 2 chân truyền dữ liệu (Text) qua cổng USB máy tính.
- Cắm vào 2 chân này sẽ làm màn hình Serial hiện toàn chữ rác hoặc đơ cứng mạch nạp. (Microphone và Relay đã được quy hoạch dời sang 19, 20).

### 💾 Chân Thẻ Nhớ SD (DỰ PHÒNG)
- **GPIO 38, 39, 40** là 3 chân được hàn cứng với khe cắm thẻ MicroSD ở mặt sau.
- Bên cạnh đó, 39 và 40 cũng là cổng **JTAG (MTCK, MTDO)**.
- **Nếu sau này hết chân:** Có thể tái sử dụng chúng cho thiết bị khác BẰNG CÁCH dùng lệnh `gpio_reset_pin(39)` để tước quyền JTAG lúc khởi động và ĐẢM BẢO không cắm thẻ nhớ. Nhưng tránh làm nếu không thực sự cần thiết.

## ⚙️ CẤU HÌNH TFT_eSPI (CHUẨN XÁC)

Sau khi fix toàn bộ các lỗi liên quan đến SPI và JTAG trên Board Freenove S3, cấu hình file `Arduino/libraries/TFT_eSPI/User_Setup.h` BẮT BUỘC như sau. Hãy vứt toàn bộ code cũ và thế bằng khối lệnh này:

```cpp
#define ST7789_DRIVER      // Kích hoạt chip ST7789
#define TFT_WIDTH  240     // Rộng 240
#define TFT_HEIGHT 240     // Cao 240

// --- BỘ GIẢI CỨU LỖI STOREPROHIBITED TRÊN ESP32-S3 CORE 3.X ---
#define USE_HSPI_PORT      // Bắt buộc: Ép dùng SPI số 3 vì SPI số 2 bị luồng Camera khóa
#define TFT_MISO 0         // Chân rác (Cực kỳ quan trọng: Core 3.X không cho phep báo -1)

// --- CHÂN TÍN HIỆU SẠCH (TRÁNH SD Card, JTAG, USB) ---
#define TFT_MOSI 21        // Sạch 100%
#define TFT_SCLK 14        // Sạch 100% 
#define TFT_CS   1         // Sạch 100%
#define TFT_DC   2         // Sạch 100%
#define TFT_RST  -1        // Nối dây RST cứng vào nguồn 3.3V hoặc EN để bỏ trống chân GPIO 46

// Các cấu hình phụ trợ
#define TFT_BACKLIGHT_ON HIGH
#define LOAD_GLCD
#define LOAD_FONT2
#define SPI_FREQUENCY  40000000 // Chạy ở mức 40Mhz
```

## 🧪 THỨ TỰ TEST

1. **Test Camera** (`test_camera.ino`)
   - Kiểm tra PSRAM
   - Kiểm tra camera init
   - Capture frame test

2. **Test TFT** (`test_tft.ino`)
   - Kiểm tra hiển thị màu
   - Kiểm tra text rendering
   - Kiểm tra animation

3. **Test I2S Speaker** (`test_i2s_speaker.ino`)
   - Kiểm tra I2S init
   - Phát 3 beep test
   - Kiểm tra âm thanh

4. **Test Full System** (`SmartLock_AIoT.ino`)
   - Tất cả modules cùng lúc
   - State machine
   - Auto-trigger test

## 🔍 XÁC NHẬN PINOUT CỦA BOARD BẠN

**Cách 1:** Kiểm tra schematic
- Tìm file schematic của board ESP32-S3-CAM bạn mua
- Xác nhận camera pins

**Cách 2:** Kiểm tra silkscreen
- Nhìn vào board, thường có in GPIO numbers
- So sánh với pinout trên

**Cách 3:** Test thử
- Upload `test_camera.ino`
- Nếu camera hoạt động → pins đúng
- Nếu fail → cần điều chỉnh pins

## 📚 Sources

- [ESP32 Camera GitHub](https://github.com/espressif/esp32-camera)
- ESP32-S3 Technical Reference Manual
- Common ESP32-S3-CAM module pinouts

---

**Lưu ý:** Pinout này dựa trên các module ESP32-S3-CAM phổ biến. Nếu board của bạn khác, hãy kiểm tra schematic!
