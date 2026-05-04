/*
 * Wake Word Detection Module
 * Sử dụng Edge Impulse model "zijn-project-1" để nhận diện "Hey Boo"
 * 
 * Labels: "hey_boo", "noise", "unknown"
 * Sample Rate: 16000 Hz
 * Window: 1 giây (16000 samples), chia 4 slices (mỗi 0.25s)
 * 
 * SỬ DỤNG run_classifier_continuous() cho continuous audio inference.
 * Đây là API đúng cho việc thu âm theo từng slice rồi ghép lại.
 */

#ifndef WAKE_WORD_H
#define WAKE_WORD_H

#include <multi_impulse_inferencing.h>
#include "i2s_audio.h"

// ==================== CẤU HÌNH ====================
#define WAKE_WORD_LABEL       "hey_boo"
#define WAKE_WORD_THRESHOLD   0.6f    // Ngưỡng tin cậy 60% (khớp với model)
#define WAKE_WORD_DEBUG       true    // In debug ra Serial
#define AUDIO_GAIN            8       // Hệ số khuếch đại (Tăng âm lượng lên 8 lần để mic cực nhạy)

// ==================== BIẾN NỘI BỘ ====================
typedef struct {
  int16_t *buffers[2];       // Double buffer cho continuous inference
  unsigned int buf_select;   // Buffer đang ghi
  unsigned int buf_count;    // Số sample đã ghi trong buffer hiện tại
  unsigned int n_samples;    // Số sample cần ghi (= slice_size từ impulse)
  bool buf_ready;            // Buffer đầy, sẵn sàng inference
} ww_inference_t;

static ww_inference_t ww_inference;
static bool ww_initialized = false;

// ==================== CALLBACK CHO EDGE IMPULSE ====================
// Hàm này được Edge Impulse gọi để lấy dữ liệu audio
static int ww_get_audio_data(size_t offset, size_t length, float *out) {
  // Đọc từ buffer không đang ghi (buf_select ^ 1)
  numpy::int16_to_float(&ww_inference.buffers[ww_inference.buf_select ^ 1][offset], out, length);
  return 0;
}

// ==================== KHỞI TẠO ====================
bool initWakeWord() {
  Serial.println("  [WW] Khởi tạo Wake Word Detection...");
  
  // QUAN TRỌNG: Trong multi-impulse, KHÔNG dùng EI_CLASSIFIER_SLICE_SIZE (macro toàn cục)
  // vì nó trỏ tới model mặc định (Face Reco), không phải Wake Word.
  // Phải lấy slice_size trực tiếp từ impulse handle của Wake Word.
  uint32_t n_samples = impulse_handle_890261_1.impulse->slice_size;
  
  // Cấp phát 2 buffer trong PSRAM
  ww_inference.buffers[0] = (int16_t*)ps_malloc(n_samples * sizeof(int16_t));
  ww_inference.buffers[1] = (int16_t*)ps_malloc(n_samples * sizeof(int16_t));
  
  if (!ww_inference.buffers[0] || !ww_inference.buffers[1]) {
    Serial.println("  [WW] ERROR: Không đủ bộ nhớ cho audio buffer!");
    return false;
  }
  
  // Khởi tạo biến nội bộ
  ww_inference.buf_select = 0;
  ww_inference.buf_count = 0;
  ww_inference.n_samples = n_samples;
  ww_inference.buf_ready = false;
  
  // QUAN TRỌNG: Khởi tạo bộ nhớ tĩnh nội bộ cho run_classifier_continuous()
  // Phải gọi TRƯỚC khi dùng run_classifier_continuous()
  run_classifier_init(&impulse_handle_890261_1);
  
  ww_initialized = true;
  
  Serial.printf("  [WW] Slice size: %d samples (%.2f giây)\n", n_samples, (float)n_samples / 16000.0f);
  Serial.printf("  [WW] Labels: ");
  for (int i = 0; i < 3; i++) {  // Wake Word có 3 labels
    Serial.printf("%s ", ei_classifier_inferencing_categories_890261_1[i]);
  }
  Serial.println();
  Serial.printf("  [WW] Ngưỡng nhận diện: %.0f%%\n", WAKE_WORD_THRESHOLD * 100);
  Serial.println("  [WW] Wake Word sẵn sàng! Đang lắng nghe...");
  
  return true;
}

