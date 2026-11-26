# IoT & C Embedded Programming Internship - Week 3

Wireless IoT and displays.

## Contents
| Folder | Task | Board |
|---|---|---|
| `01_servo_serial_control` | Servo angle set from Serial Monitor | Arduino Uno |
| `02_lcd_i2c_display` | LM35 reading on 16x2 I2C LCD | Arduino Uno |
| `03_esp32_wifi_cloud` | ESP32 sends sensor data to ThingSpeak over WiFi | ESP32 |
| `04_esp32_mqtt_pubsub` | MQTT publish (temperature) and subscribe (LED ON/OFF) | ESP32 |
| `mini_project_weather_station` | BME280 + OLED + MQTT + live web dashboard | ESP32 |

## Libraries (Arduino IDE Library Manager)
- `LiquidCrystal I2C` (task 2)
- `PubSubClient` by Nick O'Leary (tasks 4 and mini project)
- `Adafruit SSD1306`, `Adafruit GFX Library`, `Adafruit BME280 Library`, `Adafruit Unified Sensor` (mini project)
- `Servo` is built in. ESP32 board support is installed through Boards Manager.

## Wiring
- Servo: signal pin 9, power 5V, GND
- LCD (I2C): SDA to A4, SCL to A5, VCC 5V, GND. Default address 0x27
- ESP32 tasks 3 and 4: LM35 output to GPIO 34, LM35 supply to VIN (5V), common GND. LED on GPIO 2 (on-board)
- Mini project: BME280 and OLED share I2C (SDA GPIO 21, SCL GPIO 22, 3.3V, GND). OLED address 0x3C, BME280 address 0x76

## Setup
1. Replace `YOUR_WIFI_NAME` and `YOUR_WIFI_PASSWORD` in the ESP32 sketches. Do not commit your real WiFi password to GitHub.
2. For ThingSpeak, create a channel with Field 1 and paste its Write API key into `esp32_wifi_cloud.ino`.
3. For MQTT, publish `ON` or `OFF` to `skillnexis/week3/esp32/led` from any MQTT client (for example the HiveMQ web client) to control the LED. The public HiveMQ broker is open to everyone, so change the topic prefix to something unique.
4. For the weather station, open `dashboard/index.html` in a browser while the ESP32 is running. If you change the topic in the firmware, change it in the dashboard too.

## Author
Paluru Santhosh - Skill Nexis Internship
