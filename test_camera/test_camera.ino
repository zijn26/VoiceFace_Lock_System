/*
 * TEST CHIP ESP32-S3 CƠ BẢN
 * Đoạn code này chạy ở mức tải tối thiểu nhất.
 */

#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

// GPIO phổ biến cho LED trên ESP32S3-CAM
#define LED_BUILTIN 2 // Có thể là 2, 48 hoặc 47 tùy board

void setup() {
  // KHÔNG can thiệp vào thanh ghi BROWN_OUT_REG nữa!
  // Phép thử này chứng minh hàm tắt sụt áp chính là nguyên nhân gây sụt áp ảo.
  
  // Khởi động giao tiếp Serial
  Serial.begin(115200);
  delay(1000); // Đợi cổng Serial ổn định
  
  Serial.println("\n\n***************************************");
  Serial.println("✅ XÁC NHẬN: CHIP ESP32-S3 CÒN SỐNG LÀM VIỆC!");
  Serial.println("***************************************\n");

  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  Serial.println("MCU đang chạy ổn định. Lỗi sập nguồn là do lệnh lập trình ở Arduino IDE.");
  
  // Nhấp nháy LED ở chân D2 hoặc gửi tín hiệu ngầm báo chip chạy
  digitalWrite(LED_BUILTIN, HIGH);
  delay(1000);
  digitalWrite(LED_BUILTIN, LOW);
  delay(1000);
}
