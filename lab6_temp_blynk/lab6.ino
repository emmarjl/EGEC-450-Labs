// EGEC 450 Lab 6 - Temperature acquisition with the Blynk IoT environment
// [1] Blynk, "Quickstart Device: Code Overview," Blynk Documentation. [Online]. 
// Available: https://docs.blynk.io/en/getting-started/what-do-i-need-to-blynk/quickstart-device-code-overview. Accessed: Dec. 12, 2026.
//[2] Blynk, "Send Data From Hardware To Blynk," Blynk Documentation. [Online]. 
// Available: https://docs.blynk.io/en/getting-started/how-to-display-any-sensor-data-in-blynk-app. Accessed: Dec. 12, 2026.
//[3] Blynk, "Keep your void loop() clean," Blynk Documentation (legacy platform). [Online].
// Available: https://docs.blynk.io/en/legacy-platform/legacy-articles/keep-your-void-loop-clean. Accessed: Dec. 12, 2026.
//[4] L. Peterson and B. Davie, "2.7 Wireless Networks," in Computer Networks: A Systems Approach, version 6.2-dev. [Online].
// Available: https://book.systemsapproach.org/direct/wireless.html. Accessed: Dec. 12, 2026.

#define BLYNK_TEMPLATE_ID   "TMPL2HjKcH3U4"
#define BLYNK_TEMPLATE_NAME "Lab6 Temperature"
#define BLYNK_AUTH_TOKEN    "fsl-PhA8dBaZf-tUawPdg2YQw7xPtfUC"
#define BLYNK_PRINT Serial

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "esp_timer.h"
#include "display.h"
#include "adc.h"

char ssid[] = "El Wee Fee";
char pass[] = "Y0H@blopoquit0:)!";

#define HEARTBEAT_PIN 4

volatile uint32_t Mailbox = 0;
volatile bool MailStatus = false;

BlynkTimer blynkTimer;

// Calibration points: ADC value and temperature in degrees F x10
static const int32_t ADC_1 = 721, T_1 = 720;
static const int32_t ADC_2 = 792, T_2 = 820;

// ADC_To_TempF10: Input: 12-bit ADC sample. Output: temperature in F x10 (resolution 0.1 F).
uint32_t ADC_To_TempF10(uint32_t adc) {
  int32_t t = T_1 + ((int32_t)adc - ADC_1) * (T_2 - T_1) / (ADC_2 - ADC_1);
  return (t < 0) ? 0 : (uint32_t)t;
}

// 10 Hz timer callback (runs in a task, so analogRead is safe)
static void sampleCallback(void *arg) {
  digitalWrite(HEARTBEAT_PIN, !digitalRead(HEARTBEAT_PIN));
  Mailbox = ADC_In();
  MailStatus = true;
}

// Called by BlynkTimer once per second: sends the latest temperature (F) to the gauge on V0.
void sendTemperature() {
  Blynk.virtualWrite(V0, ADC_To_TempF10(Mailbox) / 10.0);
}

void setup() {
  Serial.begin(115200);
  pinMode(HEARTBEAT_PIN, OUTPUT);
  Display_Init();
  ADC_Init();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  blynkTimer.setInterval(1000L, sendTemperature); // 1 Hz, so the Blynk servers are not spammed

  esp_timer_handle_t sampleTimer;
  esp_timer_create_args_t args = {};
  args.callback = &sampleCallback;
  args.name = "adc10hz";
  esp_timer_create(&args, &sampleTimer);
  esp_timer_start_periodic(sampleTimer, 100000); // 100 ms = 10 Hz
}

void loop() {
  Blynk.run();
  blynkTimer.run();
  Display_Refresh();
  if (MailStatus) { // 1. mailbox has new data
    uint32_t sample = Mailbox; // 2. read the sample
    MailStatus = false; // 3. clear the mailbox
    OutUFix(ADC_To_TempF10(sample)); // 4. convert, 5. display
  }
}
