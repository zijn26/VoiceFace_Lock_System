/*
 * I2S Audio Module
 * INMP441 (Microphone) + MAX98357A (Speaker)
 * MIC và Loa CHIA SẺ I2S_NUM_0 (không dùng cùng lúc)
 */

#ifndef I2S_AUDIO_H
#define I2S_AUDIO_H

#include <driver/i2s.h>

// ==================== I2S CONFIG ====================
// MIC và Loa CHIA SẺ I2S_NUM_0 (không dùng cùng lúc)
// IDLE: Dùng MIC
// WAKE: Dùng Loa

// I2S cho Microphone (INMP441) - Dùng khi IDLE
#define I2S_MIC_PORT      I2S_NUM_0
#define I2S_MIC_BCK       41   // GPIO 41 - MTDI (JTAG)
#define I2S_MIC_WS        42   // GPIO 42 - MTMS (JTAG)
#define I2S_MIC_DATA_IN   19   // GPIO 19 - Không dùng 43 (U0TXD) nữa để khỏi bị rác Serial

// I2S cho Speaker (MAX98357A) - Dùng khi WAKE
#define I2S_SPK_PORT      I2S_NUM_0  // CÙNG PORT với MIC
#define I2S_SPK_BCK       41   // SHARE với MIC_BCKC
#define I2S_SPK_WS        42   // SHARE với MIC_WS
#define I2S_SPK_DATA_OUT  45   // GPIO 45 - VSPI (khác với MIC)

#define SAMPLE_RATE       16000
#define SAMPLE_BITS       16
#define I2S_READ_LEN      1024  // Số samples mỗi lần đọc

// ==================== I2S FUNCTIONS ====================

void initI2SMicrophone() {
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT, // CHÌA KHÓA: Phải đọc 32-bit để tránh lỗi phần cứng ESP32-S3 kéo lệch bit
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 1024,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_MIC_BCK,
    .ws_io_num = I2S_MIC_WS,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = I2S_MIC_DATA_IN
  };

  esp_err_t err = i2s_driver_install(I2S_MIC_PORT, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    Serial.printf("I2S Microphone install failed: 0x%x\n", err);
    return;
  }

  i2s_set_pin(I2S_MIC_PORT, &pin_config);
  i2s_zero_dma_buffer(I2S_MIC_PORT);

  Serial.println("I2S Microphone initialized");
}

void initI2SSpeaker() {
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = SAMPLE_RATE,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 1024,
    .use_apll = false,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };

  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_SPK_BCK,
    .ws_io_num = I2S_SPK_WS,
    .data_out_num = I2S_SPK_DATA_OUT,
    .data_in_num = I2S_PIN_NO_CHANGE
  };

  esp_err_t err = i2s_driver_install(I2S_SPK_PORT, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    Serial.printf("I2S Speaker install failed: 0x%x\n", err);
    return;
  }

  i2s_set_pin(I2S_SPK_PORT, &pin_config);
  i2s_zero_dma_buffer(I2S_SPK_PORT);

  Serial.println("I2S Speaker initialized");
}

// Đọc audio từ microphone (Giờ I2S trả về 32-bit)
size_t readAudio(int16_t* buffer, size_t bufferSize) {
  int32_t temp_buf[bufferSize]; 
  size_t bytesRead = 0;
  i2s_read(I2S_MIC_PORT, temp_buf, bufferSize * sizeof(int32_t), &bytesRead, portMAX_DELAY);
  
  size_t samples = bytesRead / sizeof(int32_t);
  for (size_t i = 0; i < samples; i++) {
    buffer[i] = temp_buf[i] >> 10; // Dịch phải để scale về 16-bit
  }
  return samples;
}

// Phát audio qua speaker
void playAudio(int16_t* buffer, size_t bufferSize) {
  size_t bytesWritten = 0;
  i2s_write(I2S_SPK_PORT, buffer, bufferSize * sizeof(int16_t), &bytesWritten, portMAX_DELAY);
}

// Phát âm thanh beep (có thể tùy chỉnh tần số và thời gian)
void playBeep(int durationMs, int frequency = 440) {
  if (frequency <= 0) {
    delay(durationMs);
    return;
  }
  const int samplesPerCycle = SAMPLE_RATE / frequency;
  const int totalSamples = (SAMPLE_RATE * durationMs) / 1000;

  int16_t* buffer = (int16_t*)malloc(samplesPerCycle * sizeof(int16_t));
  if (!buffer) return;

  // Tạo sine wave
  for (int i = 0; i < samplesPerCycle; i++) {
    buffer[i] = (int16_t)(sin(2.0 * PI * i / samplesPerCycle) * 10000);
  }

  // Phát lặp lại
  for (int i = 0; i < totalSamples / samplesPerCycle; i++) {
    playAudio(buffer, samplesPerCycle);
  }

  free(buffer);
}

// ==================== BEEP PATTERNS ====================

// 1. Âm thanh thức dậy: "Tí Tí Tí" (3 nhịp cao dần)
void playWakeSound() {
  playBeep(80, 523); // Đô (C5)
  delay(40);
  playBeep(80, 659); // Mi (E5)
  delay(40);
  playBeep(120, 784); // Son (G5)
}

// 2. Âm thanh thành công (Mở cửa): "Tít... Tít" (Thanh thót)
void playPassSound() { 
  playBeep(100, 880); // La (A5)
  delay(50);
  playBeep(200, 1046); // Đô (C6)
}

// 3. Âm thanh thất bại (Sai mặt): "Tèn... Tèn" (Trầm, buồn)
void playFailSound() {
  playBeep(150, 300);
  delay(50);
  playBeep(300, 250);
}

// 4. Âm thanh báo động (Khóa hệ thống): Còi hụ 3 hồi
void playCooldownSound() {
  for (int i = 0; i < 3; i++) {
    playBeep(200, 1000);
    delay(50);
    playBeep(200, 700);
    delay(50);
  }
}

// ==================== I2S SWITCHING ====================
// Chuyển từ MIC sang Loa (IDLE → WAKE)
void switchToSpeaker() {
  Serial.println("Switching I2S: MIC → Speaker");
  i2s_driver_uninstall(I2S_MIC_PORT);
  delay(100);
  initI2SSpeaker();
}

// Chuyển từ Loa sang MIC (WAKE → IDLE)
void switchToMicrophone() {
  Serial.println("Switching I2S: Speaker → MIC");
  i2s_driver_uninstall(I2S_SPK_PORT);
  delay(100);
  initI2SMicrophone();
}

#endif
