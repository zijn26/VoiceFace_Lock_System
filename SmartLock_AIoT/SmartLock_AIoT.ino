#include <ESP32Time.h>

/*
 * HỆ THỐNG KHÓA THÔNG MINH AIOT ĐA PHƯƠNG THỨC
 * ESP32-S3-WROOM-1-Cam (N16R8: 16MB Flash, 8MB PSRAM)
 *
 * Tác giả: [Tên bạn]
 * Ngày: 2026-04-20
 */

#include "esp_camera.h"
#include "esp_sleep.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

// Include các module
#include "dht_sensor.h"
#include "tft_display.h"
#include "relay_control.h"
#include "i2s_audio.h"
#include "ai_placeholder.h"  // Face Recognition
#include "wake_word.h"       // Wake Word Detection

// ==================== CAMERA PINS (Freenove ESP32-S3-CAM) ====================
// Pinout thực tế của Freenove ESP32-S3-WROOM-1 (N16R8)
// Khác với AI-Thinker/generic ESP32-S3-CAM!
#define PWDN_GPIO_NUM     -1
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM     15   // CAM_XCLK
#define SIOD_GPIO_NUM     4    // CAM_SIOD (I2C SDA)
#define SIOC_GPIO_NUM     5    // CAM_SIOC (I2C SCL)

#define Y9_GPIO_NUM       16   // CAM_Y9 (MSB)
#define Y8_GPIO_NUM       17   // CAM_Y8
#define Y7_GPIO_NUM       18   // CAM_Y7
#define Y6_GPIO_NUM       12   // CAM_Y6
#define Y5_GPIO_NUM       10   // CAM_Y5
#define Y4_GPIO_NUM       8    // CAM_Y4
#define Y3_GPIO_NUM       9    // CAM_Y3
#define Y2_GPIO_NUM       11   // CAM_Y2 (LSB)
#define VSYNC_GPIO_NUM    6    // CAM_VSYNC
#define HREF_GPIO_NUM     7    // CAM_HREF
#define PCLK_GPIO_NUM     13   // CAM_PCLK

// ==================== SYSTEM STATES ====================
enum SystemState {
  STATE_IDLE,           // Camera ngủ, hiển thị nhiệt độ, nghe wake-word
  STATE_WAKE,           // Đánh thức camera, hiển thị live stream và chạy AI liên tục
  STATE_ACTION,         // Mở khóa hoặc báo động
  STATE_COOLDOWN        // Vô hiệu hóa 15 phút sau 3 lần sai
};

SystemState currentState = STATE_IDLE;

// ==================== GLOBAL VARIABLES ====================
camera_fb_t * fb = NULL;
bool cameraInitialized = false;
int failedAttempts = 0;
unsigned long cooldownStartTime = 0;
const unsigned long COOLDOWN_DURATION = 15 * 60 * 1000; // 15 phút
const int MAX_FAILED_ATTEMPTS = 3;

// Audio buffer cho wake-word detection
int16_t audioBuffer[I2S_READ_LEN];

// Frame sampling
unsigned long wakeStartTime = 0;
const unsigned long WAKE_DURATION = 12000; // Hiển thị Camera 12 giây
const unsigned long AI_INFERENCE_INTERVAL = 2000; // Chạy AI mỗi 2 giây
unsigned long lastAIInference = 0;

// UI update
unsigned long lastUIUpdate = 0;
const unsigned long UI_UPDATE_INTERVAL = 500; // Update UI mỗi 0.5 giây

// [ĐÃ XÓA] Auto trigger 3 giây - Giờ dùng Wake Word AI thật

// ==================== CAMERA FUNCTIONS ====================