// ==================== THU ÂM & TÍCH LŨY ====================
// Gọi liên tục trong loop() khi ở STATE_IDLE
// Đọc audio từ I2S Mic và tích lũy vào buffer
void ww_record_audio() {
  if (!ww_initialized) return;
  
  // Đọc từ I2S Microphone (32-bit)
  int32_t temp_buf[256]; // Đọc từng mảng nhỏ
  size_t bytes_read = 0;
  
  i2s_read(I2S_MIC_PORT, temp_buf, sizeof(temp_buf), &bytes_read, 0); // Non-blocking
  
  if (bytes_read == 0) return;
  
  size_t samples_read = bytes_read / sizeof(int32_t);
  
  // Đổ vào buffer inference (dịch bit lấy 16-bit và khuếch đại âm lượng)
  for (size_t i = 0; i < samples_read; i++) {
    // Khôi phục lại logic dịch bit cũ đã hoạt động tốt của bạn
    // INMP441 gửi 24-bit data. Dịch phải 10 bit là đã tăng gain lên 64 lần so với chuẩn 16-bit.
    // Việc thêm AUDIO_GAIN = 8 trước đó làm tín hiệu bị clipping (cắt xén) thành xung vuông/nhiễu.
    int32_t sample = temp_buf[i] >> 10;
    
    // Giới hạn giá trị (Clipping)
    if (sample > 32767) sample = 32767;
    if (sample < -32768) sample = -32768;
    
    ww_inference.buffers[ww_inference.buf_select][ww_inference.buf_count] = (int16_t)sample;
    ww_inference.buf_count++;
    
    // Nếu buffer đầy → đánh dấu sẵn sàng và đổi buffer
    if (ww_inference.buf_count >= ww_inference.n_samples) {
      ww_inference.buf_ready = true;
      ww_inference.buf_select ^= 1; // Đổi sang buffer kia
      ww_inference.buf_count = 0;
    }
  }
}

// ==================== CHẠY NHẬN DIỆN ====================
// Trả về true nếu phát hiện "Hey Boo"
bool ww_detect() {
  if (!ww_initialized || !ww_inference.buf_ready) return false;
  
  ww_inference.buf_ready = false;
  
  // Tạo signal cho Edge Impulse (1 slice audio)
  signal_t signal;
  signal.total_length = impulse_handle_890261_1.impulse->slice_size;
  signal.get_data = &ww_get_audio_data;
  
  // QUAN TRỌNG: Dùng run_classifier_continuous() thay vì run_classifier()
  // run_classifier() cần TOÀN BỘ 16000 samples (1 giây) cùng lúc
  // run_classifier_continuous() nhận từng slice (4000 samples = 0.25 giây)
  //   và tự động ghép với các slice trước đó thành cửa sổ trượt 1 giây
  ei_impulse_result_t result = { 0 };
  EI_IMPULSE_ERROR err = run_classifier_continuous(&impulse_handle_890261_1, &signal, &result, WAKE_WORD_DEBUG ? false : true);
  
  if (err != EI_IMPULSE_OK) {
    Serial.printf("[WW] Inference error: %d\n", err);
    return false;
  }
  
  // Kiểm tra kết quả
  bool detected = false;
  
  for (size_t ix = 0; ix < impulse_handle_890261_1.impulse->label_count; ix++) {
    if (WAKE_WORD_DEBUG) {
      Serial.printf("  %s: %.2f", result.classification[ix].label, result.classification[ix].value);
      if (ix < impulse_handle_890261_1.impulse->label_count - 1) Serial.print(" | ");
    }
    
    // Kiểm tra nhãn "hey_boo" có vượt ngưỡng không
    if (strcmp(result.classification[ix].label, WAKE_WORD_LABEL) == 0) {
      if (result.classification[ix].value >= WAKE_WORD_THRESHOLD) {
        detected = true;
      }
    }
  }
  
  if (WAKE_WORD_DEBUG) Serial.println();
  
  if (detected) {
    Serial.println("\n🎤 *** HEY BOO DETECTED! ***");
  }
  
  return detected;
}

// ==================== GIẢI PHÓNG ====================
void deinitWakeWord() {
  // Giải phóng bộ nhớ tĩnh của run_classifier_continuous()
  run_classifier_deinit(&impulse_handle_890261_1);
  
  if (ww_inference.buffers[0]) { free(ww_inference.buffers[0]); ww_inference.buffers[0] = NULL; }
  if (ww_inference.buffers[1]) { free(ww_inference.buffers[1]); ww_inference.buffers[1] = NULL; }
  ww_initialized = false;
  Serial.println("[WW] Wake Word đã tắt.");
}

#endif
