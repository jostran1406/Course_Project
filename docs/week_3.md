# BÁO CÁO TIẾN ĐỘ - TUẦN 3

**Nội dung:** Xây dựng Cơ sở dữ liệu MySQL và Lập trình Backend API

---

## 1. Kết quả cài đặt CSDL MySQL

* **Tên Database:** `DoAn_IoT_NongDoCon`
* **Cấu trúc hệ thống:** Gồm 04 bảng chính có liên kết ràng buộc (Foreign Key):
  * `CongDan`: Lưu trữ thông tin cá nhân và mã hóa vân tay.
  * `CanBo`: Quản lý tài khoản cán bộ thực thi nhiệm vụ.
  * `LichSuKiemTra`: Nhật ký quét nồng độ cồn từ thiết bị.
  * `BangHiViPham`: Ghi nhận các trường hợp vượt quá chỉ số cho phép.
* **Dữ liệu khởi tạo (Seed Data):**
  * Nạp thành công **04 hồ sơ công dân** giả lập kèm mã định danh vân tay (`FP_001` đến `FP_004`).
  * Cài đặt **01 tài khoản cán bộ** phục vụ thử nghiệm hệ thống.

---

## 2. Danh sách Endpoint RESTful API (Backend Node.js)

| STT | Phương thức | Đường dẫn API | Chức năng chi tiết | Ghi chú kỹ thuật |
| :---: | :---: | :--- | :--- | :--- |
| **1** | `POST` | `/api/iot/measurement` | Nhận kết quả từ Nút IoT nhúng | Tự động khớp mã vân tay, phân loại mức độ và tính tiền phạt |
| **2** | `GET` | `/api/violations` | Lấy danh sách vi phạm | Truy vấn kết hợp (JOIN) 3 bảng dữ liệu cho Web Dashboard |
| **3** | `POST` | `/api/auth/login` | Đăng nhập tài khoản cán bộ | Xác thực thông tin người dùng hệ thống |

---

## 3. Kịch bản kiểm thử API (Test Case)

### 🔹 Dữ liệu đầu vào từ thiết bị IoT (Request)

```json
{
  "fingerprint_code": "FP_001",
  "alcohol_level": 0.35,
  "ma_can_bo": "CB01"
}
```

### 🔹 Kết quả xử lý logic của Hệ thống

1. **Xác thực danh tính:** Tự động truy vấn khớp nối với hồ sơ công dân: `Nguyen Van A` (Mã: `CD001`).
2. **Xử lý vi phạm:** Phát hiện nồng độ cồn đạt `0.35` mg/L → Tự động xếp vào **Mức 2** với số tiền phạt hành chính là **17.000.000 VNĐ**.
3. **Tính đồng bộ:** Dữ liệu sau khi lưu được kiểm tra lập tức thông qua Endpoint `/api/violations` và hiển thị chính xác theo thời gian thực (Real-time).
