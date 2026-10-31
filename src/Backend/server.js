const express = require('express');
const cors = require('cors');
const db = require('./db');

const app = express();

app.use(cors());
app.use(express.json());

// 1. API NHẬN DỮ LIỆU TỪ THIẾT BỊ IOT QUA WI-FI

app.post('/api/iot/measurement', async (req, res) => {
  try {
    const { fingerprint_code, alcohol_level, ma_can_bo } = req.body;

    // Tìm mã công dân từ mã vân tay
    const [rows] = await db.query(
      'SELECT ma_cong_dan FROM CongDan WHERE fingerprint_code = ?', 
      [fingerprint_code]
    );

    if (rows.length === 0) {
      return res.status(444).json({ 
        success: false, 
        message: 'Không tìm thấy hồ sơ vân tay tương ứng' 
      });
    }

    const ma_cong_dan = rows[0].ma_cong_dan;
    const is_vi_pham = alcohol_level > 0.0;

    // Ghi lịch sử kiểm tra
    const [resultKiemTra] = await db.query(
      'INSERT INTO LichSuKiemTra (ma_cong_dan, ma_can_bo, chi_so_c_on, is_vi_pham) VALUES (?, ?, ?, ?)',
      [ma_cong_dan, ma_can_bo || 'CB01', alcohol_level, is_vi_pham]
    );

    const ma_kiem_tra = resultKiemTra.insertId;
    let detailViPham = null;

    // Nếu vi phạm, tự động tính mức phạt và ghi bản ghi vi phạm
    if (is_vi_pham) {
      let muc_vi_pham = 'Mức 1';
      let so_tien_phat = 7000000;

      if (alcohol_level > 0.25 && alcohol_level <= 0.4) {
        muc_vi_pham = 'Mức 2';
        so_tien_phat = 17000000;
      } else if (alcohol_level > 0.4) {
        muc_vi_pham = 'Mức 3';
        so_tien_phat = 35000000;
      }

      await db.query(
        'INSERT INTO BangHiViPham (ma_kiem_tra, muc_vi_pham, so_tien_phat) VALUES (?, ?, ?)',
        [ma_kiem_tra, muc_vi_pham, so_tien_phat]
      );

      detailViPham = { muc_vi_pham, so_tien_phat };
    }

    res.json({
      success: true,
      message: 'Ghi nhận kết quả kiểm tra thành công',
      data: { 
        ma_kiem_tra, 
        ma_cong_dan, 
        alcohol_level, 
        is_vi_pham, 
        detailViPham 
      }
    });

  } catch (error) {
    console.error(error);
    res.status(500).json({ success: false, message: 'Lỗi máy chủ' });
  }
});

// 2. API LẤY DANH SÁCH VI PHẠM CHO WEB DASHBOARD

app.get('/api/violations', async (req, res) => {
  try {
    const query = `
      SELECT 
        v.ma_vi_pham, 
        c.ho_ten, 
        c.cccd, 
        k.chi_so_c_on, 
        v.muc_vi_pham, 
        v.so_tien_phat, 
        k.thoi_gian, 
        v.trang_thai_xu_ly 
      FROM BangHiViPham v
      JOIN LichSuKiemTra k ON v.ma_kiem_tra = k.ma_kiem_tra
      JOIN CongDan c ON k.ma_cong_dan = c.ma_cong_dan
      ORDER BY k.thoi_gian DESC
    `;

    const [rows] = await db.query(query);
    res.json({ success: true, data: rows });

  } catch (error) {
    res.status(500).json({ success: false, message: 'Lỗi truy vấn CSDL' });
  }
});

// 3. API ĐĂNG NHẬP CÁN BỘ

app.post('/api/auth/login', async (req, res) => {
  try {
    const { ten_dang_nhap, mat_khau } = req.body;
    
    const [rows] = await db.query(
      'SELECT ma_can_bo, ho_ten, chuc_vu FROM CanBo WHERE ten_dang_nhap = ? AND mat_khau = ?',
      [ten_dang_nhap, mat_khau]
    );

    if (rows.length > 0) {
      res.json({ success: true, user: rows[0] });
    } else {
      res.status(401).json({ success: false, message: 'Tài khoản hoặc mật khẩu không đúng' });
    }
  } catch (error) {
    res.status(500).json({ success: false, message: 'Lỗi xác thực hệ thống' });
  }
});

// KHỞI CHẠY SERVER

const PORT = process.env.PORT || 5000;
app.listen(PORT, () => console.log(`Server Backend running on port ${PORT}`));
