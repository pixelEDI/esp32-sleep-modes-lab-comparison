#include "credentials.h"
#include "esp_wifi.h"
#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>

const char *mqtt_topic = "mqttwakeup/status";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);
unsigned long lastPublishMs = 0;
const unsigned long publishIntervalMs = 10000;

void setup() {
  Serial.begin(115200);
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
  }

  mqtt.setServer(mqtt_server, 1883);

  esp_wifi_set_ps(WIFI_PS_NONE);

  // Modem-Sleep einschalten
  esp_wifi_set_ps(WIFI_PS_MIN_MODEM);
  // 81.5mA
}

void loop() {
  const unsigned long now = millis();

  if (WiFi.status() == WL_CONNECTED &&
      (now - lastPublishMs >= publishIntervalMs)) {
    if (mqtt.connect("esp32-modem-sleep", mqtt_user, mqtt_password)) {
      mqtt.publish(mqtt_topic, "modem sleep test");
      mqtt.disconnect();
      lastPublishMs = now;
    }
  }

  // Dazwischen nur messen (WIFI_PS_MIN_MODEM bleibt aktiv)
  delay(1000);
}
