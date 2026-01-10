/* 
 * File:   Inputs.c
 * Author: loganbenda
 *
 * Created on Feb 28, 2022, 1:28 PM
 */

//*****************************************************************************
// Input Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: The input interface for handling input interrupts in Mini 
// Boiler Controller
// 
// Functions: w1_stat_isr, w2_stat_isr, lmcsw_isr, autohighlimit_isr, manhighlimit_isr
// eheat_isr, assem_isr, hightemp_isr
//*****************************************************************************

//*****************************************************************************
// Headers
//*****************************************************************************

#include "Inputs.h"
#include "../Application/Global.h"
#include "../Application/Control.h"
#include "../Application/Model.h"
#include "Misc.h"
#include "../mcc_generated_files/adc1.h"

#include "../lib/lib_comm.h"

#define FCY 16000000UL
#include <libpic30.h>   // add this so we can use "__delay"

extern pinInputs_st pin;
extern GlobalControl global;
extern GlobalConfig config;
extern GlobalAttribute model;

//*****************************************************************************
// Function Prototypes
//*****************************************************************************


void w1_stat_isr(void)
{
    if(pin.w1_stat == INACTIVE && (STAT1_GetValue()==1))
    {
        pin.w1_stat = ACTIVE;
        W_LED_SetHigh();
    }
    if(pin.w1_stat == ACTIVE && (STAT1_GetValue()==0))
    {
        pin.w1_stat = INACTIVE;
        if(pin.w2_stat == INACTIVE)
        {
            W_LED_SetLow();
        }
    }  
    
    /*Have to add because cannot service two simultaneous interrupts
    * because hardware is tied together */
    if(pin.eheat == INACTIVE && (E_IN_GetValue()==1)) //Eheat Present
    {
        pin.eheat = ACTIVE;
    }
    if(pin.eheat == ACTIVE && (E_IN_GetValue()==0)) //Eheat not Present
    {
        pin.eheat = INACTIVE;
    }
}

void w2_stat_isr(void)
{
    if(pin.w2_stat == INACTIVE && (STAT2_GetValue()==1))
    {
        pin.w2_stat = ACTIVE;
        W_LED_SetHigh();
    }
    if(pin.w2_stat == ACTIVE && (STAT2_GetValue()==0))
    {
        pin.w2_stat = INACTIVE;
        if(pin.w1_stat == INACTIVE)
        {
            W_LED_SetLow();
        }
    }  
}

void lmcsw_isr(void)
{
    if(pin.lmcsw == INACTIVE && (LMC_GetValue()==1)) //Power Co Load Shed Commanded
    {
        pin.lmcsw = ACTIVE;
        global.gasboilerenabled = false;
        if(DUAL_GetValue()==0)
        {
            EL_LED_SetHigh();
        }
    }
    if(pin.lmcsw == ACTIVE && (LMC_GetValue()==0)) //Power Co Load Shed Not Commanded
    {
        pin.lmcsw = INACTIVE;
        global.gasboilerenabled = true;
        EL_LED_SetLow();
    }
}

void autohighlimit_isr(void) //Normally logic high
{
    if(pin.autohighlimit == ACTIVE && (AUTO_HL_GetValue()==1)) //No Error
    {
        pin.autohighlimit = INACTIVE;
        AUTO_HL_LED_SetLow(); 
    }
    if(pin.autohighlimit == INACTIVE && (AUTO_HL_GetValue()==0)) //Error
    {
        pin.autohighlimit = ACTIVE;
        pin.autohighlimitcount++;
        AUTO_HL_LED_SetHigh();
    }   
}

void manhighlimit_isr(void) //Normally logic high
{
    if(pin.manhighlimit == ACTIVE && (MAN_HL_GetValue()==1)) //No Error
    {
        pin.manhighlimit = INACTIVE;
        MAN_HL_LED_SetLow();
    }   
    if(pin.manhighlimit == INACTIVE && (MAN_HL_GetValue()==0)) //Error
    {
        pin.manhighlimit = ACTIVE;
        MAN_HL_LED_SetHigh();
    }
}

void eheat_isr(void)
{
    if(pin.eheat == INACTIVE && (E_IN_GetValue()==1)) //Eheat Present
    {
        pin.eheat = ACTIVE;
    }
    if(pin.eheat == ACTIVE && (E_IN_GetValue()==0)) //Eheat not Present
    {
        pin.eheat = INACTIVE;
    }
    /*Have to add because cannot service two simultaneous interrupts
     * because hardware is tied together */
    if(pin.w1_stat == INACTIVE && (STAT1_GetValue()==1))
    {
        pin.w1_stat = ACTIVE;
        W_LED_SetHigh();
    }
    if(pin.w1_stat == ACTIVE && (STAT1_GetValue()==0))
    {
        pin.w1_stat = INACTIVE;
        W_LED_SetLow();
    }
}

