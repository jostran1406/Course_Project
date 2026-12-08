// Script kiểm thử liên hoàn (End-to-End API & Business Logic Test) - Tuần 7

const BASE_URL = process.env.API_URL || "http://localhost:5000/api/iot/measurement";

const testCases = [
    {
        id: "TC_01",
        name: "Đối tượng bình thường (Không có nồng độ cồn)",
        payload: {
            device_id: "ESP32_NODE_01",
            fingerprint_code: "FP_003",
            alcohol_level: 0.0,
            ma_can_bo: "CB01"
        }
    },
    {
        id: "TC_02",
        name: "Vi phạm Mức 1 (0.15 mg/L)",
        payload: {
            device_id: "ESP32_NODE_01",
            fingerprint_code: "FP_001",
            alcohol_level: 0.15,
            ma_can_bo: "CB01"
        }
    },
    {
        id: "TC_03",
        name: "Vi phạm Mức 2 (0.32 mg/L)",
        payload: {
            device_id: "ESP32_NODE_01",
            fingerprint_code: "FP_002",
            alcohol_level: 0.32,
            ma_can_bo: "CB01"
        }
    },
    {
        id: "TC_04",
        name: "Vi phạm Mức 3 (0.55 mg/L)",
        payload: {
            device_id: "ESP32_NODE_01",
            fingerprint_code: "FP_004",
            alcohol_level: 0.55,
            ma_can_bo: "CB01"
        }
    },
    {
        id: "TC_05",
        name: "Vân tay không tồn tại trong hệ thống",
        payload: {
            device_id: "ESP32_NODE_01",
            fingerprint_code: "FP_999",
            alcohol_level: 0.40,
            ma_can_bo: "CB01"
        }
    }
];

async function runIntegrationTest() {
    console.log("...............");
    console.log("   BẮT ĐẦU KIỂM THỬ LIÊN HOÀN HỆ THỐNG (TUẦN 7)");
    console.log("...............\n");

    const results = [];

    for (const tc of testCases) {
        console.log(`[${tc.id}] Đang chạy: ${tc.name}`);
        const startTime = performance.now();

        try {
            const response = await fetch(BASE_URL, {
                method: "POST",
                headers: { "Content-Type": "application/json" },
                body: JSON.stringify(tc.payload)
            });

            const latencyMs = (performance.now() - startTime).toFixed(2);
            const data = await response.json();

            console.log(`  -> HTTP Status : ${response.status}`);
            console.log(`  -> Độ trễ      : ${latencyMs} ms`);
            console.log(`  -> Phản hồi    : ${JSON.stringify(data)}`);

            results.push({
                id: tc.id,
                status: response.status,
                latencyMs: Number(latencyMs),
                ok: response.ok
            });
        } catch (error) {
            console.error(`  -> [LỖI KẾT NỐI]: ${error.message}`);
            results.push({
                id: tc.id,
                status: "ERROR",
                latencyMs: null,
                ok: false
            });
        }
        console.log("----------------------------------------------------------");
    }

    const validLatencies = results.filter(r => r.latencyMs !== null).map(r => r.latencyMs);
    if (validLatencies.length > 0) {
        const avgLatency = (validLatencies.reduce((a, b) => a + b, 0) / validLatencies.length).toFixed(2);
        console.log(`\nĐộ trễ trung bình qua API: ${avgLatency} ms`);
    }
    console.log("Hoàn tất kiểm thử. Hãy mở Web Dashboard để kiểm tra dữ liệu hiển thị.");
}

runIntegrationTest();