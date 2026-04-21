/*
 * Relay Control Module
 * Điều khiển khóa cửa qua relay
 */

#ifndef RELAY_CONTROL_H
#define RELAY_CONTROL_H

// ==================== RELAY CONFIG ====================
#define RELAY_PIN 44             // GPIO 44 - U0RXD (thay vì 19)
#define RELAY_ACTIVE_HIGH true   // true nếu relay kích hoạt ở mức HIGH
#define LOCK_DURATION 3000       // Mở khóa trong 3 giây

// ==================== RELAY FUNCTIONS ====================

void initRelay() {
  pinMode(RELAY_PIN, OUTPUT);

  // Đảm bảo khóa đóng ban đầu
  if (RELAY_ACTIVE_HIGH) {
    digitalWrite(RELAY_PIN, LOW);
  } else {
    digitalWrite(RELAY_PIN, HIGH);
  }

  Serial.println("Relay initialized");
}

void unlockDoor() {
  Serial.println("Unlocking door...");

  if (RELAY_ACTIVE_HIGH) {
    digitalWrite(RELAY_PIN, HIGH);
  } else {
    digitalWrite(RELAY_PIN, LOW);
  }
}

void lockDoor() {
  Serial.println("Locking door...");

  if (RELAY_ACTIVE_HIGH) {
    digitalWrite(RELAY_PIN, LOW);
  } else {
    digitalWrite(RELAY_PIN, HIGH);
  }
}

// Mở khóa tự động đóng sau LOCK_DURATION
void unlockDoorTemporary() {
  unlockDoor();
  delay(LOCK_DURATION);
  lockDoor();
}

#endif
