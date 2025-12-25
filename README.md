# ESP32 Smart Lock - RFID Demo

Dự án khóa thông minh sử dụng ESP32, RFID RC522, LCD I2C và kết nối với server qua HTTP/MQTT.

## 📋 Tính năng

- ✅ Quét và xác thực thẻ RFID
- ✅ Hiển thị trạng thái trên màn hình LCD 16x2
- ✅ Điều khiển khóa (mô phỏng bằng LED)
- ✅ Kết nối WiFi + MQTT để nhận lệnh từ xa (U/C/D)
- ✅ Đồng bộ danh sách thẻ qua HTTP
- ✅ Lưu trữ cache thẻ cục bộ (tối đa 5 thẻ)
- ✅ Gửi log lịch sử mở khóa lên server

## 🔧 Linh kiện phần cứng

### ESP32 DevKit v1
- Board: ESP32-WROOM-32

### RFID RC522
- **SDA** → GPIO5
- **RST** → GPIO27
- **SCK** → GPIO18
- **MISO** → GPIO19
- **MOSI** → GPIO23
- **3.3V** → 3.3V
- **GND** → GND

### LCD I2C 16x2
- **SDA** → GPIO21
- **SCL** → GPIO22
- **VCC** → 5V
- **GND** → GND

### LED
- **LED** → GPIO2 (Built-in LED trên ESP32)

## 📦 Yêu cầu phần mềm

### 1. Cài đặt Visual Studio Code
Tải và cài đặt từ: https://code.visualstudio.com/

### 2. Cài đặt PlatformIO IDE Extension (có thể xem trên youtube cho nhanh)
1. Mở VS Code
2. Vào **Extensions** (Ctrl+Shift+X)
3. Tìm kiếm "**PlatformIO IDE**"
4. Click **Install**
5. Khởi động lại VS Code

### 3. Driver USB-to-Serial cho ESP32
- **Windows**: Tải driver CP210x hoặc CH340 tùy theo chip USB trên board ESP32 (lên youtube xem là nhanh nhất, hãy thử tải CH340 trước)

## 🚀 Hướng dẫn chạy dự án

### Bước 1: Mở Project
1. Mở VS Code
2. Chọn **File** → **Open Folder**
3. Chọn thư mục `test` (thư mục chứa file `platformio.ini`)

### Bước 2: Cấu hình WiFi và Server
Mở file **`src/config.cpp`** và chỉnh sửa các thông số sau: (icon tam giác là bắt buộc đổi, cái khác cần thì mới đổi)

```cpp
// WiFi credentials
const char* WIFI_SSID = "TEN_WIFI_CUA_BAN";        // ⚠️ Thay bằng tên WiFi
const char* WIFI_PASSWORD = "MAT_KHAU_WIFI";       // ⚠️ Thay bằng mật khẩu WiFi

// Server configuration
const char* SERVER_IP = "192.168.1.100";           // ⚠️ Thay bằng IP của server
const int SERVER_PORT = 2701;                      // Port của server
const char* API_PREFIX = "/api/v1";

// MQTT configuration
const char* MQTT_BROKER = "broker.hivemq.com";     // MQTT broker
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "/iot/20251/mqtt/hedspi"; // Có thể đổi topic
```

**💡 Cách lấy IP của server:**
- Windows: Mở CMD và gõ `ipconfig`, xem địa chỉ IPv4
- Linux/Mac: Mở Terminal và gõ `ifconfig` hoặc `ip addr`

### Bước 3: Kết nối ESP32
1. Kết nối ESP32 với máy tính qua cáp USB
2. Kiểm tra cổng COM trong Device Manager (Windows) hoặc `/dev/ttyUSB*` (Linux)

### Bước 4: Build và Upload Code
#### Sử dụng PlatformIO Toolbar
1. Nhìn xuống thanh trạng thái (status bar) màu xanh ở dưới cùng
2. Click vào biểu tượng **✓** (Build) để biên dịch code
3. Click vào biểu tượng **→** (Upload) để nạp code vào ESP32

#### Hoặc sử dụng Terminal
```bash
# Build project
pio run

# Upload to ESP32
pio run --target upload

# Monitor Serial output
pio device monitor
```

### Bước 5: Xem Log Serial Monitor
1. Click vào biểu tượng **🔌** (Serial Monitor) trên thanh PlatformIO
2. Hoặc sử dụng lệnh: `pio device monitor`
3. Baud rate: **115200**

## 📱 Cấu trúc Project

```
test/
├── platformio.ini          # Cấu hình PlatformIO
├── include/                # Header files
│   ├── config.h           # Khai báo cấu hình
│   ├── constants.h        # Các hằng số
│   ├── display_manager.h  # Quản lý LCD
│   ├── http_client.h      # HTTP client
│   ├── led_controller.h   # Điều khiển LED
│   ├── lock_controller.h  # Điều khiển khóa
│   ├── mqtt_manager.h     # MQTT client
│   ├── rfid_manager.h     # RFID reader
│   ├── storage_manager.h  # Lưu trữ cache
│   ├── types.h           # Định nghĩa kiểu dữ liệu
│   └── wifi_manager.h     # Quản lý WiFi
├── src/                   # Source files
│   ├── main.cpp          # ⚠️ File chính
│   ├── config.cpp        # ⚠️ File cấu hình (CHỈNH SỬA TẠI ĐÂY)
│   ├── display_manager.cpp
│   ├── http_client.cpp
│   ├── led_controller.cpp
│   ├── lock_controller.cpp
│   ├── mqtt_manager.cpp
│   ├── rfid_manager.cpp
│   ├── storage_manager.cpp
│   └── wifi_manager.cpp
└── lib/                   # Thư viện tùy chỉnh (nếu có)
```

## 🔍 Troubleshooting

### 1. ESP32 không kết nối được
- Kiểm tra driver USB-to-Serial đã cài đúng chưa
- Thử cáp USB khác (một số cáp chỉ dùng để sạc)
- Nhấn giữ nút BOOT trên ESP32 khi upload

### 2. WiFi không kết nối được
- Kiểm tra lại SSID và password trong `src/config.cpp`
- ESP32 chỉ hỗ trợ WiFi 2.4GHz (không hỗ trợ 5GHz)
- Đảm bảo ESP32 và máy tính cùng mạng WiFi

### 3. RFID không đọc được thẻ
- Kiểm tra lại kết nối dây giữa RC522 và ESP32
- Module RC522 dùng nguồn **3.3V** (không dùng 5V)
- Đưa thẻ RFID gần module RC522 (khoảng cách < 5cm)

### 4. LCD không hiển thị
- Kiểm tra địa chỉ I2C của LCD (thường là 0x27 hoặc 0x3F)
- Chạy I2C scanner để tìm địa chỉ: https://playground.arduino.cc/Main/I2cScanner/
- Điều chỉnh biến trở trên module LCD để tăng độ tương phản

### 5. Lỗi biên dịch
```bash
# Xóa cache và build lại
pio run --target clean
pio run
```

## 📡 API Endpoints

### HTTP API
- **GET** `/api/v1/cards` - Lấy danh sách thẻ được phép
- **POST** `/api/v1/logs` - Gửi log mở khóa

### MQTT Commands
Subscribe topic: `/iot/20251/mqtt/hedspi`

Các lệnh:
- `U` - Unlock (mở khóa)
- `C` - Check status (kiểm tra trạng thái)
- `D` - Door status (trạng thái cửa)

## 🔗 Links tham khảo

- [PlatformIO Documentation](https://docs.platformio.org/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [MFRC522 Library](https://github.com/miguelbalboa/rfid)

---
