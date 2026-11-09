#include <Arduino.h>
#include <Adafruit_Fingerprint.h>

#define FP_RX_PIN 16
#define FP_TX_PIN 17

HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

uint8_t idToEnroll = 1; // Chọn ID muốn đăng ký (Ví dụ: ID 1 tương ứng FP_001)

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    mySerial.begin(57600, SERIAL_8N1, FP_RX_PIN, FP_TX_PIN);
    finger.begin(57600);

    if (finger.verifyPassword()) {
        Serial.println("[OK] Da ket noi cam bien van tay AS608!");
    } else {
        Serial.println("[ERROR] Khong tim thay cam bien AS608!");
        while (1) { delay(1); }
    }
}

uint8_t getFingerprintEnroll(uint8_t id) {
    int p = -1;
    Serial.println("\n------------------------------------------");
    Serial.print("Dang tien hanh dang ky van tay cho ID #");
    Serial.println(id);
    Serial.println("Buoc 1: Hay dat ngon tay len cam biến...");

    // Chờ đặt ngón tay lần 1
    while (p != FINGERPRINT_OK) {
        p = finger.getImage();
        if (p == FINGERPRINT_NOFINGER) {
            // Đang chờ...
        } else if (p == FINGERPRINT_PACKETRECIEVEERR) {
            Serial.println("Loi truyen tin giao tiep");
        } else if (p == FINGERPRINT_IMAGEFAIL) {
            Serial.println("Loi hinh anh cam bien");
        }
        delay(200);
    }

    // Chuyển đổi ảnh lần 1 sang mẫu số 1
    p = finger.image2Tz(1);
    switch (p) {
        case FINGERPRINT_OK:
            Serial.println("[OK] Da doc xong anh lan 1!");
            break;
        default:
            Serial.println("[FAIL] Loi xu ly anh lan 1");
            return p;
    }

    Serial.println("Hay nhac ngón tay ra khoi cam bien...");
    delay(2000);
    p = 0;
    while (p != FINGERPRINT_NOFINGER) {
        p = finger.getImage();
    }

    Serial.println("\nBuoc 2: Dat lai CHINH NGON TAY DO mot lan nua...");
    // Chờ đặt ngón tay lần 2
    while (p != FINGERPRINT_OK) {
        p = finger.getImage();
        delay(200);
    }

    // Chuyển đổi ảnh lần 2 sang mẫu số 2
    p = finger.image2Tz(2);
    switch (p) {
        case FINGERPRINT_OK:
            Serial.println("[OK] Da doc xong anh lan 2!");
            break;
        default:
            Serial.println("[FAIL] Loi xu ly anh lan 2");
            return p;
    }

    // Tạo model từ 2 mẫu vừa quét
    Serial.print("Dang tao mau chuan cho ID #"); Serial.println(id);
    p = finger.createModel();
    if (p == FINGERPRINT_OK) {
        Serial.println("[OK] Khop mau van tay thanh cong!");
    } else {
        Serial.println("[FAIL] Hai lan quet khong khop nhau. Vui lòng thu lai!");
        return p;
    }

    // Lưu model vào bộ nhớ EEPROM của cảm biến theo ID
    p = finger.storeModel(id);
    if (p == FINGERPRINT_OK) {
        Serial.println("\n==========================================");
        Serial.print(" THANH CONG! Da luu van tay vao ID #");
        Serial.println(id);
        Serial.println("==========================================");
        return true;
    } else {
        Serial.println("[FAIL] Loi khi luu vao bo nho cam bien");
        return p;
    }
}

void loop() {
    // Tiến hành chạy quy trình đăng ký cho ID đã định nghĩa
    getFingerprintEnroll(idToEnroll);
    
    // Dừng lại sau khi đăng ký xong để tránh lặp lại liên tục
    while (true) {
        delay(1000);
    }
}