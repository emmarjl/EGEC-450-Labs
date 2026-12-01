// Sound.c - timer-interrupt sine wave generator
// note frequency f = 10 MHz / (period * 32).
#include <Arduino.h>
#include "Sound.h"
#include "DAC.h"

#define SINE_SAMPLES 32
#define TIMER_HZ 10000000UL

static const uint8_t SineWave[SINE_SAMPLES] = {
  8, 9, 11, 12, 13, 14, 14, 15, 15, 15, 14,
  14, 13, 12, 11, 9, 8, 7, 5, 4, 3, 2,
  2, 1, 1, 1, 2, 2, 3, 4, 5, 7
};

// Timer ticks between samples for each note
// Lecture note table:
//   C 262 Hz -> 119.27 us -> 1193 ticks
//   E 330 Hz ->  94.70 us ->  947 ticks
//   G 392 Hz ->  79.72 us ->  797 ticks
static const uint32_t Periods[SOUND_COUNT] = {0, 1193, 947, 797};

static hw_timer_t *timer = NULL;
static volatile uint8_t index_ = 0;
static volatile uint8_t playing = 0;

void IRAM_ATTR Sound_ISR(void) {
  if (playing) {
    DAC_Out(SineWave[index_]);
    index_ = (index_ + 1) & (SINE_SAMPLES - 1);
  }
}

void Sound_Init(void) {
  DAC_Init();
  timer = timerBegin(TIMER_HZ);
  timerAttachInterrupt(timer, &Sound_ISR);
  timerAlarm(timer, Periods[SOUND_C], true, 0);
  timerStop(timer);
}

void Sound_Play(Note note) {
  if (note == SOUND_OFF) {
    playing = 0;
    timerStop(timer);
    DAC_Out(0);
  } else {
    timerAlarm(timer, Periods[note], true, 0);  // just change the period
    timerWrite(timer, 0); // restart count so the new alarm can't be missed
    index_ = 0;
    playing = 1;
    timerStart(timer);
  }
}