void hightemp_isr(void)
{
    if(pin.hightemp == INACTIVE && (HI_GetValue()==0)) //High Temp Present
    {
        pin.hightemp = ACTIVE;
        ReadZone1Temp();
        SetZone2Temp();
    }
    if(pin.hightemp == ACTIVE && (HI_GetValue()==1)) //High Temp not Present
    {
        pin.hightemp = INACTIVE;
        ReadZone1Temp();
        SetZone2Temp();
    }
}

void dualfuel_isr(void)
{
    if(pin.dualfuel == INACTIVE && (DUAL_GetValue()==1)) //Dual Fuel Present, Gas Mode
    {
        pin.dualfuel = ACTIVE;
        EL_LED_SetLow();
        //printf("Dual Active \n");
    }
    if(pin.dualfuel == ACTIVE && (DUAL_GetValue()==0)) //Dual Fuel not Present, Electric Mode
    {
        pin.dualfuel = INACTIVE;
        if(LMC_GetValue()) //switched into electric mode, but system currently load managed.
        {
            EL_LED_SetHigh();
        }
        //printf("Dual Not Active \n");
    }    
}

void dip4_isr(void)
{
    if(pin.dip4 == INACTIVE && (!DIP4_GetValue())) //DIP4 Active
    {
        pin.dip4 = ACTIVE;
        SetZone2Temp();
        // Assign the model name
        strncpy(model.modelName, "EMB-M2-18-240-1", sizeof(model.modelName) - 1);
        // Ensure null termination
        model.modelName[sizeof(model.modelName) - 1] = '\0';
        COMM_updateModel(&model.modelName);
        global.boilerModel = EMB_M;
    }
    if(pin.dip4 == ACTIVE && (DIP4_GetValue())) //DIP4 Inactive
    {
        pin.dip4 = INACTIVE;
        SetZone2Temp();
        // Assign the model name
        strncpy(model.modelName, "EMB-R1-09-240-1", sizeof(model.modelName) - 1);
        // Ensure null termination
        model.modelName[sizeof(model.modelName) - 1] = '\0';
        COMM_updateModel(&model.modelName);
        global.boilerModel = EMB_R;
    }
}

/****************************************************************
 * File:   ReadZone1Temp.c
 * Author: lbenda
 *
 * Created: April 24, 2018
 * Modified: July 28, 2022  change name of function
 * 
 * Function: gets called on interrupt of bit1 when ever the dial
 *           is turned, sw1 bit switch is read, load temperature 
 *           set point as it corresponds to switch position, if 
 *           the HI temp jumper is in place, add 50 degrees to the 
 *           set point. 
 ******************************************************************/
void ReadZone1Temp(void) 
{
    uint16_t swrd;
    
    __delay_ms(10);  //slight delay for debounce    
    swrd = 0x038 & PORTD;    // mask out what we don't need   
 
    switch(swrd)
	{
        case 0x38:     // switch position 0
            //global.Zone1SetPointTemp = 110;    
            config.temps[ZONE1].zoneSetPointTemp = 110; // 110f / 130f hi temp
            config.temps[ZONE1].outdoorResetSetting = 0;
            //global.tempdialsetting = 2;
            break;
        case 0x30:     // switch position 1
            config.temps[ZONE1].zoneSetPointTemp = 120; // 120f / 140f hi temp
            config.temps[ZONE1].outdoorResetSetting = 1;
            break;
        case 0x28:     // switch position 2
            config.temps[ZONE1].zoneSetPointTemp = 130;   // 130f / 150f hi temp
            config.temps[ZONE1].outdoorResetSetting = 2;
            break;
        case 0x20:     // switch position 3
            config.temps[ZONE1].zoneSetPointTemp = 140;   // 140f / 160f hi temp
            config.temps[ZONE1].outdoorResetSetting = 3;
            break;
        case 0x18:     // switch position 4
            config.temps[ZONE1].zoneSetPointTemp = 150;   // 150f / 170f hi temp
            config.temps[ZONE1].outdoorResetSetting = 4;
            break;
        case 0x10:     // switch position 5
            config.temps[ZONE1].zoneSetPointTemp = 160;   // 160f / 180f hi temp
            config.temps[ZONE1].outdoorResetSetting = 5;
            break;
        case 0x08:     // switch position 6
            config.temps[ZONE1].zoneSetPointTemp = 90;   // 90f / 110f hi temp 
            config.temps[ZONE1].outdoorResetSetting = 6;
            break;
        case 0x00:     // switch position 7
            config.temps[ZONE1].zoneSetPointTemp = 100;   // 100f / 120f hi temp
            config.temps[ZONE1].outdoorResetSetting = 7;
            break;
        default: 
            config.temps[ZONE1].zoneSetPointTemp = 90;   // default 90f
            config.temps[ZONE1].outdoorResetSetting = 0;
            break;
	}
    if(pin.hightemp)            // is hi temp jumper shorted?
    {
        config.temps[ZONE1].zoneSetPointTemp = config.temps[ZONE1].zoneSetPointTemp + 20;   // yes.. add 20 deg f to current set point
    }
    COMM_sendData(COMM_CFG_10, &config.temps[ZONE1].outdoorResetSetting);
    COMM_sendData(COMM_CFG_13, &config.temps[ZONE1].zoneSetPointTemp);
}

