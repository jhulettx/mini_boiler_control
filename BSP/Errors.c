/* 
 * File:   Errors.c
 * Author: loganbenda
 *
 * Created on February 16, 2023, 11:48 AM
 */

//*****************************************************************************
// Errors Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: Error status definitions, displayed on RGB LED
// 
//*****************************************************************************

//*****************************************************************************
// Headers
//*****************************************************************************

#include "Errors.h"
#include "../Application/Global.h"
#include "../Application/Model.h"

#include "../BSP/PID.h"

#include "../lib/lib_comm.h"

extern GlobalControl global;
extern GlobalAttribute model;
extern GlobalStatus status;
extern pinInputs_st pin;
extern pinOutputs_st outputs;
extern PIDControl pid; //specify PIDControl instance

LEDColor_et getLEDStatus(void)
{
	LEDColor_et retSts_e = LED_COLOR_NONE;
    
    float supplyTemp = status.supplyTemp;
    //float returnTemp = global.ReturnTemp;
    float outsideTemp = status.outsideTemp;
    status.validSupply = NORMAL;
    //uint8_t validReturn = NORMAL;
    status.validOutside = NORMAL;
	
    //Check Supply Temp Sensor in normal range (32-250 degF)
    if((supplyTemp > 32) && (supplyTemp < 250))
    {
        status.validSupply = NORMAL;
        global.SupplySensorOk = true;
    }
    else if(((supplyTemp > 250) && (supplyTemp < 300)) || ((supplyTemp > -50) && (supplyTemp < 32)))
    {
        status.validSupply = DEGRADED;
        global.SupplySensorOk = false;
    }
    else if((supplyTemp > 300) || (supplyTemp < -50))
    {
        status.validSupply = FAULTY;
        global.SupplySensorOk = false;
    }
    
    //Check Return Temp Sensor in normal range (32-250 degF)
//    if((returnTemp > 32) && (returnTemp < 250))
//    {
//        status.validReturn = NORMAL;
//    }
//    else if(((returnTemp > 250) && (returnTemp < 300)) || ((returnTemp > -50) && (returnTemp < 32)))
//    {
//        status.validReturn = DEGRADED;
//    }
//    else if((returnTemp > 300) || (returnTemp < -50))
//    {
//        status.validReturn = FAULTY;
//    }
    
    //Check Outside Temp Sensor in normal range (-32-150 degF)
    if((outsideTemp > -32) && (outsideTemp < 150))
    {
        global.OutdoorReset = true; 
        status.validOutside = NORMAL;
    }
    else if(((outsideTemp > 150) && (outsideTemp < 200)) || ((outsideTemp > -100) && (outsideTemp < -32)))
    {
        global.OutdoorReset = false;
        status.validOutside = DEGRADED;
    }
    else if((outsideTemp > 200) || (outsideTemp < -100))
    {
        global.OutdoorReset = false;
        status.validOutside = FAULTY;
    }
    
    /* SET STATE FOR LED */
    switch(status.validSupply)
    {
        case NORMAL:
            break;
        case FAULTY:
            retSts_e = FLASHRED;
            return retSts_e;
            break;
        case DEGRADED:
            retSts_e = RED;
            return retSts_e;
            break;
        default:
            break;
    }
    switch(status.validOutside)
    {
        case NORMAL:
            retSts_e = GREEN; //added when no return water sensor for product
            return retSts_e;
            break;
        case DEGRADED:
            retSts_e = FLASHYELLOW;
            return retSts_e;
            break;
        case FAULTY: //assumed not installed
            retSts_e = FADEGREEN; //FLASHGREEN;
            return retSts_e;
            break;
        default:
            break;
    }
//    switch(status.validReturn)
//    {
//        case NORMAL:
//            return GREEN;
//            break;
//        case DEGRADED:
//            return GREENBLUE;
//            break;
//        case FAULTY:
//            return FLASHBLUE;
//            break;
//        default:
//            break;
//    }   
    
    return retSts_e;
}

