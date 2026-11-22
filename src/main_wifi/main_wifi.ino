#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Adafruit_Fingerprint.h>

 // 1. CẤU HÌNH KẾT NỐI WI-FI VÀ SERVER BACKEND
 const char* ssid = "Tang3";         
const char* password = "0964696670"; 

// Địa chỉ IP của máy tính chạy Node.js Backend (ví dụ: 192.168.1.15)
const char* serverApiUrl = "http://192.168.1.15:5000/api/iot/measurement";

 // 2. CẤU HÌNH CHÂN CẢM BIẾN
 #define MQ3_PIN 34
#define FP_RX_PIN 16
#define FP_TX_PIN 17

HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

 // 3. HÀM GỬI DỮ LIỆU ĐO LÊN SERVER QUA HTTP POST
 void sendMeasurementToServer(String fp_code, float alcohol_level) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[LỖI] Mất kết nối Wi-Fi!");
        return;
    }

    HTTPClient http;
    http.begin(serverApiUrl);
    http.addHeader("Content-Type", "application/json");

    // Đóng gói JSON payload
    StaticJsonDocument<200> doc;
    doc["device_id"] = "ESP32_NODE_01";
    doc["fingerprint_code"] = fp_code;
    doc["alcohol_level"] = alcohol_level;
    doc["ma_can_bo"] = "CB01"; // Mã cán bộ phụ trách chốt kiểm tra

    String requestBody;
    serializeJson(doc, requestBody);

    Serial.println("\n[HTTP] Đang gửi gói tin JSON lên máy chủ...");
    Serial.println(requestBody);

    int httpResponseCode = http.POST(requestBody);

    if (httpResponseCode > 0) {
        String response = http.getString();
        Serial.print("[HTTP] Phản hồi từ Server (Mã ");
        Serial.print(httpResponseCode);
        Serial.println("):");
        Serial.println(response);
    } else {
        Serial.print("[HTTP] Lỗi kết nối HTTP: ");
        Serial.println(httpResponseCode);
    }

    http.end();
}

 // 4. KHỞI TẠO HỆ THỐNG
 void setup() {
    Serial.begin(115200);
    delay(1000);

    pinMode(MQ3_PIN, INPUT);
    analogReadResolution(12);

    // Kết nối Cảm biến Vân tay
    mySerial.begin(57600, SERIAL_8N1, FP_RX_PIN, FP_TX_PIN);
    finger.begin(57600);

    // Kết nối Wi-Fi
    Serial.print("[WiFi] Đang kết nối tới: ");
    Serial.println(ssid);
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\n[WiFi] Đã kết nối thành công!");
    Serial.print("[WiFi] Địa chỉ IP ESP32: ");
    Serial.println(WiFi.localIP());
}

 // 5. VÒNG LẶP CHÍNH (QUY TRÌNH KIỂM TRA TỰ ĐỘNG)
 void loop() {
    // 1. Đọc nồng độ cồn
    int analogValue = analogRead(MQ3_PIN);
    float voltage = (analogValue / 4095.0) * 3.3;
    float alcohol = (voltage - 0.4) * 0.75;
    if (alcohol < 0.02) alcohol = 0.0;

    // 2. Quét vân tay
    uint8_t p = finger.getImage();
    if (p == FINGERPRINT_OK && finger.image2Tz() == FINGERPRINT_OK && finger.fingerFastSearch() == FINGERPRINT_OK) {
        int id = finger.fingerID;
        String fp_code = "FP_00" + String(id);

        Serial.println("\n......");
        Serial.print("Phát hiện vân tay ID: ");
        Serial.println(fp_code);
        Serial.print("Chỉ số cồn đo được: ");
        Serial.print(alcohol, 3);
        Serial.println(" mg/L");

        // 3. Tự động gửi gói tin lên máy chủ để khớp nối hồ sơ
        sendMeasurementToServer(fp_code, alcohol);
        Serial.println(".................");

        delay(3000); // Tạm dừng 3 giây tránh gửi lặp
    }

    delay(200);
}