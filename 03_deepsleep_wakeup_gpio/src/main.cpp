#include "driver/gpio.h"
#include <Arduino.h>

#define BUTTON_PIN_BITMASK (1ULL << GPIO_NUM_0)
const gpio_num_t outputpin = GPIO_NUM_16;

void setup() {
  pinMode(outputpin, OUTPUT);
  digitalWrite(outputpin, HIGH);
  delay(500);
  digitalWrite(outputpin, LOW);
  //
  // gpio_reset_pin(outputpin);

  esp_sleep_enable_ext1_wakeup(BUTTON_PIN_BITMASK, ESP_EXT1_WAKEUP_ANY_HIGH);
  esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_OFF);
  esp_deep_sleep_start();
}

void loop() {}