bool initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_240X240;
  config.pixel_format = PIXFORMAT_JPEG;  // <-- CHÌA KHÓA: Dùng JPEG để bypass lỗi color pipeline OV2640
  config.grab_mode = CAMERA_GRAB_LATEST; // Luôn lấy khung hình mới nhất
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 4;               // JPEG chất lượng cao nhất (1-63, số nhỏ = nét hơn, 4 là ngưỡng vàng)
  config.fb_count = 2;                   // Double buffer cho mượt

  // Khởi tạo camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return false;
  }

  // Cấu hình sensor
  sensor_t * s = esp_camera_sensor_get();
  if (s != NULL) {
    s->set_brightness(s, 1);     // Tăng sáng nhẹ (+1) cho rõ mặt
    s->set_contrast(s, 1);       // Tăng tương phản (+1) cho sắc nét
    s->set_saturation(s, 0);     // Giữ màu tự nhiên
    s->set_special_effect(s, 0); // Không hiệu ứng
    s->set_whitebal(s, 1);       // Bật cân bằng trắng tự động
    s->set_awb_gain(s, 1);       // Bật AWB gain
    s->set_wb_mode(s, 0);        // Auto white balance
    s->set_exposure_ctrl(s, 1);  // Bật tự động phơi sáng
    s->set_aec2(s, 1);           // BẬT AEC2 - Tự động phơi sáng nâng cao (CỰC KỲ QUAN TRỌNG cho ảnh nét)
    s->set_gain_ctrl(s, 1);      // Bật tự động tăng gain
    s->set_agc_gain(s, 0);       // Gain ban đầu = 0 (để AGC tự điều chỉnh)
    s->set_gainceiling(s, (gainceiling_t)6);  // Nâng trần gain tối đa → sáng hơn trong tối
    s->set_bpc(s, 1);            // BẬT khử điểm đen (Bad Pixel Correction)
    s->set_wpc(s, 1);            // Bật khử điểm trắng
    s->set_raw_gma(s, 1);        // Bật gamma correction
    s->set_lenc(s, 1);           // Bật sửa méo ống kính
    s->set_hmirror(s, 0);        // Không lật ngang
    s->set_vflip(s, 0);          // Không lật dọc
    s->set_dcw(s, 1);            // Bật downsize
    s->set_colorbar(s, 0);       // Tắt test colorbar
  }

  Serial.println("Camera initialized successfully!");
  cameraInitialized = true;
  return true;
}

void cameraSleep() {
  if (cameraInitialized) {
    esp_camera_deinit();
    cameraInitialized = false;
    Serial.println("Camera entered deep sleep");
  }
}

void cameraWake() {
  if (!cameraInitialized) {
    initCamera();
    Serial.println("Camera woke up");
  }
}

camera_fb_t* captureFrame() {
  if (!cameraInitialized) {
    Serial.println("Camera not initialized!");
    return NULL;
  }

  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Camera capture failed");
    return NULL;
  }

  return fb;
}

void releaseFrame(camera_fb_t* fb) {
  if (fb) {
    esp_camera_fb_return(fb);
  }
}

// ==================== SETUP ====================

void setup() {
  // Lệnh dưới đây đã bị xóa vì gây lỗi chập Reset hệ thống trên ESP32-S3
  // WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println("\n\n=================================");
  Serial.println("HỆ THỐNG KHÓA THÔNG MINH AIOT");
  Serial.println("=================================\n");

  // Kiểm tra PSRAM
  if (psramFound()) {
    Serial.printf("PSRAM found: %d bytes\n", ESP.getPsramSize());
  } else {
    Serial.println("WARNING: PSRAM not found!");
  }

  // Khởi tạo camera
  if (!initCamera()) {
    Serial.println("FATAL: Camera initialization failed!");
    while(1) {
      delay(1000);
    }
  }

  // Khởi tạo các module khác
  // Khởi tạo các module khác
  // Khởi tạo các module khác
  Serial.println("-> Bắt đầu initTFT()");
  Serial.flush();
  initTFT();
  initCameraDisplayBuffer(); // Cấp phát buffer giải mã JPEG trong PSRAM

  Serial.println("-> Bắt đầu initDHT()");
  Serial.flush();
  initDHT();

  Serial.println("-> Bắt đầu initI2SMicrophone()");
  Serial.flush();
  initI2SMicrophone();

  Serial.println("-> Bắt đầu initRelay()");
  Serial.flush();
  initRelay();

  Serial.println("-> Bắt đầu initWakeWord()");
  Serial.flush();
  initWakeWord();

  // Hiển thị màn hình IDLE
  Serial.println("-> Bắt đầu displayIdleScreen()");
  Serial.flush();
  displayIdleScreen(0, 0);

  Serial.println("\nSystem ready!");
  Serial.println("Current state: IDLE");
  Serial.println("Listening for wake word 'Hey Boo'...\n");
}

// ==================== STATE MACHINE HANDLERS ====================

