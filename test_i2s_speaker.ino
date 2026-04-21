/*
 * TEST I2S SPEAKER ONLY
 * Kiểm tra loa MAX98357A có phát âm thanh không
 */

#include <driver/i2s.h>

// I2S pins cho Speaker (Đề xuất - tránh xung đột camera)
#define I2S_SPK_PORT      I2S_NUM_0
#define I2S_SPK_BCK       45
#define I2S_SPK_WS        46
#define I2S_SPK_DATA_OUT  21
#define SAMPLE_RATE       16000

void playBeep(int frequency, int durationMs) {
  const int samplesPerCycle = SAMPLE_RATE / frequency;
  const int totalSamples = (SAMPLE_RATE * durationMs) / 1000;

  int16_t* buffer = (int16_t*)malloc(samplesPerCycle * sizeof(int16_t));
  if (!buffer) {
    Serial.println("Memory allocation failed!");
    return;
  }

  // Tạo sine wave
  for (int i = 0; i < samplesPerCycle; i++) {
    buffer[i] = (int16_t)(sin(2.0 * PI * i / samplesPerCycle) * 10000);
  }

  // Phát âm thanh
  for (int i = 0; i < totalSamples / samplesPerCycle; i++) {
    size_t bytesWritten;
    i2s_write(I2S_SPK_PORT, buffer, samplesPerCycle * sizeof(int16_t),
              &bytesWritten, portMAX_DELAY);
  }

  free(buffer);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\n\n=================================");
  Serial.println("   I2S SPEAKER TEST");
  Serial.println("=================================\n");

  // Cấu hình I2S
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

  Serial.println("Initializing I2S...");
  esp_err_t err = i2s_driver_install(I2S_SPK_PORT, &i2s_config, 0, NULL);

  if (err != ESP_OK) {
    Serial.printf("✗ I2S install FAILED: 0x%x\n", err);
    Serial.println("\nPossible issues:");
    Serial.println("1. GPIO pins conflict with camera");
    Serial.println("2. MAX98357A not connected properly");
    Serial.println("3. Power supply issue");
    while(1) delay(1000);
  }

  i2s_set_pin(I2S_SPK_PORT, &pin_config);
  i2s_zero_dma_buffer(I2S_SPK_PORT);

  Serial.println("✓ I2S Speaker initialized\n");
  Serial.println("Playing test tones...");
  Serial.println("You should hear 3 beeps:\n");

  delay(1000);

  // Phát 3 beep với tần số khác nhau
  Serial.println("1. Playing 440Hz (A4)...");
  playBeep(440, 300);
  delay(500);

  Serial.println("2. Playing 523Hz (C5)...");
  playBeep(523, 300);
  delay(500);

  Serial.println("3. Playing 659Hz (E5)...");
  playBeep(659, 300);

  Serial.println("\n=================================");
  Serial.println("   I2S SPEAKER TEST PASSED!");
  Serial.println("=================================\n");
  Serial.println("If you heard 3 beeps, speaker is working.\n");
}

void loop() {
  delay(5000);

  Serial.println("Playing test beep...");
  playBeep(440, 200);
}
