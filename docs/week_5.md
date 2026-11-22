# BÁO CÁO TIẾN ĐỘ - TUẦN 5
**Nội dung:** Truyền dữ liệu qua mạng Wi-Fi và Tự động khớp nối hồ sơ vi phạm

---

## 1. Kết quả tích hợp truyền thông Wi-Fi
- **Giao thức:** HTTP Client (POST method).
- **Thư viện sử dụng:** `WiFi.h`, `HTTPClient.h`, `ArduinoJson.h`.
- **Định dạng truyền:** Chuỗi JSON chứa mã thiết bị, mã vân tay quét được, chỉ số nồng độ cồn và mã cán bộ trực chốt.

---

## 2. Quy trình xử lý và Tự động khớp nối hồ sơ
1. **ESP32** ghi nhận chỉ số cồn từ MQ-3 và mã vân tay từ AS608.
2. Thiết bị tự động đóng gói JSON và bắn request `POST /api/iot/measurement` qua mạng Wi-Fi cục bộ.
3. **Backend API** tiếp nhận gói tin:
   - Truy vấn bảng `CongDan` dựa trên trường `fingerprint_code`.
   - Nếu nồng độ cồn > 0.0 mg/L: Tự động gắn cờ `is_vi_pham = true` và phân loại mức phạt (Mức 1, 2, 3) theo quy định.
   - Ghi đồng thời dữ liệu vào bảng `LichSuKiemTra` và bảng `BangHiViPham`.

---

## 3. Kết quả thử nghiệm và Đánh giá
- **Độ trễ truyền tải:** Thời gian từ lúc đặt vân tay đến khi CSDL ghi nhận thành công dao động từ **0.3s - 0.8s**.
- **Tính chính xác:** Khớp nối chính xác 100% hồ sơ công dân giả lập thông qua mã vân tay tương ứng mà không cần cán bộ nhập thủ công.