void handleIdleState() {
  // Cập nhật nhiệt độ/độ ẩm
  if (millis() - lastUIUpdate > UI_UPDATE_INTERVAL) {
    readDHT();
    displayIdleScreen(getTemperature(), getHumidity());
    lastUIUpdate = millis();
  }

  // ==================== WAKE WORD DETECTION ====================
  // Thu âm liên tục vào buffer của Edge Impulse
  ww_record_audio();
  
  // Kiểm tra nếu buffer đã đầy và phân tích inference
  if (ww_detect()) {
    Serial.println("\n🎤 WAKE WORD DETECTED: 'Hey Boo'!");
    
    // Chuyển từ MIC sang Loa để phát câu chào
    switchToSpeaker();
    // TODO: playWavFromFS("/wake.wav"); // Phát "Chào mừng, vui lòng quét khuôn mặt..."
    playSuccessSound(); // Tạm dùng beep cho đến khi có file WAV
    
    // Đánh thức camera
    cameraWake();
    displayWakeScreen();
    currentState = STATE_WAKE;
    wakeStartTime = millis();
    lastAIInference = millis();

    Serial.println("Switching to WAKE state - Camera activated!");
  }
}

void handleWakeState() {
  // Capture và hiển thị live stream
  fb = captureFrame();
  if (fb) {
    displayCameraFrame(fb);

    // Chạy AI inference mỗi 2 giây
    if (millis() - lastAIInference > AI_INFERENCE_INTERVAL) {
      Serial.println("Running AI inference...");

      // Chạy nhận diện ngay trong WAKE state
      bool recognized = recognizeFace(fb);

      if (recognized) {
        Serial.println("✓ Face recognized!");
        // Hiển thị thông báo nhận diện thành công lên màn hình
        releaseFrame(fb);
        displaySuccess("Hung - OK!");
        delay(1000);

        // Chuyển sang ACTION để mở khóa
        failedAttempts = 0;
        currentState = STATE_ACTION;
        return;
      } else {
        Serial.println("✗ Face not recognized");
        // Hiển thị thông báo tạm thời lên màn hình
        displayError("Unknown");
        delay(500);
      }

      lastAIInference = millis();
    }

    // Kiểm tra hết thời gian 12 giây
    if (millis() - wakeStartTime > WAKE_DURATION) {
      Serial.println("Wake duration expired. No face recognized.");
      releaseFrame(fb);

      failedAttempts++;
      Serial.printf("Failed attempts: %d/%d\n", failedAttempts, MAX_FAILED_ATTEMPTS);

      if (failedAttempts >= MAX_FAILED_ATTEMPTS) {
        Serial.println("Too many failed attempts! Entering COOLDOWN...");
        displayError("Access Denied");
        playErrorSound();
        delay(2000);
        cooldownStartTime = millis();
        currentState = STATE_COOLDOWN;
        cameraSleep();
      } else {
        displayError("Try Again");
        playErrorSound();
        delay(1000);
        cameraSleep();
        switchToMicrophone();
        displayIdleScreen(getTemperature(), getHumidity());
        currentState = STATE_IDLE;
      }
      return;
    }

    releaseFrame(fb);
  }
}

// STATE_AI_PROCESSING đã được gộp vào WAKE state
// Không cần handler riêng nữa

void handleActionState() {
  // Mở khóa cửa
  playSuccessSound();
  unlockDoorTemporary();

  delay(2000);

  // Reset và quay về IDLE
  failedAttempts = 0;
  cameraSleep();

  // Chuyển từ Loa sang MIC
  switchToMicrophone();

  displayIdleScreen(getTemperature(), getHumidity());
  currentState = STATE_IDLE;

  Serial.println("Door unlocked. Returning to IDLE state...");
}

void handleCooldownState() {
  unsigned long elapsed = millis() - cooldownStartTime;
  unsigned long remaining = COOLDOWN_DURATION - elapsed;

  if (remaining > 0) { 
    int remainingSeconds = remaining / 1000;
    displayCooldown(remainingSeconds);
    delay(1000);
  } else {
    // Cooldown kết thúc
    Serial.println("Cooldown ended. Returning to IDLE state...");
    failedAttempts = 0;

    // Chuyển từ Loa sang MIC
    switchToMicrophone();

    displayIdleScreen(getTemperature(), getHumidity());
    currentState = STATE_IDLE;
  }
}

// ==================== MAIN LOOP ====================

void loop() {
  switch(currentState) {
    case STATE_IDLE:
      handleIdleState();
      break;

    case STATE_WAKE:
      handleWakeState();
      break;

    case STATE_ACTION:
      handleActionState();
      break;

    case STATE_COOLDOWN:
      handleCooldownState();
      break;
  }

  delay(10); // Tránh watchdog timeout
}
