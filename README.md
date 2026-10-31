# ĐỒ ÁN NGÀNH KỸ THUẬT MÁY TÍNH

**Tên đề tài:** Xây dựng hệ thống IoT tích hợp đo nồng độ cồn, xác thực vân tay và quản lý vi phạm giao thông
**Sinh viên thực hiện:** Trần Văn Kiên
**MSSV:** 23020822
**Ngành:** Kỹ thuật máy tính

---

## 1. Giới thiệu tổng quan
Hệ thống kết hợp phần cứng cảm biến IoT và nền tảng Web Dashboard nhằm tự động hóa quy trình kiểm tra nồng độ cồn và xác thực danh tính bằng vân tay. Dữ liệu được lưu trữ trực tiếp vào CSDL giả lập và hiển thị tức thời, giúp giảm bớt thao tác nhập liệu thủ công và hạn chế sai sót.

## 2. Kiến trúc hệ thống dự kiến
Cảm biến (MQ / Vân tay) -> STM32/ESP32 -> WiFi -> Backend/API -> MySQL -> Web Dashboard

## 3. Tiến độ thực hiện (8 tuần)
- **Tuần 1:** Phân tích yêu cầu, quy trình nghiệp vụ & Biểu đồ Use Case
- **Tuần 2:** Thiết kế kiến trúc, DFD & ERD CSDL
- **Tuần 3:** Xây dựng CSDL MySQL & Backend API
- **Tuần 4:** Lập trình nhúng cảm biến đo cồn & vân tay
- **Tuần 5:** Truyền dữ liệu qua WiFi & Khớp nối hồ sơ
- **Tuần 6:** Phát triển Web Dashboard quản lý
- **Tuần 7:** Tích hợp toàn hệ thống & Kiểm thử
- **Tuần 8:** Hoàn thiện báo cáo & Báo cáo đồ án
