// DAC.c - 4-bit binary-weighted DAC driver
// Bit 3 (MSB, 500 ohm) -> GPIO13   Bit 2 (1k) -> GPIO14
// Bit 1 (2k) -> GPIO27   Bit 0 (LSB, 4k) -> GPIO33
#include <Arduino.h>
#include "DAC.h"

static const uint8_t DacPins[4] = {33, 27, 14, 13};  // index = bit number

void DAC_Init(void) {
  for (int i = 0; i < 4; i++) {
    pinMode(DacPins[i], OUTPUT);
  }
  DAC_Out(0);
}

void DAC_Out(uint8_t data) {
  for (int i = 0; i < 4; i++) {
    digitalWrite(DacPins[i], (data >> i) & 0x01);
  }
}
