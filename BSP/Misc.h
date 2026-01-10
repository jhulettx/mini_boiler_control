/******************************************************************** 
 * File: Misc.h  
 * Author: Jeff Hulett
 * Comments:
 * Revision history: v1.00
 **********************************************************************/

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef XC_HEADER_TEMPLATE_H
#define	XC_HEADER_TEMPLATE_H

#include "../mcc_generated_files/pin_manager.h"

#include <xc.h> // include processor files - each processor file is guarded.
#include <stdbool.h>
#include <stdint.h>

//**************** DEFINITIONS *****************
#define pwr_led 1
#define OVER_TMP 8      // over temperature c°
#define on  1           // logic 1
#define off 0           // logic 0
//#define RATIO_TMR 20    // delay for checking sensor ratio
#define UNDER_TMP 10    // under temperature c°
#define DELAY_off 10    // PWM period "seconds"
#define STG2_CYCLE_DLY 60 // anti cycle delay for stage 2 "seconds"
#define STG2_DLY_ON 10   // delay stage 2 turn on to avoid current rush
//#define HYST    2        // hysteresis, temperature above or below current temp, stops relay bouncing 

//************ RAM ***********************
int Led[5] = { 1,2,3,4,5 };

uint8_t _start;     // start up flag

/**
  @Summary
    Turns LED's on and off to let user know a start or reset has occurred.

  @Description
    This routine turns on the front panel LED's on at a time then turns them
    off one at a time. 

  @Param
    None.

  @Returns
    None
 */
void Reset_Seq(void);

/**
  @Summary
    Turns selected LED on.

  @Description
   This function receives a number, checks the number with a switch case logic
 * and turns on the LED that matches the number received.
 *                  1 - Power LED
 *                  2 - Thermostat 'W' in LED
 *                  3 - Electric mode "LMC" LED
 *                  4 - Auto resettable hi limit
 *                  5 - Manual resettable hi limit 

  @Param
    LED number.

  @Returns
    None
 */
//void LedOn(int LED);
void LedOn(int Led);

/**
  @Summary
    Turns selected LED off. 

  @Description
   This function receives a number, checks the number with a switch case logic
 * and turns off the LED that matches the number received.
 *                  1 - Power LED
 *                  2 - Thermostat 'W' in LED
 *                  3 - Electric mode "LMC" LED
 *                  4 - Auto resettable hi limit
 *                  5 - Manual resettable hi limit  

  @Param
    LED number.

  @Returns
    None
 */
void LedOff(int LED);

#ifdef	__cplusplus
extern "C" {
#endif /* __cplusplus */

    // linkage so the functions can be used by the c code. 

#ifdef	__cplusplus
}
#endif /* __cplusplus */

#endif	/* XC_HEADER_TEMPLATE_H */

