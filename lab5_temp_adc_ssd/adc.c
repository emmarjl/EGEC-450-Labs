// adc.c - ADC driver for the MCP9700 on GPIO34 (ADC1_CH6)
/* Espressif Systems, "ADC," Arduino-ESP32 2.0.14 Documentation. [Online]. 
Available: https://docs.espressif.com/projects/arduino-esp32/en/latest/api/adc.html. 
Accessed: Dec. 11, 2026.*/

#include <Arduino.h>
#include "adc.h"

#define ADC_PIN 34

void ADC_Init(void) {
  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);
  pinMode(ADC_PIN, INPUT);
}

uint32_t ADC_In(void) {
  return analogRead(ADC_PIN);
}