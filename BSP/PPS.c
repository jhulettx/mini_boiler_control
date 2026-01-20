/* 
 * File:   pps.c
 * Author: loganbenda
 *
 * Peripheral Pin Select Source
 * Created on May 18, 2021, 8:15 AM
 */

//*********************************************************************************
// Peripheral Pin Select Library 1.0.0
// 
// Revision: 1.0
// 
// Description: Library for re-mapping physical pin I/O function and types.
// 
//*********************************************************************************

//*********************************************************************************
// Headers
//*********************************************************************************
#include "PPS.h"
#include "PWM.h"
#include "../Application/Global.h"
#include "../mcc_generated_files/pin_manager.h"
#include <xc.h>
#include <stdio.h>
#include <math.h>
#include "../BSP/PID.h"

extern elementCtrl_st ssr; //global ssr control
extern GlobalControl global;
extern GlobalAttribute model;
extern GlobalStatus status;
extern pinInputs_st pin;
extern PIDControl pid; //specify PIDControl instance
//*********************************************************************************
// Function Prototypes
//*********************************************************************************

/*********************************************************************
* Function: void unlockPPS(void)
*
* Overview: Unlock for permission to remap physical pins functions
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
void unlockPPS(void)
{
    __builtin_write_OSCCONL(OSCCON & 0xbf); // unlock PPS
}

/*********************************************************************
* Function: void lockPPS(void)
*
* Overview: Lock permission in re-mapping physical pins functions
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
void lockPPS(void)
{
    __builtin_write_OSCCONL(OSCCON | 0x40); // lock PPS
}

/*********************************************************************
* Function: char ppsMapping(char rp_num, char input_output, char funct_name)
*
* Overview: Re-mapping physical pins function
*
* Parameters: rp_num: Remappable stage number (enumerated).
*             input_output: Sets requested pin to be used as an input or output.
*             funct_name: Selects internal MCU module for usage.
*
* Input:  None
*
* Output: None
*
********************************************************************/
void ppsMapping(char rp_num, char input_output, char funct_name)
{
    if(input_output == _OUTPUT)
    {
        switch(rp_num)
        {
            case STG1:       
                STGS_Off();
                unlockPPS();
                if(funct_name == _PWM)
                {
                    RPOR3bits.RP7R = 0x0024;    //STG1: RB7->MCCP8:OCM8A 
                    ssr.element[STG1].elementCtrlType = _PWM;
                }
                else
                {
                    RPOR3bits.RP7R = 0x0000;    //STG1: RB7-x>MCCP8:OCM8A
                    TRISBbits.TRISB7 = 0;       //STG1: RB7->Output
                    ssr.element[STG1].elementCtrlType = _STAGE;
                }
                lockPPS();
//    1/20/26 jh  STGS_On();
                break; 
            case STG2:
                STGS_Off(); 
                unlockPPS();
                if(funct_name == _PWM)
                {
                    RPOR4bits.RP8R = 0x0022;    //STG2: RB8->MCCP8:OCM8A
                    ssr.element[STG2].elementCtrlType = _PWM;
                }
                else
                {
                    RPOR4bits.RP8R = 0x0000;    //STG2: RB8-x>MCCP8:OCM8A
                    TRISBbits.TRISB8 = 0;       //STG2: RB8->Output
                    ssr.element[STG2].elementCtrlType = _STAGE;
                }
                lockPPS();
                //STGS_On();
                break;
            default:
                break;
        }  
    }
                    
}
