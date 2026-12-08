# BÁO CÁO TIẾN ĐỘ - TUẦN 6
**Nội dung:** Phát triển Web Dashboard quản lý và hiển thị vi phạm thời gian thực

---

## 1. Công nghệ và Kiến trúc Web Dashboard
- **Frontend Framework:** HTML5, CSS3, Bootstrap 5, FontAwesome icon.
- **Xử lý dữ liệu:** JavaScript (Fetch API) giao tiếp bất đồng bộ với Backend qua RESTful API.
- **Cơ chế thời gian thực:** Cơ chế Polling tự động làm mới sau mỗi 3000ms (3s) để bắt kịp các bản ghi vi phạm mới từ chốt kiểm tra IoT gửi về.

---

## 2. Các chức năng giao diện đã hoàn thiện
1. **Thẻ thống kê nhanh (Metric Cards):**
   - Đếm tổng lượt kiểm tra tại chốt.
   - Thống kê tổng số trường hợp phát hiện có cồn.
   - Ước tính tổng số tiền xử phạt theo khung quy định.
2. **Bảng quản lý vi phạm (Violations Data Table):**
   - Tự động hiển thị chi tiết: Họ tên đối tượng, CCCD, Nồng độ cồn đo được (mg/L), Mức xử phạt kèm màu sắc trực quan (Mức 1, 2, 3), Số tiền phạt quy đổi, Thời gian vi phạm và Trạng thái xử lý.

---

## 3. Kết quả đánh giá kiểm thử
- Giao diện đáp ứng tốt trên cả máy tính lẫn thiết bị di động (Responsive).
- Độ trễ hiển thị từ lúc Backend nhận gói tin IoT đến khi nổi bản ghi lên Dashboard trung bình dưới **3 giây**.
