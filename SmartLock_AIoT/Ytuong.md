TỔNG QUAN DỰ ÁN: HỆ THỐNG KHÓA THÔNG MINH AIOT ĐA PHƯƠNG THỨC

(Tích hợp Wake-word, Nhận diện khuôn mặt Offline và Quản lý năng lượng độc lập)



1\. Ý tưởng và Kiến trúc hoạt động của dự án

Dự án hướng tới việc xây dựng một hệ thống kiểm soát an ninh nhúng (Edge AI) hoạt động hoàn toàn offline, không phụ thuộc vào Internet. Thiết bị được thiết kế theo hướng module hóa (tách biệt khối trí tuệ nhân tạo và khối cơ bắp đóng/mở khóa) và tối ưu hóa năng lượng để có thể chạy độc lập bằng pin.



Luồng hoạt động thông minh (Smart Workflow):



Chế độ ngủ đông (IDLE): Nhằm tiết kiệm pin và giảm nhiệt, Camera được đưa vào trạng thái Deep Sleep. Màn hình TFT đóng vai trò như một trạm thời tiết, hiển thị thông số nhiệt độ/độ ẩm lấy từ cảm biến. Hệ thống liên tục chạy ngầm mô hình âm thanh để nghe lén từ khóa.



Chế độ Đánh thức (WAKE): Khi người dùng nói "Hey Boo", thiết bị nhận diện, phát câu chào qua Loa và lập tức cấp nguồn đánh thức Camera. Màn hình TFT chuyển sang chế độ hiển thị Video trực tiếp (Live Stream) để người dùng soi gương căn chỉnh khuôn mặt.



Chế độ Xử lý AI song song (Frame Sampling): Trong khi màn hình vẫn stream video mượt mà ở mức 10-15 FPS, hệ thống định kỳ "nhặt" một khung hình để đưa vào mạng Nơ-ron xử lý.



Chế độ Thực thi (ACTION): \* Nếu đúng khuôn mặt: Phát âm thanh báo "Pass", xuất tín hiệu an toàn ra "cổng chờ" để kích hoạt Relay mở khóa cửa.



Nếu sai 3 lần liên tiếp: Báo động xâm nhập, vô hiệu hóa toàn bộ Mic và Camera trong 15 phút (Cooldown Mode).



2\. Danh sách Linh kiện Phần cứng (BOM)

Hệ thống sử dụng tư duy thiết kế "cổng chờ" cách ly, đảm bảo an toàn tuyệt đối cho vi điều khiển khỏi dòng phóng ngược từ ổ khóa.



Khối Xử lý \& AI:



Vi điều khiển trung tâm: Module ESP32-S3-WROOM-1- Cam  ( bản N16R8: 16MB Flash, 8MB PSRAM) để đảm bảo không gian chạy đa luồng và đệm hình ảnh.



Camera: Module OV2640 



Khối Giao tiếp Đa phương tiện:



Hiển thị: Màn hình TFT LCD 1.54 (Sử dụng chip ST7789, giao tiếp SPI).



Đầu vào âm thanh: Trạm thu âm kỹ thuật số INMP441 (Giao tiếp I2S).



Đầu ra âm thanh: Module giải mã DAC MAX98357A (I2S) kèm Loa mini 3W-5W.



Cảm biến phụ: Module đo nhiệt độ, độ ẩm DHT11.



Khối Cổng chờ Thực thi:



Domino 3 chân (Terminal Block) đưa ra ngoài hộp dự án gồm: VCC, GND, Signal (3.3V).



Module Relay 1 kênh (Do người dùng/thợ lắp đặt tự chuẩn bị để nối từ cổng chờ vào ổ khóa vật lý).



3\. Nền tảng \& Framework Phần mềm

Dự án được xây dựng trên môi trường quen thuộc nhưng áp dụng các kỹ thuật lập trình nâng cao của hệ thống nhúng.



Môi trường Phát triển (IDE): Arduino IDE (C/C++).



Hệ điều hành thời gian thực: Tận dụng FreeRTOS tích hợp sẵn trong nhân ESP32 để chia đa tác vụ (Multitasking) trên 2 nhân CPU:



Core 1: Quản lý vòng lặp Stream Video bằng DMA ra màn hình TFT, vẽ giao diện UI, đọc mic và cảm biến.



Core 0: Chuyên trách làm tác vụ nặng là nhận khung hình và tính toán mô hình AI.



Thư viện cốt lõi (Libraries):



esp32-camera (Espressif): Khởi tạo và quản lý bộ nhớ ảnh từ OV2640, điều khiển sâu vào thanh ghi (Sleep Mode).



TFT\_eSPI (Bodmer): Thư viện đồ họa SPI mạnh nhất hiện nay, hỗ trợ DMA để kết xuất khung hình camera ra màn hình với FPS cao mà không ngốn CPU.



Sử dụng nền tảng edge impulse để train model và dùng eno engine và xuất dạng arduino library.

(Tùy chọn nâng cao) LVGL: Nếu muốn thiết kế giao diện hiển thị nhiệt độ/độ ẩm bo góc, mượt mà như các sản phẩm thương mại.

