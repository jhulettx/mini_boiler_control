/*
 * lib_delay.c
 *
 *  Created on: Jun 10, 2021
 *      Author: Saheblal Bagwan
 */

#include "lib_delay.h"

uint32_t gMsTicks_u32 = 0;

void millis_isr()
{
    gMsTicks_u32++;
}
uint32_t millis()
{
    return gMsTicks_u32;
}

void delay(uint32_t waitTime_u32)
{
    waitTime_u32 = millis() + waitTime_u32;
    while (waitTime_u32 > millis())
    {
        ;
    }
}
