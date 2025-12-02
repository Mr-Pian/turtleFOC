#ifndef __BEEP_H
#define __BEEP_H

#include "tim.h"
#include "delay.h"

#define LC 262
#define LD 294
#define LE 330
#define LF 349
#define LG 392
#define LA 440
#define LB 494
#define MC 523

void BuzzerPlay(uint16_t frq);
void BuzzerQuiet(void);
void BuzzerStop(void);
void BuzzerStart(void);
void StartMusic(void);


#endif

