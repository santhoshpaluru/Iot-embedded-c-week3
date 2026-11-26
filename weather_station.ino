#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_BME280.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* TOPIC_DATA = "skillnexis/week3/weather/data";

const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;
const unsigned long INTERVAL = 5000;
unsigned long lastRead = 0;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_BME280 bme;
WiFiClient wifiClient;
PubSubClient client(wifiClient);

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connecting to WiFi...");
  display.display();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void connectMqtt() {
  while (!client.connected()) {
    String clientId = "weather-" + String(random(0xffff), HEX);
    if (!client.connect(clientId.c_str())) {
      delay(2000);
    }
  }
}

void showReadings(float t, float h, float p) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Weather Station");
  display.println("---------------");
  display.print("Temp:     ");
  display.print(t, 1);
  display.println(" C");
  display.print("Humidity: ");
  display.print(h, 1);
  display.println(" %");
  display.print("Pressure: ");
  display.print(p, 0);
  display.println(" hPa");
  display.print("MQTT: ");
  display.println(client.connected() ? "online" : "offline");
  display.display();
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true) delay(1000);
  }
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  if (!bme.begin(0x76)) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("BME280 not found");
    display.display();
    while (true) delay(1000);
  }

  connectWiFi();
  client.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }
  if (!client.connected()) {
    connectMqtt();
  }
  client.loop();

  if (millis() - lastRead >= INTERVAL) {
    lastRead = millis();

    float t = bme.readTemperature();
    float h = bme.readHumidity();
    float p = bme.readPressure() / 100.0F;

    char payload[96];
    snprintf(payload, sizeof(payload),
             "{\"temp\":%.1f,\"hum\":%.1f,\"pres\":%.1f}", t, h, p);
    client.publish(TOPIC_DATA, payload);

    Serial.println(payload);
    showReadings(t, h, p);
  }
}
