// EGEC 450 Lab 5 - Temperature acquisition (MCP9700, ESP32, 4-digit seven-segment display)
#include <Arduino.h>
#include "esp_timer.h"
#include "display.h"
#include "adc.h"

#define DISPLAY_TEST 0 // 1: show a test number only
#define CALIBRATION_MODE 0 // 1: show raw ADC values; 0: final system
#define HEARTBEAT_PIN 4

volatile uint32_t Mailbox = 0;
volatile bool MailStatus = false;

// Calibration points: ADC value and temperature in degrees F x10
static const int32_t ADC_1 = 721, T_1 = 720; // measured (thermostat 72.0 F)
static const int32_t ADC_2 = 792, T_2 = 820; // estimated from the sensor slope

// ADC_To_TempF10: Input: 12-bit ADC sample. Output: temperature in F x10 (resolution 0.1 F)
uint32_t ADC_To_TempF10(uint32_t adc) {
  int32_t t = T_1 + ((int32_t)adc - ADC_1) * (T_2 - T_1) / (ADC_2 - ADC_1);
  return (t < 0) ? 0 : (uint32_t)t;
}

// 10 Hz timer callback
static void sampleCallback(void *arg) {
  digitalWrite(HEARTBEAT_PIN, !digitalRead(HEARTBEAT_PIN));
  Mailbox = ADC_In();
  MailStatus = true;
}

void setup() {
  Serial.begin(115200);
  pinMode(HEARTBEAT_PIN, OUTPUT);
  Display_Init();
  ADC_Init();
#if DISPLAY_TEST
  OutUFix(753);
#endif
#if !CALIBRATION_MODE
  esp_timer_handle_t timer;
  esp_timer_create_args_t args = {};
  args.callback = &sampleCallback;
  args.name = "adc10hz";
  esp_timer_create(&args, &timer);
  esp_timer_start_periodic(timer, 100000); // 100 ms = 10 Hz
#endif
}

void loop() {
  Display_Refresh();
#if DISPLAY_TEST
  return;
#endif
#if CALIBRATION_MODE
  static uint32_t last = 0;
  if (millis() - last >= 250) {
    last = millis();
    uint32_t s = ADC_In();
    OutUDec(s);
    Serial.println(s);
  }
#else
  if (MailStatus) {
    uint32_t sample = Mailbox;
    MailStatus = false;
    OutUFix(ADC_To_TempF10(sample));
  }
#endif
}