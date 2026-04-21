# CẤU HÌNH GPIO CUỐI CÙNG - ESP32-S3-CAM

## 📋 Bảng GPIO đã sử dụng:

| Module | GPIO | Ghi chú |
|--------|------|---------|
| **Camera** | 4,5,6,7,8,9,10,11,12,13,15,16,17,18 | Cố định, không đổi |
| **TFT** | 21,47,14,1,2 | MOSI,SCLK,CS,DC,RST |
| **DHT11** | 3 | Nhiệt độ/độ ẩm |
| **MIC** | 41,42,40 | BCK,WS,DATA (I2S_NUM_0) |
| **Loa** | 41,42,45 | BCK,WS,DATA (I2S_NUM_0, share với MIC) |
| **Relay** | 19 | Điều khiển khóa |

## 🔌 Kết nối phần cứng:

### TFT ST7789:
```
TFT MOSI → GPIO 21
TFT SCLK → GPIO 47
TFT CS   → GPIO 14
TFT DC   → GPIO 1
TFT RST  → GPIO 2
TFT VCC  → 3.3V
TFT GND  → GND
TFT BL   → 3.3V (hoặc VCC, luôn sáng)
```

### DHT11:
```
DHT DATA → GPIO 3
DHT VCC  → 3.3V
DHT GND  → GND
```

### INMP441 (Microphone):
```
MIC BCK  → GPIO 41
MIC WS   → GPIO 42
MIC SD   → GPIO 40
MIC VCC  → 3.3V
MIC GND  → GND
```

### MAX98357A (Speaker):
```
SPK BCK  → GPIO 41 (SHARE với MIC)
SPK WS   → GPIO 42 (SHARE với MIC)
SPK DIN  → GPIO 45
SPK VCC  → 5V
SPK GND  → GND
```

### Relay:
```
RELAY IN → GPIO 19
RELAY VCC → 5V
RELAY GND → GND
```

## 🔄 Chiến lược chia sẻ I2S:

**IDLE mode:**
- MIC hoạt động (I2S_NUM_0)
- Loa tắt

**WAKE mode:**
- MIC tắt
- Loa hoạt động (I2S_NUM_0)

Code tự động switch giữa MIC và Loa khi chuyển state.

## ✅ Đã sửa:

1. ✅ User_Setup.h → Pins mới (21,47,14,1,2)
2. ✅ i2s_audio.h → MIC/Loa share I2S_NUM_0
3. ✅ dht_sensor.h → GPIO 3
4. ✅ relay_control.h → GPIO 19
5. ✅ SmartLock_AIoT.ino → Thêm switchToSpeaker/switchToMicrophone

## 🚀 Bước tiếp theo:

1. **Cắm lại dây** theo bảng trên
2. **Restart Arduino IDE**
3. **Upload SmartLock_AIoT.ino**
4. **Xem Serial Monitor** (115200 baud)

Nếu TFT vẫn lỗi, test riêng với `test_tft.ino` trước!
