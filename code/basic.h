#ifndef _BASIC_H__
#define _BASIC_H__

#define A_CIRCLE 200
#define MIM			 16


#include "headerfile.h"
#include "basic.h"

void led_show(uint8_t mode);
void key_scan();
void DISPLAY();
void step_angel(int angle,float speed);



#endif