#ifndef __RGB_H
#define __RGB_H

#include "tim.h"

#define RGB_RED 0xff0000
#define RGB_ORANGE 0xff8000
#define RGB_YELLOW 0xffff00
#define RGB_LIGHTGREEN 0x80ff00
#define RGB_GREEN 0x00ff00
#define RGB_CYAN 0x00ffff
#define RGB_LIGHTBLUE 0x0080ff
#define RGB_BLUE 0x0000ff
#define RGB_PURPLE 0x7f00ff
#define RGB_MAGENTA 0xff00ff
#define RGB_WHITE 0xffffff
#define RGB_GREY 0x808080
#define RGB_BLACK 0x000000


void RGB_SetColor(uint32_t color);
void RGB_Start(void);
void RGB_Stop(void);
#endif
