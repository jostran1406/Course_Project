# BÁO CÁO TIẾN ĐỘ - TUẦN 7
**Nội dung:** Tích hợp toàn hệ thống, thử nghiệm liên hoàn (End-to-End) và đánh giá hiệu năng

---

## 1. Kiến trúc luồng dữ liệu tích hợp
Luồng dữ liệu khép kín từ thiết bị nhúng đến giao diện quản lý:
`Cảm biến (MQ-3 + AS608)` -> `ESP32` -> `Wi-Fi (HTTP POST JSON)` -> `Node.js / Express API` -> `MySQL Database` -> `Web Dashboard`

---

## 2. Kết quả chạy kịch bản kiểm thử (Test Cases)

| Mã TC | Kịch bản kiểm thử | Đầu vào (`fingerprint_code`, `alcohol_level`) | Kết quả thực tế | Đánh giá |
|---|---|---|---|---|
| **TC_01** | Người lái xe không có nồng độ cồn | `FP_003`, `0.00` | Lưu lịch sử kiểm tra, không phát sinh bản ghi phạt | **PASS** |
| **TC_02** | Vi phạm nồng độ cồn Mức 1 | `FP_001`, `0.15` | Khớp hồ sơ `CD001`, tạo vi phạm Mức 1 (7.000.000 VNĐ) | **PASS** |
| **TC_03** | Vi phạm nồng độ cồn Mức 2 | `FP_002`, `0.32` | Khớp hồ sơ `CD002`, tạo vi phạm Mức 2 (17.000.000 VNĐ) | **PASS** |
| **TC_04** | Vi phạm nồng độ cồn Mức 3 | `FP_004`, `0.55` | Khớp hồ sơ `CD004`, tạo vi phạm Mức 3 (35.000.000 VNĐ) | **PASS** |
| **TC_05** | Mã vân tay chưa đăng ký | `FP_999`, `0.40` | Từ chối ghi nhận, không tạo bản ghi vi phạm giả | **PASS** |

---

## 3. Đánh giá hiệu năng hệ thống
- **Đọc cảm biến & nhận diện vân tay trên ESP32:** khoảng `1.0s – 1.5s`.
- **Truyền gói tin HTTP qua Wi-Fi & xử lý API:** khoảng `20ms – 80ms` (môi trường local) và `300ms – 800ms` (qua mạng Wi-Fi ESP32).
- **Cập nhật lên Web Dashboard:** tự động làm mới theo chu kỳ `3 giây`.
- **Tính nhất quán dữ liệu:** các bản ghi lịch sử và vi phạm liên kết đúng khóa ngoại trong MySQL.