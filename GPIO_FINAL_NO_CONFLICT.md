# GPIO CONFIGURATION - FINAL (KHÔNG XUNG ĐỘT)

## ⚠️ Camera Pins (CỐ ĐỊNH):
```
GPIO 4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,38,39,40,47,48
```

## ✅ GPIO Pins đã sử dụng (KHÔNG xung đột):

| Module | GPIO | Chức năng |
|--------|------|-----------|
| **TFT** | 21 | MOSI |
| **TFT** | 20 | SCLK |
| **TFT** | 19 | CS |
| **TFT** | 1 | DC |
| **TFT** | 2 | RST |
| **DHT11** | 3 | DATA |
| **MIC** | 41 | BCK |
| **MIC** | 42 | WS |
| **MIC** | 43 | DATA_IN |
| **Loa** | 41 | BCK (share) |
| **Loa** | 42 | WS (share) |
| **Loa** | 45 | DATA_OUT |
| **Relay** | 44 | IN |

## 🔌 Kết nối phần cứng CUỐI CÙNG:

### TFT ST7789:
```
TFT MOSI → GPIO 21
TFT SCLK → GPIO 20
TFT CS   → GPIO 19
TFT DC   → GPIO 1
TFT RST  → GPIO 2
TFT VCC  → 3.3V
TFT GND  → GND
TFT BL   → 3.3V (luôn sáng)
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
MIC SD   → GPIO 43
MIC VCC  → 3.3V
MIC GND  → GND
```

### MAX98357A (Speaker):
```
SPK BCK  → GPIO 41 (share với MIC)
SPK WS   → GPIO 42 (share với MIC)
SPK DIN  → GPIO 45
SPK VCC  → 5V
SPK GND  → GND
```

### Relay:
```
RELAY IN → GPIO 44
RELAY VCC → 5V
RELAY GND → GND
```

## ✅ Đã kiểm tra:
- ✅ Không xung đột với Camera
- ✅ Không xung đột với PSRAM (35,36,37)
- ✅ Không xung đột giữa các module
- ✅ MIC và Loa share I2S_NUM_0 đúng cách

## 🚀 Upload ngay!
