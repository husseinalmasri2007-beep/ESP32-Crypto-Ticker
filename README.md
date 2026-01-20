![IMG_8009-ezgif com-video-to-gif-converter (1)](https://github.com/user-attachments/assets/28d9a369-7d4b-46fd-b5b4-05251022d0fa)
# ESP32 WiFi Crypto Ticker 📈

A dedicated hardware IoT device that tracks live cryptocurrency prices via the CoinGecko API using an ESP32, I2C LCD, and Keypad interface.

## 🚀 Features
* **Live Data:** Fetches real-time prices for BTC, ETH, SOL, and DOGE.
* **Secure Connection:** Implements `WiFiClientSecure` to handle HTTPS handshakes on embedded hardware.
* **JSON Parsing:** Efficiently deserializes API payloads using ArduinoJson.
* **User Interface:** 4x4 Matrix Keypad for currency selection and 16x2 LCD for display.

## 🛠️ Hardware Stack
* **MCU:** ESP32-WROVER (Freenove Ultimate Starter Kit)
* **Display:** 1602 LCD (I2C interface)
* **Input:** 4x4 Membrane Keypad
* **Power:** 5V Rail via Extension Board
* **Connectivity:** WiFi (2.4GHz)

## 🔧 Engineering Challenges & Solutions
**The SSL/TLS Handshake:**
The ESP32 `HTTPClient` initially failed to connect to the CoinGecko API (`https://`) due to missing root certificates.
* **Solution:** Configured `WiFiClientSecure` with `setInsecure()` to allow the ESP32 to bypass strict chain verification for this specific non-critical data stream, ensuring reliable connection without manual certificate management.

## 📦 Libraries Used
* `WiFi.h` - Network connectivity
* `HTTPClient.h` - API requests
* `ArduinoJson` - JSON parsing
* `LiquidCrystal_I2C` - Display driver
* `Keypad` - Matrix input driver

## 📸 Demo
![My Project Demo](demo.gif)

## 🔮 Future Roadmap
* [ ] Migration from Super-Loop to **FreeRTOS** tasks.
* [ ] Designing a custom PCB shield in **KiCad** to replace the breadboard.
* [ ] Integration with **ROS2** for physical sentiment gauges.
