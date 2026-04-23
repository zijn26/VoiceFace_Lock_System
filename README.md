# 🔐 Smart Lock AIoT - Hệ Thống Khóa Thông Minh Đa Phương Thức

<div align="center">

![ESP32-S3](https://img.shields.io/badge/ESP32--S3-CAM-blue)
![Platform](https://img.shields.io/badge/Platform-Arduino-green)
![AI](https://img.shields.io/badge/AI-Edge%20Impulse-orange)
![License](https://img.shields.io/badge/License-MIT-yellow)

**Khóa cửa thông minh tích hợp nhận diện khuôn mặt và điều khiển bằng giọng nói**

</div>

---

## 📖 Giới Thiệu Dự Án

**Smart Lock AIoT** là một hệ thống khóa cửa thông minh được xây dựng trên nền tảng **ESP32-S3-CAM**, tích hợp công nghệ **Edge AI** để nhận diện khuôn mặt và wake word detection. Dự án áp dụng các kỹ thuật Machine Learning trên thiết bị nhúng (TinyML), cho phép inference trực tiếp trên MCU mà không cần kết nối cloud.

### 🎯 Mục Tiêu Dự Án

- Xây dựng hệ thống khóa cửa tự động với khả năng nhận diện khuôn mặt
- Tích hợp điều khiển bằng giọng nói (Wake Word Detection)
- Triển khai AI inference on-device với độ trễ thấp
- Tối ưu hóa model cho vi điều khiển có tài nguyên hạn chế

---

## 🤖 AI/ML Implementation

Dự án sử dụng **Edge Impulse** platform để train và deploy 2 model AI:

### 1. Face Recognition Model

Mô hình phân loại khuôn mặt sử dụng **Convolutional Neural Network (CNN)** được tối ưu hóa cho vi điều khiển.

#### Dataset
| Thông số | Giá trị |
|----------|---------|
| Tổng số mẫu | 169 images |
| Train/Test Split | 78% / 22% |
| Training samples | 131 |
| Test samples | 38 |
| Classes | 2 (hung, unknown) |

#### Preprocessing Pipeline
```
Input Image → Resize (96x96) → Grayscale → Normalize → CNN
```

| Parameter | Value |
|-----------|-------|
| Input size | 96 × 96 pixels |
| Color depth | Grayscale (1 channel) |
| Resize mode | Fit shortest axis |

#### Model Architecture
```
┌─────────────────────────────────────────────────────┐
│ Input Layer: 9,216 features (96×96×1)              │
├─────────────────────────────────────────────────────┤
│ Conv2D + Pool: 16 filters, kernel 3×3              │
├─────────────────────────────────────────────────────┤
│ Conv2D + Pool: 32 filters, kernel 3×3              │
├─────────────────────────────────────────────────────┤
│ Flatten                                             │
├─────────────────────────────────────────────────────┤
│ Dropout: 0.25                                       │
├─────────────────────────────────────────────────────┤
│ Output Layer: 2 classes (hung, unknown)            │
└─────────────────────────────────────────────────────┘
```

#### Training Configuration
| Parameter | Value |
|-----------|-------|
| Epochs | 10 |
| Learning rate | 0.0005 |
| Batch size | 32 |
| Validation split | 20% |
| Quantization | int8 (8-bit) |

#### Performance
| Metric | Value |
|--------|-------|
| Validation Accuracy | **92.6%** |
| Loss | 0.43 |
| F1 Score (hung) | 0.92 |
| F1 Score (unknown) | 0.93 |
| Inference Time | **15 ms** |
| Peak RAM | 4 KB |

---

### 2. Wake Word Detection Model

Mô hình nhận diện từ khóa "Hey Boo" sử dụng **Mel-filterbank Energy (MFE)** features kết hợp với **1D Convolutional Network**.

#### Dataset
| Thông số | Giá trị |
|----------|---------|
| Tổng thời lượng | 7 phút 13 giây |
| Train/Test Split | 79% / 21% |
| Training samples | 340 |
| Test samples | 93 |
| Classes | 3 (hey_boo, noise, unknown) |

#### Feature Extraction (MFE)
```
Audio (16kHz) → Framing → FFT → Mel Filterbank → Log Energy → CNN
```

| Parameter | Value |
|-----------|-------|
| Sample rate | 16000 Hz |
| Window size | 1000 ms |
| Window stride | 500 ms |
| Frame length | 0.025 s |
| Frame stride | 0.02 s |
| Number of filters | 40 |
| FFT length | 512 |
| Frequency range | 100 - 6000 Hz |

#### Model Architecture
```
┌─────────────────────────────────────────────────────┐
│ Input Layer: 1,960 features (MFE output)           │
├─────────────────────────────────────────────────────┤
│ Reshape: 40 columns                                 │
├─────────────────────────────────────────────────────┤
│ Conv1D + Pool: 8 filters, kernel 3                 │
├─────────────────────────────────────────────────────┤
│ Dropout: 0.25                                       │
├─────────────────────────────────────────────────────┤
│ Conv1D + Pool: 16 filters, kernel 3                │
├─────────────────────────────────────────────────────┤
│ Dropout: 0.25                                       │
├─────────────────────────────────────────────────────┤
│ Flatten                                             │
├─────────────────────────────────────────────────────┤
│ Output Layer: 3 classes (hey_boo, noise, unknown)  │
└─────────────────────────────────────────────────────┘
```

#### Training Configuration
| Parameter | Value |
|-----------|-------|
| Epochs | 150 |
| Learning rate | 0.005 |
| Batch size | 16 |
| Validation split | 20% |
| Data Augmentation | Add noise, Mask time bands |
| Quantization | int8 (8-bit) |

#### Performance
| Metric | Value |
|--------|-------|
| Validation Accuracy | **97.1%** |
| Loss | 0.10 |
| F1 Score (hey_boo) | **1.00** |
| F1 Score (noise) | 0.97 |
| F1 Score (unknown) | 0.97 |
| Inference Time | **325 ms** |
| Peak RAM | 15 KB |

---

### AI Pipeline Overview

```
┌──────────────────────────────────────────────────────────────────┐
│                    SMART LOCK AI PIPELINE                        │
├──────────────────────────────────────────────────────────────────┤
│                                                                  │
│  ┌─────────────┐                                                │
│  │   IDLE      │  Wake Word Detection (Continuous)              │
│  │   MODE      │  ────────────────────────────────              │
│  │             │  Audio → MFE → Conv1D → "Hey Boo"?             │
│  │  Mic: ON    │  Inference: 325ms | RAM: 15KB                  │
│  │  Cam: OFF   │                                                │
│  └──────┬──────┘                                                │
│         │ "Hey Boo" detected                                    │
│         ▼                                                        │
│  ┌─────────────┐                                                │
│  │   WAKE      │  Face Recognition (On-demand)                  │
│  │   MODE      │  ────────────────────────────                  │
│  │             │  Image → Resize → CNN → "hung"?                │
│  │  Mic: OFF   │  Inference: 15ms | RAM: 4KB                    │
│  │  Cam: ON    │                                                │
│  └──────┬──────┘                                                │
│         │                                                        │
│    ┌────┴────┐                                                  │
│    │         │                                                  │
│    ▼         ▼                                                  │
│  Access   Denied (3x → Cooldown 15 min)                        │
│  Granted                                                        │
│                                                                  │
└──────────────────────────────────────────────────────────────────┘
```

---

## 🛠 Phần Cứng

### Board Chính
| Component | Model | Ghi chú |
|-----------|-------|---------|
| MCU | **ESP32-S3-WROOM-1-CAM (N16R8)** | 16MB Flash, 8MB PSRAM |
| Camera | **OV2640** | 2MP, JPEG support |

### Module Kết Nối

| Module | Model | Chức năng |
|--------|-------|-----------|
| Microphone | **INMP441** | I2S MEMS Microphone |
| Speaker | **MAX98357A** | I2S Class D Amplifier |
| Display | **ST7789 1.54" TFT** | 240×240 pixels |
| Sensor | **DHT11** | Temperature/Humidity |
| Relay | **5V Relay Module** | Door Lock Control |

---

## ✨ Tính Năng

### 🔹 Nhận Diện Khuôn Mặt
- Inference trực tiếp trên MCU (không cần cloud)
- Thời gian xử lý: **15ms** cho mỗi frame
- Độ chính xác: **92.6%**
- Hỗ trợ mở rộng đăng ký nhiều người dùng

### 🔹 Wake Word Detection
- Kích hoạt bằng giọng nói: **"Hey Boo"**
- Hoạt động liên tục ở chế độ nền
- Độ chính xác: **97.1%**
- F1 Score cho wake word: **1.00**

### 🔹 Giao Diện Người Dùng
- Màn hình TFT hiển thị live stream camera
- Hiển thị nhiệt độ, độ ẩm môi trường
- Thông báo trạng thái trực quan

### 🔹 Bảo Mật
- **3 lần thử sai → Khóa 15 phút**
- Cảnh báo âm thanh khi truy cập trái phép

---

## 📊 Kết Quả & Thử Thách

### Hiệu Suất Tổng Quan

| Metric | Face Recognition | Wake Word |
|--------|------------------|-----------|
| Accuracy | 92.6% | 97.1% |
| Inference Time | 15 ms | 325 ms |
| RAM Usage | 4 KB | 15 KB |
| Model Size | ~50 KB | ~30 KB |

### Thử Thách Kỹ Thuật

| Vấn đề | Giải pháp |
|--------|-----------|
| GPIO conflict giữa Camera và các module | Thiết kế lại pinout, sử dụng GPIO an toàn |
| MIC và Speaker share I2S | Switch driver khi chuyển state |
| JPEG decode chậm | Sử dụng PSRAM + fmt2rgb888 |
| Wake word nhạy với noise | Data augmentation + threshold tuning |
| Model size quá lớn | Quantization int8, giảm filters |

---

## 🔮 Phát Triển Tiếp Theo

- [ ] Mở rộng dataset Face Recognition (thêm người dùng)
- [ ] Tích hợp Face Detection trước Recognition
- [ ] Thêm Anti-spoofing (phát hiện ảnh giả mạo)
- [ ] Kết nối WiFi/MQTT cho remote monitoring
- [ ] Low power mode với Deep Sleep

---

## 🤝 Đóng Góp

Mọi đóng góp đều được chào đón! Vui lòng:

1. Fork repository
2. Tạo feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to branch (`git push origin feature/AmazingFeature`)
5. Mở Pull Request

---
</div>