void setLEDStatus(uint8_t action_u8)
{
    switch (action_u8)
    {
        case RED:
            SK6812B_SetLED(0, hRED);
            break;
        case GREEN:
            SK6812B_SetLED(0, hGREEN);
            break;
        case BLUE:
            SK6812B_SetLED(0, hBLUE);
            break;            
        case WHITE:
            SK6812B_SetLED(0, hWHITE);
            break;
        case YELLOW:
            SK6812B_SetLED(0, hYELLOW);
            break;
        case PURPLE:
            SK6812B_SetLED(0, hPURPLE);
            break;            
        case ORANGE:
            SK6812B_SetLED(0, hORANGE);
            break;
        case FLASHRED:
            if(global.statusledtoggle == true)
            {
                SK6812B_SetLED(0, hRED); //On Time
                global.statusledtoggle = false;
                break;
            }
            else
            {
                SK6812B_SetLED(0, hBLACK); //Off Time
                global.statusledtoggle = true;
                break;
            }
        case FLASHBLUE:
            if(global.statusledtoggle == true)
            {
                SK6812B_SetLED(0, hBLUE); //On Time
                global.statusledtoggle = false;
                break;
            }
            else
            {
                SK6812B_SetLED(0, hBLACK); //Off Time
                global.statusledtoggle = true;
                break;
            }
        case FLASHYELLOW:
            if(global.statusledtoggle == true)
            {
                SK6812B_SetLED(0, hYELLOW); //On Time
                global.statusledtoggle = false;
                break;
            }
            else
            {
                SK6812B_SetLED(0, hBLACK); //Off Time
                global.statusledtoggle = true;
                break;
            }
        case FLASHGREEN:
            if(global.statusledtoggle == true)
            {
                SK6812B_SetLED(0, hGREEN); //On Time
                global.statusledtoggle = false;
                break;
            }
            else
            {
                SK6812B_SetLED(0, hBLACK); //Off Time
                global.statusledtoggle = true;
                break;
            }
        case GREENBLUE:
            if(global.statusledtoggle == true)
            {
                SK6812B_SetLED(0, hGREEN); //On Time
                global.statusledtoggle = false;
                break;
            }
            else
            {
                SK6812B_SetLED(0, hBLUE); //Off Time
                global.statusledtoggle = true;
                break;
            }
            break;
        case FADEGREEN:
            break;
        default:
            break;
    }
}

void checkAutoLockout(void)
{
    // Check if the current time is a new day
    static time_t lastResetTime = 0;
    time_t currentTime = c_millis() / 1000;  // Assuming c_millis() returns time in milliseconds

    // Reset count if it's a new day
    //if (currentTime / (30) > lastResetTime / (30))
    if ((currentTime / (24 * 3600)) > (lastResetTime / (24 * 3600)))
    {
        pin.autohighlimitcount = 0;
        lastResetTime = currentTime;
    }

    // Check if AUTO_LOCKOUT should be activated
    if (pin.autohighlimitcount > MAX_AUTO_LIMIT_EVENTS && !status.errors.AUTO_LOCKOUT_RESET_ALLOWED)
    {
        status.errors.AUTO_LOCKOUT_RESET_ALLOWED = true;
        status.errors.AUTO_LOCKOUT = ACTIVE; 
        COMM_sendData(COMM_EVENT_14, &status.errors.AUTO_LOCKOUT);       
    }
    // Check if AUTO_LOCKOUT should be cleared
    if(status.errors.AUTO_LOCKOUT_RESET_ALLOWED && status.errors.AUTO_LOCKOUT == INACTIVE)
    {
        status.errors.AUTO_LOCKOUT_RESET_ALLOWED = false; 
        pin.autohighlimitcount = 0;
        COMM_sendData(COMM_EVENT_14, &status.errors.AUTO_LOCKOUT); 
    }
}

void checkLowTemperature(void)
{
    // Define the maximum allowed time to reach the set point (in seconds)
    const time_t MAX_TIME_TO_REACH_SETPOINT = 6 * 3600; //30;

    // Get the current time
    time_t currentTime = c_millis() / 1000;  // Assuming c_millis() returns time in milliseconds

    // Calculate the elapsed time since the start of the check
    time_t elapsedTime = currentTime - status.errors.startTimeForLowTemperature;

    int modelType = getModelType(model.modelName);
    switch(modelType)
    {
        case EMB_R:
            // Check if the temperature is below the set point given system is producing heat
            if ((status.supplyTemp < pid.setpoint) && (outputs.stg1 || outputs.stg2))
            {
                // Check if the elapsed time exceeds the maximum allowed time
                if (elapsedTime > MAX_TIME_TO_REACH_SETPOINT)
                {
                    // Trigger a low temperature error
                    status.errors.LOW_TEMPERATURE = ACTIVE;
                    COMM_sendData(COMM_EVENT_16, &status.errors.LOW_TEMPERATURE); 
                }
            }
            else
            {
                // Reset the error flag if the temperature is at or above the set point
                status.errors.LOW_TEMPERATURE = INACTIVE;
                status.errors.startTimeForLowTemperature = currentTime;
                COMM_sendData(COMM_EVENT_16, &status.errors.LOW_TEMPERATURE);
            }
            break;
        case EMB_M:
            
            // Check if the temperature is below the set point given system is producing heat
            if ((status.supplyTemp < pid.setpoint) && (pin.w1_stat || pin.w2_stat) && (pid.output > 0.0) && (outputs.pump1 || outputs.pump2) && (global.pwm_on))
            {
                // Check if the elapsed time exceeds the maximum allowed time
                if (elapsedTime > MAX_TIME_TO_REACH_SETPOINT)
                {
                    // Trigger a low temperature error
                    status.errors.LOW_TEMPERATURE = ACTIVE;
                    COMM_sendData(COMM_EVENT_16, &status.errors.LOW_TEMPERATURE);
                }
            }
            else
            {
                // Reset the error flag if the temperature is at or above the set point
                status.errors.LOW_TEMPERATURE = INACTIVE;
                status.errors.startTimeForLowTemperature = currentTime;
                COMM_sendData(COMM_EVENT_16, &status.errors.LOW_TEMPERATURE);
            }
            break;
        default: 
            break;
    }
}

