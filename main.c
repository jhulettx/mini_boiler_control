/**
  Generated main.c file from MPLAB Code Configurator

  @Company
    Microchip Technology Inc.

  @File Name
    main.c

  @Summary
    This is the generated main.c using PIC24 / dsPIC33 / PIC32MM MCUs.

  @Description
    This source file provides main entry point for system initialization and application code development.
    Generation Information :
        Product Revision  :  PIC24 / dsPIC33 / PIC32MM MCUs - 1.170.0
        Device            :  PIC24FJ512GL405
    The generated drivers are tested against the following:
        Compiler          :  XC16 v1.61
        MPLAB 	          :  MPLAB X v5.45
*/

/*
    (c) 2020 Microchip Technology Inc. and its subsidiaries. You may use this
    software and any derivatives exclusively with Microchip products.

    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED
    WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A
    PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION
    WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION.

    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE,
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS
    BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE
    FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS IN
    ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF ANY,
    THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.

    MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE
    TERMS.
*/

/**
  Section: Included Files
*/
#include <xc.h>
#define FCY 32000000UL
#include <libpic30.h>   // add this so we can use "__delay"

#include "mcc_generated_files/system.h"
#include "mcc_generated_files/pin_manager.h"
#include "mcc_generated_files/uart1.h"
#include "mcc_generated_files/tmr1.h"
#include "mcc_generated_files/tmr2.h"
#include "mcc_generated_files/tmr4.h"
#include "mcc_generated_files/tmr5.h"
#include "Application/Global.h"
#include "Application/Control.h"
#include "Application/Model.h"
#include "BSP/PID.h"
#include "BSP/Inputs.h"
#include "BSP/PWM.h"
#include "BSP/Temperature.h"
#include "BSP/Timer_1ms.h"
#include "BSP/Misc.h"
#include "BSP/sk6812.h"
#include "BSP/Errors.h"
#include "BSP/Misc.h"

#include "QC/adc_drive.h"
#include "QC/UartPython.h"
#include "QC/UartCommands.h"

#include "lib/lib_system.h"
#include "lib/lib_comm.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

GlobalControl global; //specify global control variables set through user
GlobalStatus status;
GlobalConfig config;
GlobalAttribute model;
PIDControl pid; //specify PIDControl instance
pinInputs_st pin;
elementCtrl_st ssr;
extern PythonUART pyuart;

void PIDSetup(void){ 
    pid.setpoint = 90.0;
    pid.sampleTime = 1.0; 
    pid.mode = AUTOMATIC; 
    pid.controllerDirection = DIRECT;
}

/**************************************************************
                         Main application
 **************************************************************/
int main(void)
 {
    float readValue_f32 = 0.0;
    int32_t readValue_s32 = 0;
    
    SYSTEM_Initialize();    // initialize the device
    RCONbits.SWDTEN = 0;
    SYSTEM_init();
    
    ADC1_Enable();
    ADC1_SoftwareTriggerDisable();
    
    __delay_ms(100);
    SK6812B_SetLED(0, BLACK);
    __delay_ms(100);
    
    //Interrupt Handlers
    TMR5_SetInterruptHandler(adc_isr);
    STAT1_SetInterruptHandler(w1_stat_isr);
    STAT2_SetInterruptHandler(w2_stat_isr);
    LMC_SetInterruptHandler(lmcsw_isr);
    MAN_HL_SetInterruptHandler(manhighlimit_isr); 
    AUTO_HL_SetInterruptHandler(autohighlimit_isr);
    E_IN_SetInterruptHandler(eheat_isr);
    HI_SetInterruptHandler(hightemp_isr);
    DUAL_SetInterruptHandler(dualfuel_isr);
    BIT1_SetInterruptHandler(ReadZone1Temp);      // in Inputs.c

    DIP1_SetInterruptHandler(SetZone2Temp);
    DIP2_SetInterruptHandler(SetZone2Temp);
    DIP3_SetInterruptHandler(SetZone2Temp);
    DIP4_SetInterruptHandler(dip4_isr);

//    ReadInputs();
    controlInitialize(); //initialize interrupts for control loop
//    Reset_Seq();    // go run reset sequence in Misc.c
//    ReadInputs();
    initializeElementTypes();
    //ReadInputs(); // go read inputs, set flags and LEDs accordinglReadZone1TempeadSw1();  // get heat set point 
     
    PIDInit(&pid, 5, 0.06, 2, 1.0, 0.0, 100.0, AUTOMATIC, DIRECT); //new faster response PID gain
    PIDSetup();

    TMR2_SetInterruptHandler(c_millis_isr);
    
    ReadInputs();
    RCONbits.SWDTEN = 1;
       
    while (1)
    {   
//        controlTasks(); //Main control loop
        testing(); // ## delete after testing ##
        ClrWdt();  // Clear Watch dog
        
        if(global.boilerModelSelected != global.boilerModel)
        {
            Reset_Seq();    // go run reset sequence in Misc.c
            ReadInputs();
            initializeElementTypes();
        }
       
        SYSTEM_sync();

        for (uint8_t i = 0; i < COMM_MAX_ELEMENTS; i++)
        {
          commDataType_et type_e = COMM_isUpdated(i);

          switch (type_e)
          {
          case COMM_TYPE_STR:
            //strcpy((char *) ptr, commDataTable[index_u8].s_val.str);
            break;

          case COMM_TYPE_INT:
            COMM_getData(i, (void *)&readValue_s32);
            printf("s32: [%d] %ld\n\r", i, readValue_s32);
            break;

          case COMM_TYPE_FLOAT:
            COMM_getData(i, (void *)&readValue_f32);
            printf("f32: [%d] %.2f\n\r", i, (double)readValue_f32);
            break;

          default:
            break;
          }
        }
    }
    return 1;
} // End of main