/****************************************************************
 * File:   SetZone2Temp.c
 * Author: lbenda
 *
 * Created: August 12, 2022
 * Modified: 
 * 
 * Function: updates Zone 2 Global Temperature based on DIP Interrupts
 ******************************************************************/
void SetZone2Temp(void)
{
    __delay_ms(10);
    uint8_t temp;
    uint8_t dip1;
    uint8_t dip2;
    uint8_t dip3;
    dip1 = DIP1_GetValue();
    dip2 = DIP2_GetValue();
    dip3 = DIP3_GetValue();
    
    if(pin.dip1 == INACTIVE && (!DIP1_GetValue())) //DIP1 Active
    {
        pin.dip1 = ACTIVE;
    }
    if(pin.dip1 == ACTIVE && (DIP1_GetValue())) //DIP1 Inactive
    {
        pin.dip1 = INACTIVE;
    }
    if(pin.dip2 == INACTIVE && (!DIP2_GetValue())) //DIP2 Active
    {
        pin.dip2 = ACTIVE;
    }
    if(pin.dip2 == ACTIVE && (DIP2_GetValue())) //DIP2 Inactive
    {
        pin.dip2 = INACTIVE;
    }
    if(pin.dip3 == INACTIVE && (!DIP3_GetValue())) //DIP3 Active
    {
        pin.dip3 = ACTIVE;
    }
    if(pin.dip3 == ACTIVE && (DIP3_GetValue())) //DIP3 Inactive
    {
        pin.dip3 = INACTIVE;
    }
    
    temp = ((dip3 & 1) << 2) | ((dip2 & 1) << 1) | (dip1 & 1);
            
    if(!DIP4_GetValue()) //Zone 2 Temps Active
    {
        switch(temp)
        {
            case 7:
                config.temps[ZONE2].zoneSetPointTemp = 90;
                config.temps[ZONE2].outdoorResetSetting = 0;
                break;
            case 6:
                config.temps[ZONE2].zoneSetPointTemp = 100;
                config.temps[ZONE2].outdoorResetSetting = 1;
                break;
            case 5:
                config.temps[ZONE2].zoneSetPointTemp = 110;
                config.temps[ZONE2].outdoorResetSetting = 2;
                break;
            case 4:
                config.temps[ZONE2].zoneSetPointTemp = 120;
                config.temps[ZONE2].outdoorResetSetting = 3;
                break;
            case 3:
                config.temps[ZONE2].zoneSetPointTemp = 130;
                config.temps[ZONE2].outdoorResetSetting = 4;
                break;
            case 2:
                config.temps[ZONE2].zoneSetPointTemp = 140;
                config.temps[ZONE2].outdoorResetSetting = 5;
                break;
            case 1:
                config.temps[ZONE2].zoneSetPointTemp = 150;
                config.temps[ZONE2].outdoorResetSetting = 6;
                break;
            case 0:
                config.temps[ZONE2].zoneSetPointTemp = 160;
                config.temps[ZONE2].outdoorResetSetting = 7;
                break;
            default: 
                config.temps[ZONE2].zoneSetPointTemp = 90;   // default 90f
                config.temps[ZONE2].outdoorResetSetting = 0;
            break;
        }
    }
    else
    {
        config.temps[ZONE2].zoneSetPointTemp = 90;
    }
    
    if(pin.hightemp)            // is hi temp jumper shorted?
    {
        config.temps[ZONE2].zoneSetPointTemp = config.temps[ZONE2].zoneSetPointTemp + 20;   // yes.. add 20 deg f to current set point
    }
    COMM_sendData(COMM_CFG_14, &config.temps[ZONE2].zoneSetPointTemp);
}
/********************************************************************
 * Function: ReadInputs.c                                           *
 * Input:  manual HL, auto HL, LMC, STAT1, STAT2, HI, E, ASSEM      *
 * Output: None                                                     *
 * Overview: On start up this function is called to set initial     *
 *           states of inputs.                                      *
 ********************************************************************/
