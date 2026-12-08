#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Adafruit_Fingerprint.h>

const char* ssid = "Tang3";
const char* password = "0964696670";

const char* serverApiUrl = "http://192.168.1.12:5000/api/iot/measurement";

#define MQ3_PIN 34
#define FP_RX_PIN 16
#define FP_TX_PIN 17

HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

// HÀM ĐỌC LỌC NHIỄU TRUNG BÌNH (20 MẪU) 
float readRawAlcohol() {
    long sum = 0;
    for (int i = 0; i < 20; i++) {
        sum += analogRead(MQ3_PIN);
        delay(10);
    }
    float voltage = ((float)sum / 20.0 / 4095.0) * 3.3;
    float mgL = (voltage - 0.4) * 0.75;
    if (mgL < 0.03) mgL = 0.0; // Lọc không khí sạch
    return mgL;
}

// HÀM THỰC HIỆN ĐỢT ĐO BẮT ĐỈNH (PEAK DETECTION) TRONG 4 GIÂY 
float capturePeakAlcohol() {
    Serial.println("\n[BẮT ĐẦU ĐO] Vui lòng thổi đều vào cảm biến trong 4 giây...");
    float peakValue = 0.0;
    unsigned long startTime = millis();

    while (millis() - startTime < 4000) { // Lấy mẫu đỉnh trong 4 giây thổi
        float currentVal = readRawAlcohol();
        if (currentVal > peakValue) {
            peakValue = currentVal; // Giữ lại giá trị lớn nhất
        }
        delay(100);
    }
    return peakValue;
}

void sendViolationToServer(String fp_code, float alcohol_level) {
    if (WiFi.status() != WL_CONNECTED) return;

    HTTPClient http;
    http.begin(serverApiUrl);
    http.addHeader("Content-Type", "application/json");

    StaticJsonDocument<200> doc;
    doc["device_id"] = "ESP32_NODE_01";
    doc["fingerprint_code"] = fp_code;
    doc["alcohol_level"] = alcohol_level;
    doc["ma_can_bo"] = "CB01";

    String requestBody;
    serializeJson(doc, requestBody);
    int httpResponseCode = http.POST(requestBody);

    if (httpResponseCode > 0) {
        Serial.println("[HTTP] Đã tự động lưu hồ sơ vi phạm lên Dashboard!");
    } else {
        Serial.printf("[HTTP] Lỗi kết nối: %d\n", httpResponseCode);
    }
    http.end();
}

void setup() {
    Serial.begin(115200);
    pinMode(MQ3_PIN, INPUT);
    analogReadResolution(12);

    mySerial.begin(57600, SERIAL_8N1, FP_RX_PIN, FP_TX_PIN);
    finger.begin(57600);

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
    Serial.println("\n[SẴN SÀNG] Hệ thống đã sẵn sàng cho lượt kiểm tra mới!");
}

void loop() {
    // Nhấn phím 's' trên Serial Monitor (hoặc có thể dùng 1 nút bấm cơ) để bắt đầu 1 lượt đo
    if (Serial.available() > 0 && Serial.read() == 's') {
        float finalAlcohol = capturePeakAlcohol();
        
        Serial.println("------------------------------------------");
        Serial.printf("KẾT QUẢ ĐO CHỐT: %.3f mg/L\n", finalAlcohol);

        // NHÁNH 1: KHÔNG VI PHẠM (0.00 mg/L)
        if (finalAlcohol == 0.0) {
            Serial.println(">> KẾT QUẢ: 0.00 mg/L - KHÔNG VI PHẠM.");
            Serial.println(">> ĐƯỢC PHÉP ĐI TIẾP (Không cần quét vân tay).");
            Serial.println("------------------------------------------\n");
            return;
        }

        // NHÁNH 2: CÓ CỒN -> XÁC ĐỊNH MỨC VÀ BẮT BUỘC QUÉT VÂN TAY
        String mucViPham = "";
        if (finalAlcohol <= 0.25) mucViPham = "MỨC 1";
        else if (finalAlcohol <= 0.4) mucViPham = "MỨC 2";
        else mucViPham = "MỨC 3 (KỊCH KHUNG)";

        Serial.printf(">> CẢNH BÁO VI PHẠM: %s (Nồng độ: %.3f mg/L)\n", mucViPham.c_str(), finalAlcohol);
        Serial.println(">> YÊU CẦU: Vui lòng đặt vân tay lên cảm biến để lập biên bản...");

        // Chờ đối tượng đặt vân tay (chờ tối đa 15 giây)
        unsigned long waitFp = millis();
        bool fpSuccess = false;

        while (millis() - waitFp < 15000) {
            if (finger.getImage() == FINGERPRINT_OK && 
                finger.image2Tz() == FINGERPRINT_OK && 
                finger.fingerFastSearch() == FINGERPRINT_OK) {
                
                String fp_code = "FP_00" + String(finger.fingerID);
                Serial.printf(">> XÁC THỰC THÀNH CÔNG: Mã %s\n", fp_code.c_str());
                
                // Tự động bắn dữ liệu lên máy chủ để lập biên bản
                sendViolationToServer(fp_code, finalAlcohol);
                fpSuccess = true;
                break;
            }
            delay(200);
        }

        if (!fpSuccess) {
            Serial.println(">> [HẾT GIỜ] Không quét được vân tay đối tượng vi phạm!");
        }
        Serial.println("------------------------------------------\n");
    }
}