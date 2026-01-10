/*********************************************************************
 * @File Name: Misc.c                                                *
 *********************************************************************/

#include "../mcc_generated_files/pin_manager.h"
#include "Misc.h"
#include "Errors.h"
#include "sk6812.h"
#include "../Application/Global.h"

extern GlobalControl global;

/****************************************************************
 * This function gets called at reset or start up               *
 ****************************************************************/
void Reset_Seq(void)
{
     _start = 1; // set start up flag  
    //** turn LED's on **
    LedOn(Led[0]);
    LedOn(Led[1]);
    LedOn(Led[2]);
    LedOn(Led[3]);
    LedOn(Led[4]);
    //** turn LED's off **
    LedOff(Led[4]);
    LedOff(Led[3]);
    LedOff(Led[2]);
    LedOff(Led[1]);
    LedOff(Led[0]);
    //** flash power LED twice **
    LedOn(Led[2]);
    LedOff(Led[2]);
    LedOn(Led[2]);
    LedOff(Led[2]);
    _start = 0; // end start up sequence, clear flag
}

/********************************************************************
 * Turns on selected LED's                                          *
 ********************************************************************/
void LedOn(int LED)
{
    switch(LED)
    {
        case 1:
            W_LED_SetHigh();
            break;
        case 2:
            EL_LED_SetHigh();
            break;
        case 3:
            SK6812B_SetLED(0, hGREEN);
            break;
        case 4:
            AUTO_HL_LED_SetHigh();
            break;
        case 5:
            MAN_HL_LED_SetHigh();
            break;
        default:
            break;
    } 
    if(_start)
    {
        global.ledToggleCounter = 300;      // 300ms delay reset
        while(global.ledToggleCounter){}; // wait for timer to expire        
    }
}

/********************************************************************
 * Turns off selected LED's                                         *
 ********************************************************************/
void LedOff(int LED)
{
    switch(LED)
    {
        case 1:
            W_LED_SetLow();
            break;
        case 2:
            EL_LED_SetLow();
            break;
        case 3:
            SK6812B_SetLED(0, hBLACK);
            break;
        case 4:
            AUTO_HL_LED_SetLow();
            break;
        case 5:
            MAN_HL_LED_SetLow();
            break;
        default:
            break;
    } 
    if(_start)
    {
        global.ledToggleCounter = 300;      // 300ms delay reset
        while(global.ledToggleCounter){}; // wait for timer to expire        
    }
}