void checkHighTemperature(void)
{
    // Define the maximum allowed time above the set point (in seconds)
    const time_t MAX_TIME_ABOVE_SETPOINT = 30; //6 * 3600; // Adjust as needed
    const float MAX_TEMP_ABOVE_SETPOINT = 5.0; //6 * 3600; // Adjust as needed

    // Get the current time
    time_t currentTime = c_millis() / 1000;  // Assuming c_millis() returns time in milliseconds

    // Calculate the elapsed time since the start of the check
    time_t elapsedTime = currentTime - status.errors.startTimeForHighTemperature;

    int modelType = getModelType(model.modelName);
    switch(modelType)
    {
        case EMB_R:
            // Check if the temperature is above the set point given the system is producing heat
            if ((status.supplyTemp > (pid.setpoint + MAX_TEMP_ABOVE_SETPOINT)))
            {
                // Check if the elapsed time exceeds the maximum allowed time
                if (elapsedTime > MAX_TIME_ABOVE_SETPOINT)
                {
                    // Trigger a high temperature error
                    status.errors.HIGH_TEMPERATURE = ACTIVE;
                    COMM_sendData(COMM_EVENT_17, &status.errors.HIGH_TEMPERATURE);
                }
            }
            else
            {
                // Reset the error flag if the temperature is at or below the set point
                status.errors.HIGH_TEMPERATURE = INACTIVE;
                status.errors.startTimeForHighTemperature = currentTime;
                COMM_sendData(COMM_EVENT_17, &status.errors.HIGH_TEMPERATURE);
            }
            break;
        case EMB_M:
            // Check if the temperature is above the set point given the system is producing heat
            if ((status.supplyTemp > (pid.setpoint + MAX_TEMP_ABOVE_SETPOINT)))
            {
                // Check if the elapsed time exceeds the maximum allowed time
                if (elapsedTime > MAX_TIME_ABOVE_SETPOINT)
                {
                    // Trigger a high temperature error
                    status.errors.HIGH_TEMPERATURE = ACTIVE;
                    COMM_sendData(COMM_EVENT_17, &status.errors.HIGH_TEMPERATURE);
                }
            }
            else
            {
                // Reset the error flag if the temperature is at or below the set point
                status.errors.HIGH_TEMPERATURE = INACTIVE;
                status.errors.startTimeForHighTemperature = currentTime;
                COMM_sendData(COMM_EVENT_17, &status.errors.HIGH_TEMPERATURE);
            }
            break;
        default: 
            break;
    }
}

void checkHeatFailure(void)
{
    // Define the maximum allowed time without greater than 5-degree temp rise if further than 5 degrees from setpoint (in seconds)
    const time_t MAX_TIME_UNTIL_TEMPRISE = 300; // 5 minutes

    // Define the allowable temperature difference from the setpoint for temperature within 5 degrees
    const float TEMP_DIFF_WITHIN_5_DEGREES = 5.0;

    // Get the current time
    time_t currentTime = c_millis() / 1000; // Assuming c_millis() returns time in milliseconds

    // Calculate the elapsed time since the start of the check
    time_t elapsedTime = currentTime - status.errors.startTimeForHeatFailure;

    // Store the initial supply temperature when w1_stat or w2_stat goes active
    static float initialSupplyTemp = 0.0;

    if (pin.w1_stat || pin.w2_stat)
    {
        // Store the initial supply temperature if not already stored
        if (initialSupplyTemp == 0.0)
        {
            initialSupplyTemp = status.supplyTemp;
        }
    }

    // Check if the temperature is not at the set point or has not risen given the system is producing heat
    if ((status.supplyTemp <= pid.setpoint) && (pin.w1_stat || pin.w2_stat))
    {
        // Check if either a 5-degree temperature rise has occurred within 5 minutes
        // or if the temperature is within 5 degrees of the setpoint
        if ((elapsedTime > MAX_TIME_UNTIL_TEMPRISE) && ((status.supplyTemp - initialSupplyTemp <= 5.0) ||
            (fabs(status.supplyTemp - pid.setpoint) > TEMP_DIFF_WITHIN_5_DEGREES)))
        {
            // Trigger a heating error
            status.errors.HEAT_FAILURE = ACTIVE;
            COMM_sendData(COMM_EVENT_15, &status.errors.HEAT_FAILURE);
        }
        else
        {
            // Reset the error flag and reset the initial supply temperature
            status.errors.HEAT_FAILURE = INACTIVE;
            COMM_sendData(COMM_EVENT_15, &status.errors.HEAT_FAILURE);
        }
    }
    else
    {
        // Reset the error flag and reset the initial supply temperature if the temperature is at or above the set point
        status.errors.HEAT_FAILURE = INACTIVE;
        initialSupplyTemp = 0.0;
        status.errors.startTimeForHeatFailure = currentTime;
        COMM_sendData(COMM_EVENT_15, &status.errors.HEAT_FAILURE);
    }
}
