// DAC.h - 4-bit binary-weighted DAC driver
#ifndef DAC_H
#define DAC_H
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void DAC_Init(void); // configure the 4 DAC pins as outputs, output 0
void DAC_Out(uint8_t data); // output low 4 bits of data (0-15)

#ifdef __cplusplus
}
#endif
#endif
