/*
 * AI Placeholder Module
 * Mock functions cho wake-word detection và face recognition
 * Sẽ được thay thế bằng Edge Impulse models sau
 */

#ifndef AI_PLACEHOLDER_H
#define AI_PLACEHOLDER_H

// ==================== AI CONFIG ====================
#define WAKE_WORD_THRESHOLD 0.8    // Ngưỡng confidence cho wake-word
#define FACE_RECOG_THRESHOLD 0.85  // Ngưỡng confidence cho face recognition

// ==================== MOCK AI FUNCTIONS ====================

// Mock wake-word detection
// Trả về true nếu phát hiện "Hey Boo"
// TODO: Thay thế bằng Edge Impulse model
bool detectWakeWord(int16_t* audioBuffer, size_t bufferSize) {
  // Placeholder: Luôn trả về false
  // Khi tích hợp Edge Impulse:
  // 1. Đưa audioBuffer vào model
  // 2. Lấy confidence score
  // 3. So sánh với WAKE_WORD_THRESHOLD

  Serial.println("[AI] Wake-word detection (mock) - Not detected");
  return false;
}

// Mock face recognition
// Trả về true nếu nhận diện đúng khuôn mặt
// TODO: Thay thế bằng Edge Impulse model
bool recognizeFace(camera_fb_t* fb) {
  if (!fb) {
    return false;
  }

  // Placeholder: Luôn trả về false
  // Khi tích hợp Edge Impulse:
  // 1. Preprocess frame (resize, normalize)
  // 2. Đưa vào model
  // 3. Lấy confidence score
  // 4. So sánh với FACE_RECOG_THRESHOLD

  Serial.println("[AI] Face recognition (mock) - Not recognized");
  return false;
}

// Test function: Giả lập wake-word được phát hiện
bool testWakeWord() {
  Serial.println("[AI] TEST: Wake-word detected!");
  return true;
}

// Test function: Giả lập khuôn mặt được nhận diện
bool testFaceRecognition() {
  Serial.println("[AI] TEST: Face recognized!");
  return true;
}

// ==================== EDGE IMPULSE INTEGRATION GUIDE ====================
/*
 * Khi tích hợp Edge Impulse:
 *
 * 1. WAKE-WORD MODEL:
 *    - Train model với dataset "Hey Boo" trên Edge Impulse
 *    - Export Arduino library
 *    - Include: #include <your_project_name_inferencing.h>
 *    - Thay thế detectWakeWord() bằng:
 *
 *      signal_t signal;
 *      signal.total_length = bufferSize;
 *      signal.get_data = &get_audio_signal_data;
 *
 *      ei_impulse_result_t result;
 *      run_classifier(&signal, &result, false);
 *
 *      return result.classification[wake_word_index].value > WAKE_WORD_THRESHOLD;
 *
 * 2. FACE RECOGNITION MODEL:
 *    - Train model với dataset khuôn mặt trên Edge Impulse
 *    - Export Arduino library
 *    - Include: #include <your_face_project_inferencing.h>
 *    - Thay thế recognizeFace() bằng:
 *
 *      ei_impulse_result_t result;
 *      run_classifier_image_quantized(&signal, &result, false);
 *
 *      return result.classification[authorized_face_index].value > FACE_RECOG_THRESHOLD;
 */

#endif
