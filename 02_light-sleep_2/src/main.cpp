#include "esp_sleep.h"
#include <Arduino.h>

enum AppState { STATE_IDLE, STATE_MEASURE, STATE_SEND };

AppState state = STATE_IDLE;
int measurementCount = 0;

const gpio_num_t wakePin = GPIO_NUM_0;

void printState() {
  Serial.print("state: ");

  switch (state) {
  case STATE_IDLE:
    Serial.println("IDLE");
    break;
  case STATE_MEASURE:
    Serial.println("MEASURE");
    break;
  case STATE_SEND:
    Serial.println("SEND");
    break;
  }

  Serial.print("count: ");
  Serial.println(measurementCount);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode((int)wakePin, INPUT); // externer pulldown vorhanden

  Serial.println("setup einmalig");
}

void goToSleep() {
  Serial.println("-> gehe in light sleep, warte auf GPIO0 HIGH");
  Serial.flush();

  esp_sleep_enable_ext1_wakeup(1ULL << wakePin, ESP_EXT1_WAKEUP_ANY_HIGH);
  esp_light_sleep_start();

  Serial.println("-> aufgewacht durch GPIO");

  delay(500);
}

void loop() {
  printState();

  if (state == STATE_IDLE) {
    goToSleep();
    state = STATE_MEASURE;
  } else if (state == STATE_MEASURE) {
    Serial.println("messe...");
    measurementCount++;

    goToSleep();
    state = STATE_SEND;
  } else if (state == STATE_SEND) {
    Serial.println("sende...");
    Serial.println(measurementCount);

    goToSleep();
    state = STATE_IDLE;
  }

  Serial.println("----------------------");
}
