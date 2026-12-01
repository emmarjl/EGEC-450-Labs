// Piano.c - 3-key piano input driver
// Key 1 -> GPIO25, Key 2 -> GPIO26, Key 3 -> GPIO32
#include <Arduino.h>
#include "Piano.h"

static const uint8_t KeyPins[3] = {25, 26, 32};

void Piano_Init(void) {
  for (int i = 0; i < 3; i++) {
    pinMode(KeyPins[i], INPUT_PULLUP);
  }
}

uint8_t Piano_In(void) {
  uint8_t keys = 0;
  for (int i = 0; i < 3; i++) {
    if (digitalRead(KeyPins[i]) == LOW) { // pressed
      keys |= (1 << i);
    }
  }
  return keys;
}
