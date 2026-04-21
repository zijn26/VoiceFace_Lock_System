# Tích hợp Hệ thống Âm thanh từ Flash (FFat)

Dự án hiện đã có khả năng điều khiển I2S Speaker và Microphone, nhưng các âm thanh hiện tại chỉ là tiếng Beep đơn giản. Việc tích hợp phát file WAV chuẩn (lời nói thực) từ phân vùng FATFS sẽ nâng trải nghiệm của khóa thông minh lên mức giao tiếp tự nhiên. 

## Tính năng sắp triển khai
1. **Quản lý bộ nhớ FFat:** Khởi tạo phân vùng FFat (FATFS) trong RAM/Flash để chứa các file âm thanh.
2. **Bộ giải mã WAV:** Xây dựng hàm `playWavFromFS()` đọc dữ liệu dạng thô (PCM) từ file WAV, tự bỏ qua header và bơm tuyến tính vào buffer I2S.
3. **Lồng ghép State Machine:** 
   Tại các điểm chuyển mạch logic, hệ thống sẽ gọi file âm thanh thích hợp và hoàn tất phát âm thanh trước khi thực hiện bước tiếp theo.

## Các tệp tin bị tác động

### [MODIFY] `SmartLock_AIoT.ino`
- **Setup:** Khai báo `#include <FFat.h>` và `FFat.begin(true)` để Format lại phân vùng nếu chưa có.
- **State Machine:**
  - Lược bỏ các tiếng `playSuccessSound()` và `playErrorSound()` cũ.
  - Trạng thái `IDLE` -> `WAKE`: Khi nghe thấy "Hey Boo", gọi `switchToSpeaker()` -> `playWavFromFS("/wake.wav")` -> sau đó mới lấy ảnh Camera.
  - Phân luồng `AI_PROCESSING`:
    - **Đúng khuôn mặt:** Nhảy sang `STATE_ACTION`, gọi `playWavFromFS("/pass.wav")` -> Gọi Relay -> Lặp về `IDLE`.
    - **Sai khuôn mặt (Dưới 3 lần):** Gọi `playWavFromFS("/fail.wav")` -> `STATE_WAKE`.
    - **Sai khuôn mặt (Trên 3 lần):** Gọi `playWavFromFS("/alarm.wav")` -> `playWavFromFS("/cooldown.wav")` -> Đưa vào `STATE_COOLDOWN`.

### [MODIFY] `i2s_audio.h`
- **Hàm giải mã WAV:** Thêm `#include <FS.h>` và một hàm mạnh mẽ `void playWavFromFS(const char* filepath)` thực hiện các công việc:
  - Mở File stream.
  - Bỏ qua 44-byte Header của file (.wav format).
  - Tích luỹ từng đoạn 1024-byte buffer và đẩy qua `i2s_write`.
  - Tự động đóng File khi đọc hết.

## Tương tác người dùng
> [!IMPORTANT]  
> Các định dạng file bắt buộc phải chuẩn xác 16000Hz (16kHz), 16-bit, Mono do code I2S hiện tại được thiết kế như vậy. Nếu mẫu âm độ mượt cao hơn (44.1kHz), chip DAC MAX98357A sẽ kêu xèo xèo. Bạn đã ném các file WAV đúng chuẩn chưa?

*Hãy xem bản kế hoạch trên, nếu bạn đồng ý, tôi sẽ tiến hành chèn code!*
