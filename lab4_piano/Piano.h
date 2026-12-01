// Piano.h - 3-key piano input driver
// Keys are active-low buttons, internal pull-ups.
// Piano_In() returns a key code: 0 = none, 1 = key 1, 2 = key 2, 4 = key 3
#ifndef PIANO_H
#define PIANO_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void Piano_Init(void);
uint8_t Piano_In(void);

#ifdef __cplusplus
}
#endif
#endif
