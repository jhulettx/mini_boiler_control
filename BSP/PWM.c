/* 
 * File:   PWM.c
 * Author: loganbenda
 *
 * Created on May 10th, 2021, 2:04 PM
 */

//******************************************************************************
// PWM Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: The PWM Controller module meant for Electro Industries Boilers
// 
//******************************************************************************

//******************************************************************************
// Headers
//******************************************************************************
#include "PWM.h"
//#include "pps.h" //for redefining outputs to GPIO or PWM. Not needed in Mini Boiler

#include "../Application/Global.h"
#include "../mcc_generated_files/pin_manager.h"

#include <xc.h>
#include <stdbool.h>
#include <stdint.h>
//#include "../mcc_generated_files/mccp8_compare.h"
//#include "../mcc_generated_files/mccp7_compare.h"
 
//******************************************************************************
// Global Variables
//******************************************************************************
static uint32_t stg2_on_delay = 0;

extern GlobalControl global; //specify global control variables set through user
extern elementCtrl_st ssr;
extern pinOutputs_st outputs;

void STG_SetPWMDuty(uint16_t all_stg_dutycycle)
{
//    MCCP8_COMPARE_DualCompareValueSet(0x0, all_stg_dutycycle);
}

void STG_SetPWMDutyToElement0(uint16_t duty)
{
//    MCCP8_COMPARE_DualCompareValueSet(0x0000,duty);  //Modulate OCM8A
}
void STG_SetPWMDutyToElement1(uint16_t duty)
{
//    MCCP7_COMPARE_DualCompareValueSet(0x0000, duty);  //Modulate OCM7A
}

void STGS_On(void) 
{ 
    printf("stages ON \r\n"); // @@@@@@@@@@@@@@@@@@@@@@@@@@@@
//    if(ssr.element[0].elementCtrlType == _PWM && global.ismccp8Enabled == false)
//    if(ssr.element[0].elementCtrlType == _PWM)
//    {  // this is stage 1
//        MCCP8_COMPARE_Start();
//        global.ismccp8Enabled = true;
//        global.ismccp7Enabled = false;
        
    STAGE1_SetHigh();
    outputs.stg1 = ON;
    
    if(stg2_on_delay == 0)
        stg2_on_delay = c_millis();
    
    if((c_millis() - stg2_on_delay) >= 5000)
    {   // wait 5 seconds then turn on stage 2
        STAGE2_SetHigh();
        outputs.stg2 = ON;
        stg2_on_delay = 0;  // reset counter
    }
//        global.pwm_on = true;
//    }

//    if(ssr.element[1].elementCtrlType == _PWM && global.ismccp7Enabled == false)
    //if(ssr.element[1].elementCtrlType == _PWM)
    //{  // this is stage 2
//        MCCP7_COMPARE_Start();
//        global.ismccp7Enabled = true;
//        global.ismccp8Enabled = false;
        //STAGE2_SetHigh();
//        global.pwm_on = true;
    //}
    
//    int i;
//    for(i = 0; i < 2; i++)
//    {
//        if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
//        {
//            ssr.element[i].ismodulating = 1;
//        }
//    }
}

//NOTE:
// MCCP modules are enabled by MCC at startup.
// always force PWM peripherals OFF here, even in STAGE mode,
// to prevent cold-boot PWM bleed-through on STG pins.

void STGS_Off(void) 
{    
    printf("stages OFF \r\n"); //@@@@@@@@@@@@@@@@@@@@@@@@@@
//    global.ismccp8Enabled = false;
//    global.ismccp7Enabled = false;
    STAGE1_SetLow();
    outputs.stg1 = OFF;
    STAGE2_SetLow();
    outputs.stg2 = OFF;
//    global.pwm_on = false;
    
//    for (int i = 0; i < 2; i++)
//        ssr.element[i].ismodulating = 0;
    
/*    if (ssr.element[0].elementCtrlType == _PWM && global.ismccp8Enabled == true)
    {
        MCCP8_COMPARE_Stop();
        global.ismccp8Enabled = false;
       //global.ismccp7Enabled = true;
         global.pwm_on = false;
    }

    if ( ssr.element[1].elementCtrlType == _PWM && global.ismccp7Enabled == true)
    {
        MCCP7_COMPARE_Stop();
        global.ismccp7Enabled = false;
      // global.ismccp8Enabled = true;
         global.pwm_on = false;
    }
    
     int i;
    for(i = 0; i < 2; i++)
    {
        if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
        {
            ssr.element[i].ismodulating = 0;
        }
    } */
}