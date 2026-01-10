/**
  MCCP7 Generated Driver File 

  @Company
    Microchip Technology Inc.

  @File Name
    mccp7.c

  @Summary
    This is the generated driver implementation file for the MCCP7 driver using PIC24 / dsPIC33 / PIC32MM MCUs

  @Description
    This header file provides implementations for driver APIs for MCCP7. 
    Generation Information : 
        Product Revision  :  PIC24 / dsPIC33 / PIC32MM MCUs - 1.170.0
        Device            :  PIC24FJ512GL405
    The generated drivers are tested against the following:
        Compiler          :  XC16 v1.61
        MPLAB             :  MPLAB X v5.45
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

#include "mccp7_compare.h"

/** OC Mode.

  @Summary
    Defines the OC Mode.

  @Description
    This data type defines the OC Mode of operation.

*/

static uint16_t         gMCCP7Mode;

/**
  Section: Driver Interface
*/


void MCCP7_COMPARE_Initialize (void)
{
    // CCPON enabled; MOD Dual Edge Compare, Buffered(PWM); CCSEL disabled; CCPSIDL disabled; T32 16 Bit; CCPSLP disabled; TMRPS 1:64; CLKSEL FOSC/2; TMRSYNC disabled; 
    CCP7CON1L = (0x80C5 & 0x7FFF); //Disabling CCPON bit
    //RTRGEN disabled; ALTSYNC disabled; ONESHOT disabled; TRIGEN disabled; OPS Each Time Base Period Match; SYNC MCCP7 Timer; OPSSRC Timer Interrupt Event; 
    CCP7CON1H = 0x00;
    //ASDGM disabled; SSDG disabled; ASDG 0; PWMRSEN disabled; 
    CCP7CON2L = 0x00;
    //ICGSM Level-Sensitive mode; ICSEL ICM7; AUXOUT Disabled; OCAEN enabled; OCBEN disabled; OENSYNC disabled; 
    CCP7CON2H = 0x100;
    //DT 0; 
    CCP7CON3L = 0x00;
    //OETRIG disabled; OSCNT None; POLACE disabled; POLBDF disabled; PSSBDF Tri-state; OUTM Steerable single output; PSSACE Tri-state; 
    CCP7CON3H = 0x00;
    //ICDIS disabled; SCEVT disabled; TRSET disabled; ICOV disabled; ASEVT disabled; ICGARM disabled; TRCLR disabled; 
    CCP7STATL = 0x00;
    //TMR 0; 
    CCP7TMRL = 0x00;
    //TMR 0; 
    CCP7TMRH = 0x00;
    //PR 65535; 
    CCP7PRL = 0xFFFF;
    //PR 0; 
    CCP7PRH = 0x00;
    //CMP 0; 
    CCP7RA = 0x00;
    //CMP 8191; 
    CCP7RB = 0x1FFF;
    //BUF 0; 
    CCP7BUFL = 0x00;
    //BUF 0; 
    CCP7BUFH = 0x00;

    CCP7CON1Lbits.CCPON = 0x1; //Enabling CCP

    gMCCP7Mode = CCP7CON1Lbits.MOD;

}

void __attribute__ ((weak)) MCCP7_COMPARE_CallBack(void)
{
    // Add your custom callback code here
}

void MCCP7_COMPARE_Tasks( void )
{
    if(IFS4bits.CCP7IF)
    {
		// MCCP7 COMPARE callback function 
		MCCP7_COMPARE_CallBack();
		
        IFS4bits.CCP7IF = 0;
    }
}

void __attribute__ ((weak)) MCCP7_COMPARE_TimerCallBack(void)
{
    // Add your custom callback code here
}


void MCCP7_COMPARE_TimerTasks( void )
{
    if(IFS3bits.CCT7IF)
    {
		// MCCP7 COMPARE Timer callback function 
		MCCP7_COMPARE_TimerCallBack();
	
        IFS3bits.CCT7IF = 0;
    }
}

void MCCP7_COMPARE_Start( void )
{
    /* Start the Timer */
    CCP7CON1Lbits.CCPON = true;
}

void MCCP7_COMPARE_Stop( void )
{
    /* Start the Timer */
    CCP7CON1Lbits.CCPON = false;
}

void MCCP7_COMPARE_SingleCompare16ValueSet( uint16_t value )
{   
    CCP7RA = value;
}


void MCCP7_COMPARE_DualCompareValueSet( uint16_t priVal, uint16_t secVal )
{

    CCP7RA = priVal;

    CCP7RB = secVal;
}

void MCCP7_COMPARE_DualEdgeBufferedConfig( uint16_t priVal, uint16_t secVal )
{

    CCP7RA = priVal;

    CCP7RB = secVal;
}

void MCCP7_COMPARE_CenterAlignedPWMConfig( uint16_t priVal, uint16_t secVal )
{

    CCP7RA = priVal;

    CCP7RB = secVal;
}

void MCCP7_COMPARE_EdgeAlignedPWMConfig( uint16_t priVal, uint16_t secVal )
{

    CCP7RA = priVal;

    CCP7RB = secVal;
}

void MCCP7_COMPARE_VariableFrequencyPulseConfig( uint16_t priVal )
{
    CCP7RA = priVal;
}

bool MCCP7_COMPARE_IsCompareCycleComplete( void )
{
    return(IFS4bits.CCP7IF);
}

bool MCCP7_COMPARE_TriggerStatusGet( void )
{
    return( CCP7STATLbits.TRIG );
    
}

void MCCP7_COMPARE_TriggerStatusSet( void )
{
    CCP7STATLbits.TRSET = 1;
}

void MCCP7_COMPARE_TriggerStatusClear( void )
{
    /* Clears the trigger status */
    CCP7STATLbits.TRCLR = 1;
}

bool MCCP7_COMPARE_SingleCompareStatusGet( void )
{
    return( CCP7STATLbits.SCEVT );
}

void MCCP7_COMPARE_SingleCompareStatusClear( void )
{
    /* Clears the trigger status */
    CCP7STATLbits.SCEVT = 0;
    
}
/**
 End of File
*/
