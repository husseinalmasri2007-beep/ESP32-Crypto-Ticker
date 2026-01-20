/*
 * Project: ESP32 Crypto Ticker v1.0
 * Author: Hussein Almasri
 * Hardware: Freenove ESP32 Kit (ESP32-WROVER + Keypad + I2C LCD)
 * Description: Fetches live crypto prices via CoinGecko API over HTTPS.
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ==========================================
//  EDIT THIS WITH YOUR WI-FI INFO 
// ==========================================
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
// ==========================================

// --- LCD SETTINGS ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- KEYPAD SETTINGS ---
const byte ROWS = 4;
const byte COLS = 4;
char hexaKeys[ROWS][COLS] = {
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};

byte rowPins[ROWS] = {32, 33, 25, 26};
byte colPins[COLS] = {27, 14, 12, 13};
Keypad customKeypad = Keypad(makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS);

void setup() {
Serial.begin(115200);

// 1. start LCD
Wire.begin(21, 22);
lcd.init();
lcd.backlight();

// 2. start Wi-Fi
lcd.setCursor(0, 0);
lcd.print("Connecting...");
WiFi.begin(ssid, password);

// wait for connection
while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.print(".");
}

lcd.clear();
lcd.print("Wi-Fi Connected!");
delay(1000);
lcd.clear();
lcd.print("A=BTC B=ETH");
lcd.setCursor(0,1);
lcd.print("C=SOL D=DOGE");
}

void loop() {
char key = customKeypad.getKey();

if (key) {
if (key == 'A') getCryptoPrice("bitcoin", "BTC");
if (key == 'B') getCryptoPrice("ethereum", "ETH");
if (key == 'C') getCryptoPrice("solana", "SOL");
if (key == 'D') getCryptoPrice("dogecoin", "DOGE");
}
}

// function to fetch price from CoinGecko
void getCryptoPrice(String coinId, String symbol) {
if(WiFi.status() == WL_CONNECTED){
lcd.clear();
lcd.print("Fetching " + symbol + "...");

HTTPClient http;
// we use the CoinGecko free API
String url = "https://api.coingecko.com/api/v3/simple/price?ids=" + coinId + "&vs_currencies=usd";

http.begin(url);
int httpCode = http.GET();

if (httpCode > 0) {
String payload = http.getString();

// parse the JSON data
JsonDocument doc;
deserializeJson(doc, payload);
float price = doc[coinId]["usd"];

// show on Screen
lcd.clear();
lcd.setCursor(0,0);
lcd.print(symbol + " Price (USD):");
lcd.setCursor(0,1);
lcd.print("$");
lcd.print(price);
}
else {
lcd.clear();
lcd.print("Error Fetching");
}
http.end();
}
}