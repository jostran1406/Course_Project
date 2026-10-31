<<<<<<< HEAD
# BÁO CÁO TUẦN 2: THIẾT KẾ HỆ THỐNG VÀ CƠ SỞ DỮ LIỆU

Trong tuần này, tiến độ chủ yếu tập trung vào việc thiết kế luồng dữ liệu (DFD) để xem dữ liệu chạy từ phần cứng lên Web như thế nào, và chốt các bảng cần thiết trong Cơ sở dữ liệu.

## 1. Sơ đồ Luồng Dữ liệu (DFD)

Chia hệ thống ra thành các bước xử lý cụ thể, từ lúc nhận dữ liệu thô ở cảm biến cho đến lúc lưu vào DB và hiển thị lên Dashboard.

```mermaid
graph TD
    Sub_IoT[Thiết bị IoT]
    Sub_CanBo[Cán bộ kiểm tra]

    P1((1.0 Đọc dữ liệu cảm biến))
    P2((2.0 Xác thực & Khớp hồ sơ))
    P3((3.0 Kiểm tra nồng độ cồn))
    P4((4.0 Quản lý Web Dashboard))

    D1[(D1: CongDan)]
    D2[(D2: LichSuKiemTra)]
    D3[(D3: BangGhiViPham)]

    Sub_IoT -->|Data Cồn + ID Vân tay| P1
    P1 -->|Dữ liệu thô| P2
    D1 -->|Lấy thông tin người dân| P2
    P2 -->|Dữ liệu đã định danh| P3
    P3 -->|Lưu kết quả đo| D2
    P3 -->|"Tạo bản ghi vi phạm (nếu có)"| D3
    
    Sub_CanBo -->|Thao tác trên Web| P4
    D2 -->|Lịch sử quét| P4
    D3 -->|Danh sách vi phạm| P4
    P4 -->|Hiển thị Dashboard| Sub_CanBo
```

---

## 2. Thiết kế Cơ sở Dữ liệu

### 2.1 Sơ đồ Thực thể Liên kết (ERD)
Mô tả mối quan hệ giữa các đối tượng trong hệ thống. Một người dân có thể quét nhiều lần, mỗi lần quét có thể sinh ra một bản ghi vi phạm nếu có cồn.

```mermaid
erDiagram
    CONG_DAN ||--o{ LICHSU_KIEMTRA : "thực hiện"
    CAN_BO ||--o{ LICHSU_KIEMTRA : "giám sát"
    LICHSU_KIEMTRA ||--o| BANGHI_VIPHAM : "phát sinh"
    CAN_BO ||--o{ LOG_HOATDONG : "thực hiện thao tác"

    CONG_DAN {
        string ma_cong_dan PK
        string ho_ten
        string cccd UK
        string fingerprint_code UK
        date ngay_sinh
        string dia_chi
    }

    CAN_BO {
        string ma_can_bo PK
        string ten_dang_nhap UK
        string mat_khau
        string ho_ten
        string chuc_vu
    }

    LICHSU_KIEMTRA {
        int ma_kiem_tra PK
        string ma_cong_dan FK
        string ma_can_bo FK
        datetime thoi_gian
        float chi_so_con
        boolean is_vi_pham
    }

    BANGHI_VIPHAM {
        int ma_vi_pham PK
        int ma_kiem_tra FK
        string muc_vi_pham
        decimal so_tien_phat
        string trang_thai_xu_ly
    }

    LOG_HOATDONG {
        int ma_log PK
        string ma_can_bo FK
        string hanh_dong
        datetime thoi_gian
    }
```
=======
# BÁO CÁO TUẦN 2: THIẾT KẾ HỆ THỐNG VÀ CƠ SỞ DỮ LIỆU

Trong tuần này, tiến độ chủ yếu tập trung vào việc thiết kế luồng dữ liệu (DFD) để xem dữ liệu chạy từ phần cứng lên Web như thế nào, và chốt các bảng cần thiết trong Cơ sở dữ liệu.

## 1. Sơ đồ Luồng Dữ liệu (DFD)

Chia hệ thống ra thành các bước xử lý cụ thể, từ lúc nhận dữ liệu thô ở cảm biến cho đến lúc lưu vào DB và hiển thị lên Dashboard.

```mermaid
graph TD
    Sub_IoT[Thiết bị IoT]
    Sub_CanBo[Cán bộ kiểm tra]

    P1((1.0 Đọc dữ liệu cảm biến))
    P2((2.0 Xác thực & Khớp hồ sơ))
    P3((3.0 Kiểm tra nồng độ cồn))
    P4((4.0 Quản lý Web Dashboard))

    D1[(D1: CongDan)]
    D2[(D2: LichSuKiemTra)]
    D3[(D3: BangGhiViPham)]

    Sub_IoT -->|Data Cồn + ID Vân tay| P1
    P1 -->|Dữ liệu thô| P2
    D1 -->|Lấy thông tin người dân| P2
    P2 -->|Dữ liệu đã định danh| P3
    P3 -->|Lưu kết quả đo| D2
    P3 -->|"Tạo bản ghi vi phạm (nếu có)"| D3
    
    Sub_CanBo -->|Thao tác trên Web| P4
    D2 -->|Lịch sử quét| P4
    D3 -->|Danh sách vi phạm| P4
    P4 -->|Hiển thị Dashboard| Sub_CanBo
```

---

## 2. Thiết kế Cơ sở Dữ liệu

### 2.1 Sơ đồ Thực thể Liên kết (ERD)
Mô tả mối quan hệ giữa các đối tượng trong hệ thống. Một người dân có thể quét nhiều lần, mỗi lần quét có thể sinh ra một bản ghi vi phạm nếu có cồn.

```mermaid
erDiagram
    CONG_DAN ||--o{ LICHSU_KIEMTRA : "thực hiện"
    CAN_BO ||--o{ LICHSU_KIEMTRA : "giám sát"
    LICHSU_KIEMTRA ||--o| BANGHI_VIPHAM : "phát sinh"
    CAN_BO ||--o{ LOG_HOATDONG : "thực hiện thao tác"

    CONG_DAN {
        string ma_cong_dan PK
        string ho_ten
        string cccd UK
        string fingerprint_code UK
        date ngay_sinh
        string dia_chi
    }

    CAN_BO {
        string ma_can_bo PK
        string ten_dang_nhap UK
        string mat_khau
        string ho_ten
        string chuc_vu
    }

    LICHSU_KIEMTRA {
        int ma_kiem_tra PK
        string ma_cong_dan FK
        string ma_can_bo FK
        datetime thoi_gian
        float chi_so_con
        boolean is_vi_pham
    }

    BANGHI_VIPHAM {
        int ma_vi_pham PK
        int ma_kiem_tra FK
        string muc_vi_pham
        decimal so_tien_phat
        string trang_thai_xu_ly
    }

    LOG_HOATDONG {
        int ma_log PK
        string ma_can_bo FK
        string hanh_dong
        datetime thoi_gian
    }
```
