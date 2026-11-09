#include <Arduino.h>
#include <Adafruit_Fingerprint.h>

#define MQ3_PIN 34          // Chân Analog ADC (GPIO 34) đọc cảm biến nồng độ cồn MQ-3
#define FP_RX_PIN 16        // Chân RX2 (GPIO 16) nối với chân TX của cảm biến vân tay AS608
#define FP_TX_PIN 17        // Chân TX2 (GPIO 17) nối với chân RX của cảm biến vân tay AS608

// Khởi tạo UART2 giao tiếp phần cứng với cảm biến vân tay
HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

// ĐỌC VÀ QUY ĐỔI NỒNG ĐỘ CỒN TỪ MQ-3 (mg/L)
float readAlcoholLevel() {
    int analogValue = analogRead(MQ3_PIN);
    // Chuyển đổi giá trị ADC 12-bit (0 - 4095) của ESP32 sang điện áp (0V - 3.3V)
    float voltage = (analogValue / 4095.0) * 3.3; 
    
    // Công thức quy đổi tham chiếu từ điện áp sang nồng độ cồn trong hơi thở (mg/L)
    float mgL = (voltage - 0.4) * 0.75; 
    
    // Lọc nhiễu tín hiệu môi trường không khí sạch
    if (mgL < 0.02) {
        mgL = 0.0;
    }
    return mgL;
}

// QUÉT VÀ NHẬN DIỆN MÃ VÂN TAY TỪ AS608
int getFingerprintID() {
    uint8_t p = finger.getImage();
    if (p != FINGERPRINT_OK) return -1; // Chưa có ngón tay đặt lên cảm biến

    p = finger.image2Tz();
    if (p != FINGERPRINT_OK) return -1;

    p = finger.fingerFastSearch();
    if (p != FINGERPRINT_OK) return -1; // Không khớp với vân tay đã lưu trong bộ nhớ

    // Trả về ID của vân tay nếu quét thành công (Ví dụ: ID 1 tương ứng FP_001)
    return finger.fingerID;
}

// HÀM 3: KHỞI TẠO HỆ THỐNG (SETUP)
void setup() {
    // Khởi tạo Serial Monitor tốc độ 115200 để debug
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("   KHOI TAO HE THONG NHUNG - TUAN 4");

    // Cấu hình phân giải ADC 12-bit cho ESP32
    analogReadResolution(12);
    pinMode(MQ3_PIN, INPUT);

    // Khởi tạo kết nối UART2 với cảm biến vân tay AS608 (Baudrate chuẩn: 57600)
    mySerial.begin(57600, SERIAL_8N1, FP_RX_PIN, FP_TX_PIN);
    finger.begin(57600);

    if (finger.verifyPassword()) {
        Serial.println("[OK] Ket noi cam bien van tay AS608 thanh cong!");
    } else {
        Serial.println("[ERROR] Khong tim thay cam bien AS608! Kiem tra lai day noi.");
    }
}

// HÀM 4: VÒNG LẶP CHÍNH (LOOP)
void loop() {
    float alcohol = readAlcoholLevel();
    int fp_id = getFingerprintID();

    // Chỉ in kết quả ra Serial khi phát hiện nồng độ cồn hoặc có người quét vân tay
    if (fp_id != -1 || alcohol > 0.0) {
        Serial.println("\n------------------------------------------");
        Serial.print("Chi so nong do con thu thap: ");
        Serial.print(alcohol, 3);
        Serial.println(" mg/L");

        if (fp_id != -1) {
            Serial.print("Xac thuc Van tay thanh cong! ID: FP_00");
            Serial.println(fp_id);
        } else {
            Serial.println("Canh bao: Chua xac thuc duoc van tay doi tuong!");
        }
        Serial.println("------------------------------------------");
    }

    // Tần số lấy mẫu cảm biến (0.5 giây / lần)
    delay(500);
}