#ifndef DISPLAY_H
#define DISPLAY_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

void Display_Init(void);
void Display_Refresh(void);
void Display_Clear(void);
void OutChar(char c);
void OutString(char *pt);
void OutUDec(uint32_t n);
void OutUFix(uint32_t number);

#ifdef __cplusplus
}
#endif
#endif