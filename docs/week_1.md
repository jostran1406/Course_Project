```
# BÁO CÁO TIẾN ĐỘ - TUẦN 1
**Nội dung:** Phân tích yêu cầu hệ thống, quy trình nghiệp vụ và sơ đồ Use Case

---

## 1. Yêu cầu hệ thống

### 1.1 Yêu cầu chức năng (Functional Requirements)
1. **Thu thập dữ liệu cảm biến:** Đọc chỉ số từ cảm biến nồng độ cồn.
2. **Xác thực vân tay:** Đọc mã định danh vân tay của người được kiểm tra.
3. **Liên kết hồ sơ:** Tự động ghép nối dữ liệu đo với hồ sơ cá nhân trong CSDL giả lập.
4. **Tạo bản ghi vi phạm:** Tự động khởi tạo bản ghi vi phạm nếu chỉ số vượt ngưỡng cấu hình.
5. **Tra cứu &amp; Hiển thị:** Cho phép cán bộ xem danh sách kiểm tra và vi phạm trên Web Dashboard.
6. **Lịch sử &amp; Phân quyền:** Lưu lịch sử đo, quản lý tài khoản đăng nhập cán bộ và ghi log hoạt động.

### 1.2 Yêu cầu phi chức năng &amp; Phạm vi
- **Dữ liệu thử nghiệm:** Sử dụng 10 - 20 hồ sơ giả lập (không dùng dữ liệu cá nhân thật hay VNeID).
- **Kết nối:** Truyền nhận dữ liệu qua kết nối WiFi thời gian thực.
- **Mục tiêu:** Giảm thao tác thủ công, tối ưu hóa tính chính xác trong ghi nhận vi phạm.

---

## 2. Quy trình nghiệp vụ đo và ghi nhận vi phạm
1. **Bước 1 (Đo nồng độ cồn):** Đối tượng thổi vào cảm biến -&gt; Vi điều khiển thu thập chỉ số nồng độ cồn và thời gian đo.
2. **Bước 2 (Kiểm tra ngưỡng):** Hệ thống so sánh chỉ số với ngưỡng vi phạm cấu hình.
3. **Bước 3 (Xác thực vân tay):** Nếu vi phạm, đối tượng đặt vân tay lên cảm biến để lấy mã định danh.
4. **Bước 4 (Khớp nối dữ liệu):** Dữ liệu được gửi lên Server qua WiFi để đối chiếu với CSDL giả lập.
5. **Bước 5 (Cập nhật Web):** Bản ghi vi phạm lưu vào MySQL và tự động hiển thị trên Web Dashboard.

---

## 3. Biểu đồ Use Case tổng quan

### Các Tác nhân (Actors)
- **Cán bộ kiểm tra:** Đăng nhập, tra cứu lịch sử, xem kết quả vi phạm.
- **Đối tượng kiểm tra:** Thực hiện thổi nồng độ cồn và quét vân tay.
- **Hệ thống nhúng (IoT Node):** Thu thập dữ liệu cảm biến và gửi gói tin qua WiFi.

### Mã nguồn Sơ đồ Mermaid
```mermaid
graph TD
    Actor_CanBo((Cán bộ kiểm tra))
    Actor_DoiTuong((Đối tượng kiểm tra))
    Actor_IoT((Hệ thống IoT Nhúng))

    Actor_DoiTuong --&gt;|Thổi cồn| UC1(Đo nồng độ cồn)
    Actor_DoiTuong --&gt;|Quét vân tay| UC2(Xác thực vân tay)
    
    Actor_IoT --&gt; UC1
    Actor_IoT --&gt; UC2
    Actor_IoT --&gt;|Gửi dữ liệu WiFi| UC3(Liên kết hồ sơ &amp; Tạo vi phạm)
    
    Actor_CanBo --&gt;|Đăng nhập| UC4(Quản lý hệ thống)
    Actor_CanBo --&gt;|Tra cứu| UC5(Xem lịch sử &amp; Vi phạm)

```