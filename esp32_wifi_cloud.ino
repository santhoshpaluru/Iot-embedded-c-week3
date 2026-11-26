#include <WiFi.h>
#include <HTTPClient.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* API_KEY = "YOUR_THINGSPEAK_WRITE_KEY";

const int SENSOR_PIN = 34;
const unsigned long INTERVAL = 20000;
unsigned long lastSend = 0;

float readTemperature() {
  int raw = analogRead(SENSOR_PIN);
  float volts = raw * 3.3 / 4095.0;
  return volts * 100.0;
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected, IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  connectWiFi();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (millis() - lastSend >= INTERVAL) {
    lastSend = millis();

    float tempC = readTemperature();
    String url = "http://api.thingspeak.com/update?api_key=";
    url += API_KEY;
    url += "&field1=";
    url += String(tempC, 1);

    HTTPClient http;
    http.begin(url);
    int code = http.GET();
    Serial.print("Temp: ");
    Serial.print(tempC, 1);
    Serial.print(" C, HTTP response: ");
    Serial.println(code);
    http.end();
  }
}
