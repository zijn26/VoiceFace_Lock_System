/*
 * TFT Display Module (ST7789 1.54")
 * Hiển thị UI cho các chế độ khác nhau
 */

#ifndef TFT_DISPLAY_H
#define TFT_DISPLAY_H

#include <TFT_eSPI.h>
#include <SPI.h>

// ==================== TFT CONFIG ====================
TFT_eSPI tft = TFT_eSPI();

// Màu sắc
#define COLOR_BG       0x0000  // Đen
#define COLOR_TEXT     0xFFFF  // Trắng
#define COLOR_TEMP     0xF800  // Đỏ
#define COLOR_HUMID    0x07FF  // Cyan
#define COLOR_SUCCESS  0x07E0  // Xanh lá
#define COLOR_ERROR    0xF800  // Đỏ
#define COLOR_WARNING  0xFFE0  // Vàng

// ==================== TFT FUNCTIONS ====================

void initTFT() {
  Serial.println("  [TFT] Bắt đầu gọi tft.init()...");
  Serial.flush();
  tft.init();
  
  Serial.println("  [TFT] tft.init() XONG. Đang xoay màn hình...");
  Serial.flush();
  tft.setRotation(1); // Landscape
  
  Serial.println("  [TFT] Đang đổ màu nền...");
  Serial.flush();
  tft.fillScreen(COLOR_BG);
  
  tft.setTextColor(COLOR_TEXT, COLOR_BG);
  tft.setTextSize(2);

  Serial.println("  [TFT] Khởi tạo màn hình thành công!");
  Serial.flush();
}

// Hiển thị UI chế độ IDLE (nhiệt độ/độ ẩm)
void displayIdleScreen(float temp, float humid) {
  tft.fillScreen(COLOR_BG);

  // Tiêu đề
  tft.setTextSize(2);
  tft.setTextColor(COLOR_TEXT, COLOR_BG);
  tft.setCursor(10, 10);
  tft.println("SMART LOCK");

  // Nhiệt độ
  tft.setTextSize(3);
  tft.setTextColor(COLOR_TEMP, COLOR_BG);
  tft.setCursor(10, 50);
  tft.printf("%.1f", temp);
  tft.print((char)247); // Ký tự độ
  tft.println("C");

  // Độ ẩm
  tft.setTextColor(COLOR_HUMID, COLOR_BG);
  tft.setCursor(10, 90);
  tft.printf("%.1f%%", humid);

  // Trạng thái
  tft.setTextSize(1);
  tft.setTextColor(COLOR_TEXT, COLOR_BG);
  tft.setCursor(10, 130);
  tft.println("Say 'Hey Boo' to unlock");
}

// Hiển thị UI chế độ WAKE (live stream placeholder)
void displayWakeScreen() {
  tft.fillScreen(COLOR_BG);

  tft.setTextSize(2);
  tft.setTextColor(COLOR_SUCCESS, COLOR_BG);
  tft.setCursor(20, 60);
  tft.println("CAMERA ACTIVE");

  tft.setTextSize(1);
  tft.setTextColor(COLOR_TEXT, COLOR_BG);
  tft.setCursor(20, 90);
  tft.println("Position your face...");
}

// ==================== JPEG DECODE CHO CAMERA STREAM ====================
#include "esp_camera.h"
#include "img_converters.h"  // Thư viện giải mã JPEG có sẵn trong ESP32 Arduino Core

// Buffer RGB565 tĩnh (nằm trong PSRAM) dùng để hứng kết quả giải mã JPEG
static uint16_t* rgb565_buf = NULL;
static const int DISP_WIDTH = 240;
static const int DISP_HEIGHT = 240;

// Khởi tạo buffer giải mã (gọi 1 lần trong setup)
void initCameraDisplayBuffer() {
  if (!rgb565_buf) {
    // Cấp phát trong PSRAM (240*240*2 = 115200 bytes ~ 112.5KB)
    rgb565_buf = (uint16_t*)ps_malloc(DISP_WIDTH * DISP_HEIGHT * sizeof(uint16_t));
    if (rgb565_buf) {
      Serial.println("  [TFT] Camera display buffer allocated in PSRAM");
    } else {
      Serial.println("  [TFT] ERROR: Failed to allocate camera display buffer!");
    }
  }
}

