CREATE DATABASE IF NOT EXISTS DoAn_IoT_NongDoCon CHARACTER SET utf8mb4;
USE DoAn_IoT_NongDoCon;

CREATE TABLE CongDan (
    ma_cong_dan VARCHAR(20) PRIMARY KEY,
    ho_ten VARCHAR(100) NOT NULL,
    cccd VARCHAR(12) UNIQUE NOT NULL,
    fingerprint_code VARCHAR(50) UNIQUE NOT NULL,
    ngay_sinh DATE,
    dia_chi VARCHAR(200)
);

CREATE TABLE CanBo (
    ma_can_bo VARCHAR(20) PRIMARY KEY,
    ten_dang_nhap VARCHAR(50) UNIQUE NOT NULL,
    mat_khau VARCHAR(255) NOT NULL,
    ho_ten VARCHAR(100) NOT NULL,
    chuc_vu VARCHAR(50) DEFAULT 'Cán bộ CSGT'
);

CREATE TABLE LichSuKiemTra (
    ma_kiem_tra INT AUTO_INCREMENT PRIMARY KEY,
    ma_cong_dan VARCHAR(20),
    ma_can_bo VARCHAR(20),
    thoi_gian DATETIME DEFAULT CURRENT_TIMESTAMP,
    chi_so_c_on FLOAT NOT NULL,
    is_vi_pham BOOLEAN DEFAULT FALSE,
    FOREIGN KEY (ma_cong_dan) REFERENCES CongDan(ma_cong_dan),
    FOREIGN KEY (ma_can_bo) REFERENCES CanBo(ma_can_bo)
);

CREATE TABLE BangHiViPham (
    ma_vi_pham INT AUTO_INCREMENT PRIMARY KEY,
    ma_kiem_tra INT UNIQUE,
    muc_vi_pham VARCHAR(50) NOT NULL,
    so_tien_phat DECIMAL(12, 2) NOT NULL,
    trang_thai_xu_ly VARCHAR(50) DEFAULT 'Chưa xử lý',
    FOREIGN KEY (ma_kiem_tra) REFERENCES LichSuKiemTra(ma_kiem_tra)
);

INSERT INTO CongDan (ma_cong_dan, ho_ten, cccd, fingerprint_code, ngay_sinh, dia_chi) VALUES
('CD001', 'Nguyen Van A', '001098000001', 'FP_001', '1995-05-12', 'Cầu Giấy, Hà Nội'),
('CD002', 'Tran Thi B', '001098000002', 'FP_002', '1998-08-20', 'Đống Đa, Hà Nội'),
('CD003', 'Le Van C', '001098000003', 'FP_003', '1990-11-03', 'Thanh Xuân, Hà Nội'),
('CD004', 'Pham Van D', '001098000004', 'FP_004', '2001-02-14', 'Nam Từ Liêm, Hà Nội');

INSERT INTO CanBo (ma_can_bo, ten_dang_nhap, mat_khau, ho_ten, chuc_vu) VALUES
('CB01', 'canbo01', '123456', 'Trần Văn Kiên', 'Cán bộ tuần tra');