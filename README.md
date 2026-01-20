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
**Parsing Web Data on Embedded Systems:**
The CoinGecko API returns raw JSON data, which can be memory-intensive for a microcontroller to process compared to a desktop computer.
* **Solution:** Implemented the `ArduinoJson` library to efficiently deserialize the HTTP payload. The code specifically targets and extracts only the floating-point `usd` price data, discarding the unused JSON overhead to optimize the ESP32's stack memory usage.

## 📦 Libraries Used
* `WiFi.h` - Network connectivity
* `HTTPClient.h` - API requests
* `ArduinoJson` - JSON parsing
* `LiquidCrystal_I2C` - Display driver
* `Keypad` - Matrix input driver

## 📸 Demo
![My Project Demo](https://github.com/user-attachments/assets/28d9a369-7d4b-46fd-b5b4-05251022d0fa)


