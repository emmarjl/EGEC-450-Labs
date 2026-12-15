// adc.h
#ifndef ADC_H
#define ADC_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
void ADC_Init(void); // configure GPIO34 (ADC1_CH6) for the MCP9700
uint32_t ADC_In(void);
#ifdef __cplusplus
}
#endif
#endif
