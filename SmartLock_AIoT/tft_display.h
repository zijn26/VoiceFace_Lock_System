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

// Hiển thị frame camera lên TFT
void displayCameraFrame(camera_fb_t* fb) {
  if (!fb || fb->format != PIXFORMAT_RGB565) {
    return;
  }

  // Push frame lên TFT với DMA
  tft.pushImage(0, 0, fb->width, fb->height, (uint16_t*)fb->buf);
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
