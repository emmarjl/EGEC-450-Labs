// display.c - 4-digit seven-segment driver (74HC595 segments, 4 digit-select pins)
#include <Arduino.h>
#include "display.h"

#define PIN_SER    13
#define PIN_SRCLK  14
#define PIN_RCLK   33
static const uint8_t digitPins[4] = {25, 26, 27, 32}; // leftmost digit first
#define SEG_ACTIVE_LOW 1
#define DIGIT_ON  HIGH
#define DIGIT_OFF LOW

// bit0=a ... bit6=g, bit7=dp (595 QA..QH)
#define DP    0x80
#define DP_DIGIT 3 // dot between ones and tenths is DP4 on this display
#define BLANK 0x00
#define STAR  0x63
#define DASH  0x40
static const uint8_t font[10] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

static uint8_t buf[4];
static uint8_t cursor = 0;

void Display_Init(void) {
  pinMode(PIN_SER, OUTPUT); pinMode(PIN_SRCLK, OUTPUT); pinMode(PIN_RCLK, OUTPUT);
  for (int i = 0; i < 4; i++) { pinMode(digitPins[i], OUTPUT); digitalWrite(digitPins[i], DIGIT_OFF); }
  Display_Clear();
}

void Display_Clear(void) {
  for (int i = 0; i < 4; i++) buf[i] = BLANK;
  cursor = 0;
}

// OutChar: writes one character at the cursor, left to right.
// Supports 0-9 * - and '.'; '.' lights the decimal point of the previous digit.
// Any other character is shown as blank.
void OutChar(char c) {
  if (c == '.') { if (cursor > 0) buf[cursor - 1] |= DP; return; }
  if (cursor >= 4) return;
  if (c >= '0' && c <= '9') buf[cursor++] = font[c - '0'];
  else if (c == '*')        buf[cursor++] = STAR;
  else if (c == '-')        buf[cursor++] = DASH;
  else                      buf[cursor++] = BLANK;
}

// OutString: Input: NULL-terminated string. Clears the display, writes from the left,
// and drops characters beyond the fourth digit.
void OutString(char *pt) {
  Display_Clear();
  while (*pt) OutChar(*pt++);
}

// OutUDec: Input: 32-bit unsigned number. Output: right-justified decimal, no leading zeros.
// Values above 9999 do not fit on four digits and show "----".
void OutUDec(uint32_t n) {
  Display_Clear();
  if (n > 9999) { for (int i = 0; i < 4; i++) buf[i] = DASH; return; }
  int i = 3;
  do { buf[i--] = font[n % 10]; n /= 10; } while (n > 0);
}

// OutUFix: Input: fixed-point value with resolution 0.1 (number = value x 10).
// Output: right-justified, e.g. 753 shows 75.3. Values of 10000 or more show "*.*".
void OutUFix(uint32_t number) {
  Display_Clear();
  if (number >= 10000) { buf[2] = STAR; buf[3] = STAR; buf[DP_DIGIT] |= DP; return; }
  buf[3] = font[number % 10];
  uint32_t ip = number / 10;
  int i = 2;
  do { buf[i--] = font[ip % 10]; ip /= 10; } while (ip > 0);
  buf[DP_DIGIT] |= DP;
}

// Display_Refresh: call continuously. Non-blocking; shows one digit every 2 ms.
void Display_Refresh(void) {
  static uint8_t d = 0;
  static uint32_t last = 0;
  uint32_t now = micros();
  if (now - last < 2000) return;
  last = now;
  digitalWrite(digitPins[d], DIGIT_OFF);
  d = (d + 1) & 3;
  uint8_t out = buf[d];
#if SEG_ACTIVE_LOW
  out = ~out;
#endif
  digitalWrite(PIN_RCLK, LOW);
  shiftOut(PIN_SER, PIN_SRCLK, MSBFIRST, out);
  digitalWrite(PIN_RCLK, HIGH);
  digitalWrite(digitPins[d], DIGIT_ON);
}