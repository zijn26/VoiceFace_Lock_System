/*
 * DHT11 Sensor Module
 * Đọc nhiệt độ và độ ẩm
 */

#ifndef DHT_SENSOR_H
#define DHT_SENSOR_H

#include <DHT.h>

// ==================== DHT11 CONFIG ====================
#define DHT_PIN 3        // GPIO 3 - JTAG_EN, an toàn
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

// ==================== GLOBAL VARIABLES ====================
float currentTemperature = 0.0;
float currentHumidity = 0.0;
unsigned long lastDHTRead = 0;
const unsigned long DHT_READ_INTERVAL = 2000; // Đọc mỗi 2 giây

// ==================== DHT FUNCTIONS ====================

void initDHT() {
  dht.begin();
  Serial.println("DHT11 sensor initialized");
}

bool readDHT() {
  unsigned long now = millis();

  // Chỉ đọc sau mỗi DHT_READ_INTERVAL
  if (now - lastDHTRead < DHT_READ_INTERVAL) {
    return false;
  }

  lastDHTRead = now;

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // Kiểm tra đọc thành công
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return false;
  }

  currentTemperature = t;
  currentHumidity = h;

  Serial.printf("Temperature: %.1f°C, Humidity: %.1f%%\n", t, h);
  return true;
}

float getTemperature() {
  return currentTemperature;
}

float getHumidity() {
  return currentHumidity;
}

#endif
