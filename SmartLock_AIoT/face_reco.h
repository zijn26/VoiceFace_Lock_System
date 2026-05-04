/*
 * Face Recognition Module
 * Sử dụng Edge Impulse model "model-phan-biet-nguoi"
 */

#ifndef FACE_RECO_H
#define FACE_RECO_H

#include <multi_impulse_inferencing.h>
#include "edge-impulse-sdk/dsp/image/image.hpp"

// ==================== AI CONFIG ====================
#define FACE_RECOG_THRESHOLD 0.6  // Ngưỡng confidence (khớp với model)
#define EI_CAMERA_RAW_FRAME_BUFFER_COLS 320
#define EI_CAMERA_RAW_FRAME_BUFFER_ROWS 240
#define EI_CAMERA_FRAME_BYTE_SIZE 3

// ==================== BUFFER ====================
static uint8_t *ei_snapshot_buf = NULL;

// ==================== HELPER FUNCTIONS ====================

// Callback để lấy dữ liệu cho Edge Impulse
static int ei_camera_get_data(size_t offset, size_t length, float *out_ptr) {
  // Chuyển RGB888 buffer thành float cho model
  size_t pixel_ix = offset * 3;
  size_t pixels_left = length;
  size_t out_ptr_ix = 0;

  while (pixels_left != 0) {
    // Swap BGR to RGB (do esp32-camera bug)
    out_ptr[out_ptr_ix] = (ei_snapshot_buf[pixel_ix + 2] << 16) +
                          (ei_snapshot_buf[pixel_ix + 1] << 8) +
                          ei_snapshot_buf[pixel_ix];
    out_ptr_ix++;
    pixel_ix += 3;
    pixels_left--;
  }
  return 0;
}

// Capture và resize ảnh về kích thước model yêu cầu
bool ei_camera_capture(camera_fb_t* fb, uint32_t img_width, uint32_t img_height) {
  if (!fb) {
    Serial.println("[AI] No frame buffer!");
    return false;
  }

  // Cấp phát buffer RGB888 nếu chưa có
  if (ei_snapshot_buf == NULL) {
    ei_snapshot_buf = (uint8_t*)ps_malloc(EI_CAMERA_RAW_FRAME_BUFFER_COLS *
                                          EI_CAMERA_RAW_FRAME_BUFFER_ROWS *
                                          EI_CAMERA_FRAME_BYTE_SIZE);
    if (ei_snapshot_buf == NULL) {
      Serial.println("[AI] Failed to allocate snapshot buffer!");
      return false;
    }
  }

  // Chuyển JPEG → RGB888
  bool converted = fmt2rgb888(fb->buf, fb->len, PIXFORMAT_JPEG, ei_snapshot_buf);
  if (!converted) {
    Serial.println("[AI] JPEG to RGB888 conversion failed!");
    return false;
  }

  // Resize nếu cần (từ 320x240 → 96x96)
  if ((img_width != EI_CAMERA_RAW_FRAME_BUFFER_COLS) ||
      (img_height != EI_CAMERA_RAW_FRAME_BUFFER_ROWS)) {
    ei::image::processing::crop_and_interpolate_rgb888(
      ei_snapshot_buf,
      EI_CAMERA_RAW_FRAME_BUFFER_COLS,
      EI_CAMERA_RAW_FRAME_BUFFER_ROWS,
      ei_snapshot_buf,
      img_width,
      img_height);
  }

  return true;
}

// ==================== FACE RECOGNITION ====================

// Nhận diện khuôn mặt từ camera frame
bool recognizeFace(camera_fb_t* fb) {
  if (!fb) {
    Serial.println("[AI] No frame buffer!");
    return false;
  }

  // Capture và resize ảnh (dùng giá trị từ impulse handle, không dùng macro toàn cục)
  uint32_t img_w = impulse_handle_966942_1.impulse->input_width;
  uint32_t img_h = impulse_handle_966942_1.impulse->input_height;
  if (!ei_camera_capture(fb, img_w, img_h)) {
    return false;
  }

  // Chuẩn bị signal cho Edge Impulse
  ei::signal_t signal;
  signal.total_length = img_w * img_h;
  signal.get_data = &ei_camera_get_data;

  // Chạy inference với impulse handle của Face Recognition
  ei_impulse_result_t result = { 0 };
  EI_IMPULSE_ERROR err = run_classifier(&impulse_handle_966942_1, &signal, &result, false);

  if (err != EI_IMPULSE_OK) {
    Serial.printf("[AI] Inference error: %d\n", err);
    return false;
  }

  // In kết quả
  Serial.println("[AI] Predictions:");
  for (size_t ix = 0; ix < impulse_handle_966942_1.impulse->label_count; ix++) {
    Serial.printf("  %s: %.2f\n",
      result.classification[ix].label,
      result.classification[ix].value);
  }

  // Kiểm tra label "hung" (người được phép)
  for (size_t ix = 0; ix < impulse_handle_966942_1.impulse->label_count; ix++) {
    if (strcmp(result.classification[ix].label, "hung") == 0) {
      if (result.classification[ix].value >= FACE_RECOG_THRESHOLD) {
        Serial.println("[AI] ✓ Face RECOGNIZED: Hung!");
        return true;
      }
    }
  }

  Serial.println("[AI] ✗ Face NOT recognized (unknown person)");
  return false;
}

// Test function: Giả lập khuôn mặt được nhận diện
bool testFaceRecognition() {
  Serial.println("[AI] TEST: Face recognized!");
  return true;
}

#endif
