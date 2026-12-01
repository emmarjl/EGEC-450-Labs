// Lab4_Piano.ino - 3-key digital piano with a 4-bit DAC
#include "DAC.h"
#include "Piano.h"
#include "Sound.h"

#define HEARTBEAT_PIN 2

void setup() {
  pinMode(HEARTBEAT_PIN, OUTPUT);
  Piano_Init();
  Sound_Init();
}

void loop() {
  static uint8_t last = 0xFF;
  static uint32_t lastBeat = 0;

  // heartbeat LED toggles every 500 ms
  if (millis() - lastBeat >= 500) {
    lastBeat = millis();
    digitalWrite(HEARTBEAT_PIN, !digitalRead(HEARTBEAT_PIN));
  }

  uint8_t keys = Piano_In();
  if (keys != last) { // only update the sound when the keys change
    last = keys;
    switch (keys) {
      case 1:  Sound_Play(SOUND_C);   break;
      case 2:  Sound_Play(SOUND_E);   break;
      case 4:  Sound_Play(SOUND_G);   break;
      default: Sound_Play(SOUND_OFF); break;  // none (or multiple) pressed
    }
  }
}