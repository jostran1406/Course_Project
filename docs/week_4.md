# BÁO CÁO TIẾN ĐỘ - TUẦN 4
**Nội dung:** Lập trình nhúng đọc dữ liệu cảm biến đo nồng độ cồn (MQ-3) và xác thực vân tay (AS608)

---

## 1. Kết quả đấu nối phần cứng
- **Vi điều khiển:** ESP32 Dev Module.
- **Cảm biến MQ-3 (Đo cồn):** Nối chân Analog `AO` vào `GPIO 34` (Hỗ trợ đọc ADC 12-bit).
- **Cảm biến AS608 (Vân tay):** Giao tiếp qua cổng phần cứng UART2 (`RX2 - GPIO 16`, `TX2 - GPIO 17`).

---

## 2. Kết quả lập trình Firmware & Thu thập dữ liệu
1. **Module Cồn (MQ-3):**
   - Lập trình đọc tín hiệu điện áp từ chân ADC của ESP32.
   - Xây dựng hàm quy đổi dải điện áp sang đơn vị `mg/L` nồng độ cồn trong hơi thở.
   - Tích hợp bộ lọc nhiễu cơ bản để loại bỏ tín hiệu sai lệch khi ở môi trường không khí sạch (`< 0.02 mg/L`).

2. **Module Vân tay (AS608):**
   - Tích hợp thành công thư viện `Adafruit Fingerprint Sensor Library`.
   - Lập trình hàm `getFingerprintID()` thực hiện quy trình quét và tìm kiếm nhanh mã ID vân tay (`FP_001`, `FP_002`,...).

---

## 3. Nhật ký kiểm thử trên Serial Monitor (Test Case phần cứng)
- **Trường hợp 1 (Trạng thái môi trường sạch):**
  - Chỉ số cồn đo được: `0.000 mg/L` -> Trạng thái: Bình thường.
- **Trường hợp 2 (Thử nghiệm hơi cồn kết hợp quét vân tay ID #1):**
  - Chỉ số cồn đo được: `0.325 mg/L`.
  - Phản hồi từ cảm biến vân tay: `Xác thực Vân tay thành công! ID: FP_001`.