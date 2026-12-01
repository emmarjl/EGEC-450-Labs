// Sound.h - sound driver: plays a sine wave through the DAC using a timer ISR
#ifndef SOUND_H
#define SOUND_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum { SOUND_OFF = 0, SOUND_C, SOUND_E, SOUND_G, SOUND_COUNT } Note;

void Sound_Init(void);
void Sound_Play(Note note);   // SOUND_OFF silences the output

#ifdef __cplusplus
}
#endif
#endif
