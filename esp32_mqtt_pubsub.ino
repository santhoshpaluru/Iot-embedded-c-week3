#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* TOPIC_TEMP = "skillnexis/week3/esp32/temperature";
const char* TOPIC_LED = "skillnexis/week3/esp32/led";

const int SENSOR_PIN = 34;
const int LED_PIN = 2;
const unsigned long INTERVAL = 5000;
unsigned long lastPublish = 0;

WiFiClient wifiClient;
PubSubClient client(wifiClient);

float readTemperature() {
  int raw = analogRead(SENSOR_PIN);
  float volts = raw * 3.3 / 4095.0;
  return volts * 100.0;
}

void onMessage(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();
  Serial.print("Received [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(msg);

  if (msg == "ON") digitalWrite(LED_PIN, HIGH);
  else if (msg == "OFF") digitalWrite(LED_PIN, LOW);
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi connected, IP: ");
  Serial.println(WiFi.localIP());
}

void connectMqtt() {
  while (!client.connected()) {
    String clientId = "esp32-" + String(random(0xffff), HEX);
    Serial.print("Connecting to MQTT broker... ");
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      client.subscribe(TOPIC_LED);
    } else {
      Serial.print("failed, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  connectWiFi();
  client.setServer(MQTT_BROKER, MQTT_PORT);
  client.setCallback(onMessage);
}

void loop() {
  if (!client.connected()) {
    connectMqtt();
  }
  client.loop();

  if (millis() - lastPublish >= INTERVAL) {
    lastPublish = millis();
    float tempC = readTemperature();
    char payload[16];
    snprintf(payload, sizeof(payload), "%.1f", tempC);
    client.publish(TOPIC_TEMP, payload);
    Serial.print("Published temperature: ");
    Serial.println(payload);
  }
}