// Hiển thị frame camera lên TFT (hỗ trợ cả JPEG và RGB565)
void displayCameraFrame(camera_fb_t* fb) {
  if (!fb) return;

  if (fb->format == PIXFORMAT_JPEG) {
    // === CHẾ ĐỘ JPEG: Giải mã JPEG → RGB888 → RGB565 → TFT ===
    if (!rgb565_buf) {
      Serial.println("[TFT] No decode buffer!");
      return;
    }

    // Cấp phát buffer tạm RGB888 trong PSRAM
    size_t rgb888_len = fb->width * fb->height * 3;
    uint8_t* rgb888_buf = (uint8_t*)ps_malloc(rgb888_len);
    if (!rgb888_buf) {
      Serial.println("[TFT] No RAM for RGB888!");
      return;
    }
    
    // Giải mã JPEG → RGB888 (1 lần duy nhất)
    bool decoded = fmt2rgb888(fb->buf, fb->len, PIXFORMAT_JPEG, rgb888_buf);
    if (decoded) {
      // Chuyển RGB888 → RGB565
      int pixels = fb->width * fb->height;
      if (pixels > DISP_WIDTH * DISP_HEIGHT) pixels = DISP_WIDTH * DISP_HEIGHT;
      
      for (int i = 0; i < pixels; i++) {
        uint8_t r = rgb888_buf[i * 3];
        uint8_t g = rgb888_buf[i * 3 + 1];
        uint8_t b = rgb888_buf[i * 3 + 2];
        rgb565_buf[i] = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
      }
      
      free(rgb888_buf);
      
      // Đẩy lên TFT
      int w = fb->width;
      int h = fb->height;
      if (w > DISP_WIDTH) w = DISP_WIDTH;
      if (h > DISP_HEIGHT) h = DISP_HEIGHT;
      
      tft.setSwapBytes(true);
      tft.pushImage(0, 0, w, h, rgb565_buf);
      tft.setSwapBytes(false);
    } else {
      free(rgb888_buf);
      Serial.println("[TFT] JPEG decode failed!");
    }
    
  } else if (fb->format == PIXFORMAT_RGB565) {
    // === CHẾ ĐỘ RGB565 TRỰC TIẾP (dự phòng) ===
    tft.setSwapBytes(true);
    
    if (fb->width == 240 && fb->height == 240) {
      tft.pushImage(0, 0, 240, 240, (uint16_t*)fb->buf);
    } else {
      int start_x = (fb->width - 240) / 2;
      if (start_x < 0) start_x = 0;
      uint16_t* ptr = (uint16_t*)fb->buf;
      for (int y = 0; y < 240 && y < fb->height; y++) {
        tft.pushImage(0, y, 240, 1, ptr + (y * fb->width) + start_x);
      }
    }
    
    tft.setSwapBytes(false);
  }
}

// Hiển thị thông báo thành công
void displaySuccess(const char* message) {
  tft.fillScreen(COLOR_BG);

  tft.setTextSize(3);
  tft.setTextColor(COLOR_SUCCESS, COLOR_BG);
  tft.setCursor(30, 50);
  tft.println("SUCCESS");

  tft.setTextSize(2);
  tft.setTextColor(COLOR_TEXT, COLOR_BG);
  tft.setCursor(20, 90);
  tft.println(message);
}

// Hiển thị thông báo lỗi
void displayError(const char* message) {
  tft.fillScreen(COLOR_BG);

  tft.setTextSize(3);
  tft.setTextColor(COLOR_ERROR, COLOR_BG);
  tft.setCursor(40, 50);
  tft.println("ERROR");

  tft.setTextSize(2);
  tft.setTextColor(COLOR_TEXT, COLOR_BG);
  tft.setCursor(20, 90);
  tft.println(message);
}

// Hiển thị chế độ COOLDOWN
void displayCooldown(int remainingSeconds) {
  tft.fillScreen(COLOR_BG);

  tft.setTextSize(2);
  tft.setTextColor(COLOR_WARNING, COLOR_BG);
  tft.setCursor(20, 40);
  tft.println("LOCKED OUT");

  tft.setTextSize(3);
  tft.setTextColor(COLOR_ERROR, COLOR_BG);
  tft.setCursor(30, 70);
  int minutes = remainingSeconds / 60;
  int seconds = remainingSeconds % 60;
  tft.printf("%02d:%02d", minutes, seconds);

  tft.setTextSize(1);
  tft.setTextColor(COLOR_TEXT, COLOR_BG);
  tft.setCursor(20, 110);
  tft.println("Too many failed attempts");
}

#endif
