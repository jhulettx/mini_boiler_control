/* 
 * File:   pumps.c
 * Author: loganbenda
 *
 * Created on May 13, 2021, 8:42 AM
 */


//*********************************************************************************
// Pump Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: The input interface for handling pumps
// or other outputs in EII Boiler Controllers
// 
//*********************************************************************************

//*********************************************************************************
// Headers
//*********************************************************************************

#include "Pumps.h"

//*********************************************************************************
// Global Variables
//*********************************************************************************

extern GlobalControl global; //specify global control variables set through user
extern GlobalConfig config; //specify global config variables set through user
pinOutputs_st outputs;

/*********************************************************************
* Function: bool ZONEPUMP_IsCommanded(PUMP pump, ActiveStatus running);
*
* Overview: Returns the current state of the requested button
*
* PreCondition: pump configured via ZONEPUMP_SetConfiguration()
*
* Input: PUMP pump - enumeration of the pumps available.
* ActiveStatus running - enumeration of the state of the pump.
*         i.e. - ZONEPUMP_IsCommanded(ZONE1);
*
* Output: TRUE if commanded; FALSE if not commanded.
*
********************************************************************/
bool ZONEPUMP_IsCommanded ( pumps_et pump, activeStatus_et running )
{
    if(running == ON)
    {
        switch(pump)
        {
            case ZONE1:
                outputs.pump1 = ON; //set struct value to ON for UART testing
                config.pumps[ZONE1].pumpExerciseSecCounter = 0;
                return PUMP1_SetHigh();
            case ZONE2:
                outputs.pump2 = ON;
                config.pumps[ZONE2].pumpExerciseSecCounter = 0;
                return PUMP2_SetHigh();  
            case MASTER:
                outputs.master = ON;  
                config.pumps[MASTER].pumpExerciseSecCounter = 0;
                return MASTER_PUMP_SetHigh();
            default:
                break;
        }
        return false;
    }
    else
    {
        switch(pump)
        {
            case ZONE1:
                outputs.pump1 = OFF; //set struct value to OFF for UART testing
                return PUMP1_SetLow();
            case ZONE2:
                outputs.pump2 = OFF;
                return PUMP2_SetLow();  
            case MASTER:
                outputs.master = OFF;  
                return MASTER_PUMP_SetLow();
            default:
                break;
        }
        return false;
    }
    
}

/*********************************************************************
* Function: bool Output_IsCommanded(OUTPUTS out, RUNNING running);
*
* Overview: Sets the output to on or off.
*
* Input: PUMP pump - enumeration of the pumps available. 
*        ActiveStatus running - enumeration of the state of the pump.

*         i.e. - Output_IsCommanded(GASBOILOUT, ON);
*
* Output: TRUE if commanded; FALSE if not commanded.
*
********************************************************************/
bool Output_IsCommanded ( outputs_et out, activeStatus_et running )
{
    if(running == ON)
    {
        switch (out)
        {
            case EXTBOILER:
                outputs.gas = ON;//set struct value to ON for UART testing
                return EXT_HEAT_SetHigh();
            default:
                break;
        }
        return false ;
    }
    else
    {
        switch (out)
        {
            case EXTBOILER:
                outputs.gas = OFF;//set struct value to OFF for UART testing
                return EXT_HEAT_SetLow();
            default:
                break;
        }
        return false ;
    }
    
}


/*********************************************************************
* Function: void manSSR(char rp_num, char man_ctrl)
*
* Overview: Manual Control of SSR/Mechanical Pins
*
* Parameters: rp_num: Remappable stage number (enumerated).
*             man_ctrl: Sets requested pin to be high or low.
*
* Input:  None
*
* Output: None
*
********************************************************************/
void manSSR(char rp_num, char man_ctrl)
{
    if(man_ctrl == OFF)
    {
        switch(rp_num)
        {
            case STG1:
                outputs.stg1 = OFF; //set struct value to OFF for UART testing
                STG1_Man_SetLow();
                break;
            case STG2: 
                outputs.stg2 = OFF;//set struct value to OFF for UART testing
                STG2_Man_SetLow();
                break;
            default:
                break;
        }  
    }
    if(man_ctrl == ON)
    {
        switch(rp_num)
        {
            case STG1:
                outputs.stg1 = ON;//set struct value to ON for UART testing
                STG1_Man_SetHigh(); 
                break; 
            case STG2: 
                outputs.stg2 = ON;//set struct value to ON for UART testing
                STG2_Man_SetHigh();
                break;            
            default:
                break;
        }  
    }
}