void ReadInputs(void)
{
    if(!MAN_HL_GetValue())
    {
        pin.manhighlimit = ACTIVE;  // hi limit OK
        MAN_HL_LED_SetHigh();
    }
    else 
    {   
        pin.manhighlimit = INACTIVE;  // hi limit open, error
        MAN_HL_LED_SetLow();
    }
    
    if(!AUTO_HL_GetValue())
    {
        pin.autohighlimit = ACTIVE; // hi limit OK
        AUTO_HL_LED_SetHigh();
    }
    else
    {
        pin.autohighlimit = INACTIVE; // hi limit open, error
        AUTO_HL_LED_SetLow();  
    }
    
    if(LMC_GetValue())
    {
        pin.lmcsw = ACTIVE;  // LMC active
        global.gasboilerenabled = false;
        if(!DUAL_GetValue())
        {
            EL_LED_SetHigh();
        }
        else
        {
            EL_LED_SetLow();
        } 
    }
    else
    {
        pin.lmcsw = INACTIVE;  // LMC off
        global.gasboilerenabled = true;
        EL_LED_SetLow();
    }
    if(STAT1_GetValue() | STAT2_GetValue())
    {
        W_LED_SetHigh();
    }
    else 
    {
        W_LED_SetLow();
    }
    
    if(STAT1_GetValue())
    {
        pin.w1_stat = ACTIVE; // thermostat #1 heat call
    }
    else 
    {
        pin.w1_stat = INACTIVE; // no heat call
    }
    if(STAT2_GetValue())
    {
        pin.w2_stat = ACTIVE; // thermostat #2 heat call
    }
    else 
    {
        pin.w2_stat = INACTIVE; // no heat call
    }
    
    if(E_IN_GetValue()) //Eheat Present
    {
        pin.eheat = ACTIVE;
    }
    else
    {
        pin.eheat = INACTIVE; //Eheat not Present
    }
    
    if(!HI_GetValue())    //High Temp Present, jumper on to GND
    {
        pin.hightemp = ACTIVE;
        ReadZone1Temp();
        SetZone2Temp();
    }
    else                  //High Temp Jumper not Present
    {
        pin.hightemp = INACTIVE;
        ReadZone1Temp();
        SetZone2Temp();
    }
    
    if(DUAL_GetValue())    //Dual Fuel Present, Gas Mode
    {
        pin.dualfuel = ACTIVE;
        EL_LED_SetLow();
        //global.gasboilerenabled = true;
    }
    else                  //DUAL not Present, Electric Mode 
    {
        pin.dualfuel = INACTIVE;
        //EL_LED_SetHigh();
        if(LMC_GetValue()) //switched into electric mode, but system currently load managed.
        {
            EL_LED_SetHigh();
        }
        //global.gasboilerenabled = false;
    }
    
    if(!DIP1_GetValue())    //DIP1 SW On, Active = Logic 0
    {
        pin.dip1 = ACTIVE;
        SetZone2Temp();
    }
    else                  //DIP1 SW Off, Inactive = Logic 1
    {
        pin.dip1 = INACTIVE;
        ReadZone1Temp();
    }
    if(!DIP2_GetValue())    //DIP2 SW On, Active = Logic 0
    {
        pin.dip2 = ACTIVE;
        SetZone2Temp();
    }
    else                  //DIP2 SW Off, Inactive = Logic 1
    {
        pin.dip2 = INACTIVE;
        ReadZone1Temp();
    }
    if(!DIP3_GetValue())    //DIP3 SW On, Active = Logic 0
    {
        pin.dip3 = ACTIVE;
        SetZone2Temp();
    }
    else                  //DIP3 SW Off, Inactive = Logic 1
    {
        pin.dip3 = INACTIVE;
        ReadZone1Temp();
    }
    if(!DIP4_GetValue())    //DIP4 SW On, Active = Logic 0
    {
        pin.dip4 = ACTIVE;
        SetZone2Temp();
        // Assign the model name
        strncpy(model.modelName, "EMB-M2-18-240-1", sizeof(model.modelName) - 1);
        // Ensure null termination
        model.modelName[sizeof(model.modelName) - 1] = '\0';
        
        COMM_updateModel(&model.modelName);
        global.boilerModel = EMB_M;
    }
    else                  //DIP4 SW Off, Inactive = Logic 1
    {
        pin.dip4 = INACTIVE;
        ReadZone1Temp();
        // Assign the model name
        strncpy(model.modelName, "EMB-R1-09-240-1", sizeof(model.modelName) - 1);
        // Ensure null termination
        model.modelName[sizeof(model.modelName) - 1] = '\0';
        COMM_updateModel(&model.modelName);
        global.boilerModel = EMB_R;
    }
}