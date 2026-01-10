/**
  PIN MANAGER Generated Driver File

  @Company:
    Microchip Technology Inc.

  @File Name:
    pin_manager.c

  @Summary:
    This is the generated manager file for the PIC24 / dsPIC33 / PIC32MM MCUs device.  This manager
    configures the pins direction, initial state, analog setting.
    The peripheral pin select, PPS, configuration is also handled by this manager.

  @Description:
    This source file provides implementations for PIN MANAGER.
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
    Section: Includes
*/

#include <xc.h>
#include <stdio.h>
#include "pin_manager.h"

/**
 Section: File specific functions
*/
void (*AUTO_HL_InterruptHandler)(void) = NULL;
void (*E_IN_InterruptHandler)(void) = NULL;
void (*HI_InterruptHandler)(void) = NULL;
void (*BIT2_InterruptHandler)(void) = NULL;
void (*BIT1_InterruptHandler)(void) = NULL;
void (*STAT1_InterruptHandler)(void) = NULL;
void (*BIT4_InterruptHandler)(void) = NULL;
void (*DUAL_InterruptHandler)(void) = NULL;
void (*LMC_InterruptHandler)(void) = NULL;
void (*MAN_HL_InterruptHandler)(void) = NULL;
void (*DIP2_InterruptHandler)(void) = NULL;
void (*DIP1_InterruptHandler)(void) = NULL;
void (*STAT2_InterruptHandler)(void) = NULL;
void (*DIP3_InterruptHandler)(void) = NULL;
void (*DIP4_InterruptHandler)(void) = NULL;

/**
 Section: Driver Interface Function Definitions
*/
void PIN_MANAGER_Initialize (void)
{
    /****************************************************************************
     * Setting the Output Latch SFR(s)
     ***************************************************************************/
    LATB = 0x8000;
    LATC = 0x0000;
    LATD = 0x0000;
    LATE = 0x0000;
    LATF = 0x0020;
    LATG = 0x0000;

    /****************************************************************************
     * Setting the GPIO Direction SFR(s)
     ***************************************************************************/
    TRISB = 0x4C43;
    TRISC = 0x7000;
    TRISD = 0x0C79;
    TRISE = 0x00CC;
    TRISF = 0x0018;
    TRISG = 0x0184;

    /****************************************************************************
     * Setting the Weak Pull Up and Weak Pull Down SFR(s)
     ***************************************************************************/
    CNPDB = 0x0000;
    CNPDC = 0x0000;
    CNPDD = 0x0000;
    CNPDE = 0x0000;
    CNPDF = 0x0000;
    CNPDG = 0x0000;
    CNPUB = 0x0000;
    CNPUC = 0x0000;
    CNPUD = 0x0000;
    CNPUE = 0x0000;
    CNPUF = 0x0000;
    CNPUG = 0x0000;
    IOCPDB = 0x0000;
    IOCPDC = 0x0000;
    IOCPDD = 0x0000;
    IOCPDE = 0x0000;
    IOCPDF = 0x0000;
    IOCPDG = 0x0000;
    IOCPUB = 0x0000;
    IOCPUC = 0x0000;
    IOCPUD = 0x0000;
    IOCPUE = 0x0000;
    IOCPUF = 0x0000;
    IOCPUG = 0x0000;

    /****************************************************************************
     * Setting the Open Drain SFR(s)
     ***************************************************************************/
    ODCB = 0x0000;
    ODCC = 0x0000;
    ODCD = 0x0000;
    ODCE = 0x0000;
    ODCF = 0x0000;
    ODCG = 0x0000;

    /****************************************************************************
     * Setting the Analog/Digital Configuration SFR(s)
     ***************************************************************************/
    ANSB = 0x4C00;
    ANSD = 0x0800;
    ANSE = 0x0000;
    ANSG = 0x0000;
    
    /****************************************************************************
     * Set the PPS
     ***************************************************************************/
    __builtin_write_OSCCONL(OSCCON & 0xbf); // unlock PPS

    RPOR14bits.RP29R = 0x0003;    //RB15->UART1:U1TX
    RPOR4bits.RP8R = 0x0022;    //RB8->MCCP7:OCM7A
    RPOR8bits.RP17R = 0x0005;    //RF5->UART2:U2TX
    RPINR19bits.U2RXR = 0x0010;    //RF3->UART2:U2RX
    RPOR16bits.RP33R = 0x0007;    //RD7->SPI1:SDO1
    RPOR3bits.RP7R = 0x0024;    //RB7->MCCP8:OCM8A
    RPINR18bits.U1RXR = 0x000A;    //RF4->UART1:U1RX

    __builtin_write_OSCCONL(OSCCON | 0x40); // lock PPS
    
    /****************************************************************************
     * Interrupt On Change: any
     ***************************************************************************/
    IOCNBbits.IOCNB6 = 1;    //Pin : RB6
    IOCNCbits.IOCNC12 = 1;    //Pin : RC12
    IOCNCbits.IOCNC13 = 1;    //Pin : RC13
    IOCNDbits.IOCND10 = 1;    //Pin : RD10
    IOCNDbits.IOCND3 = 1;    //Pin : RD3
    IOCNDbits.IOCND4 = 1;    //Pin : RD4
    IOCNDbits.IOCND5 = 1;    //Pin : RD5
    IOCNDbits.IOCND6 = 1;    //Pin : RD6
    IOCNEbits.IOCNE2 = 1;    //Pin : RE2
    IOCNEbits.IOCNE3 = 1;    //Pin : RE3
    IOCNEbits.IOCNE6 = 1;    //Pin : RE6
    IOCNEbits.IOCNE7 = 1;    //Pin : RE7
    IOCNGbits.IOCNG2 = 1;    //Pin : RG2
    IOCNGbits.IOCNG7 = 1;    //Pin : RG7
    IOCNGbits.IOCNG8 = 1;    //Pin : RG8
    IOCPBbits.IOCPB6 = 1;    //Pin : RB6
    IOCPCbits.IOCPC12 = 1;    //Pin : RC12
    IOCPCbits.IOCPC13 = 1;    //Pin : RC13
    IOCPDbits.IOCPD10 = 1;    //Pin : RD10
    IOCPDbits.IOCPD3 = 1;    //Pin : RD3
    IOCPDbits.IOCPD4 = 1;    //Pin : RD4
    IOCPDbits.IOCPD5 = 1;    //Pin : RD5
    IOCPDbits.IOCPD6 = 1;    //Pin : RD6
    IOCPEbits.IOCPE2 = 1;    //Pin : RE2
    IOCPEbits.IOCPE3 = 1;    //Pin : RE3
    IOCPEbits.IOCPE6 = 1;    //Pin : RE6
    IOCPEbits.IOCPE7 = 1;    //Pin : RE7
    IOCPGbits.IOCPG2 = 1;    //Pin : RG2
    IOCPGbits.IOCPG7 = 1;    //Pin : RG7
    IOCPGbits.IOCPG8 = 1;    //Pin : RG8
    /****************************************************************************
     * Interrupt On Change: flag
     ***************************************************************************/
    IOCFBbits.IOCFB6 = 0;    //Pin : RB6
    IOCFCbits.IOCFC12 = 0;    //Pin : RC12
    IOCFCbits.IOCFC13 = 0;    //Pin : RC13
    IOCFDbits.IOCFD10 = 0;    //Pin : RD10
    IOCFDbits.IOCFD3 = 0;    //Pin : RD3
    IOCFDbits.IOCFD4 = 0;    //Pin : RD4
    IOCFDbits.IOCFD5 = 0;    //Pin : RD5
    IOCFDbits.IOCFD6 = 0;    //Pin : RD6
    IOCFEbits.IOCFE2 = 0;    //Pin : RE2
    IOCFEbits.IOCFE3 = 0;    //Pin : RE3
    IOCFEbits.IOCFE6 = 0;    //Pin : RE6
    IOCFEbits.IOCFE7 = 0;    //Pin : RE7
    IOCFGbits.IOCFG2 = 0;    //Pin : RG2
    IOCFGbits.IOCFG7 = 0;    //Pin : RG7
    IOCFGbits.IOCFG8 = 0;    //Pin : RG8
    /****************************************************************************
     * Interrupt On Change: config
     ***************************************************************************/
    PADCONbits.IOCON = 1;    //Config for PORTD
    
    /* Initialize IOC Interrupt Handler*/
    AUTO_HL_SetInterruptHandler(&AUTO_HL_CallBack);
    E_IN_SetInterruptHandler(&E_IN_CallBack);
    HI_SetInterruptHandler(&HI_CallBack);
    BIT2_SetInterruptHandler(&BIT2_CallBack);
    BIT1_SetInterruptHandler(&BIT1_CallBack);
    STAT1_SetInterruptHandler(&STAT1_CallBack);
    BIT4_SetInterruptHandler(&BIT4_CallBack);
    DUAL_SetInterruptHandler(&DUAL_CallBack);
    LMC_SetInterruptHandler(&LMC_CallBack);
    MAN_HL_SetInterruptHandler(&MAN_HL_CallBack);
    DIP2_SetInterruptHandler(&DIP2_CallBack);
    DIP1_SetInterruptHandler(&DIP1_CallBack);
    STAT2_SetInterruptHandler(&STAT2_CallBack);
    DIP3_SetInterruptHandler(&DIP3_CallBack);
    DIP4_SetInterruptHandler(&DIP4_CallBack);
    
    /****************************************************************************
     * Interrupt On Change: Interrupt Enable
     ***************************************************************************/
    IFS1bits.IOCIF = 0; //Clear IOCI interrupt flag
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void __attribute__ ((weak)) AUTO_HL_CallBack(void)
{

}

void __attribute__ ((weak)) E_IN_CallBack(void)
{

}

void __attribute__ ((weak)) HI_CallBack(void)
{

}

void __attribute__ ((weak)) BIT2_CallBack(void)
{

}

void __attribute__ ((weak)) BIT1_CallBack(void)
{

}

void __attribute__ ((weak)) STAT1_CallBack(void)
{

}

void __attribute__ ((weak)) BIT4_CallBack(void)
{

}

void __attribute__ ((weak)) DUAL_CallBack(void)
{

}

void __attribute__ ((weak)) LMC_CallBack(void)
{

}

void __attribute__ ((weak)) MAN_HL_CallBack(void)
{

}

void __attribute__ ((weak)) DIP2_CallBack(void)
{

}

void __attribute__ ((weak)) DIP1_CallBack(void)
{

}

void __attribute__ ((weak)) STAT2_CallBack(void)
{

}

void __attribute__ ((weak)) DIP3_CallBack(void)
{

}

void __attribute__ ((weak)) DIP4_CallBack(void)
{

}

void AUTO_HL_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    AUTO_HL_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void AUTO_HL_SetIOCInterruptHandler(void *handler)
{ 
    AUTO_HL_SetInterruptHandler(handler);
}

void E_IN_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    E_IN_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void E_IN_SetIOCInterruptHandler(void *handler)
{ 
    E_IN_SetInterruptHandler(handler);
}

void HI_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    HI_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void HI_SetIOCInterruptHandler(void *handler)
{ 
    HI_SetInterruptHandler(handler);
}

void BIT2_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    BIT2_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void BIT2_SetIOCInterruptHandler(void *handler)
{ 
    BIT2_SetInterruptHandler(handler);
}

void BIT1_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    BIT1_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void BIT1_SetIOCInterruptHandler(void *handler)
{ 
    BIT1_SetInterruptHandler(handler);
}

void STAT1_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    STAT1_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void STAT1_SetIOCInterruptHandler(void *handler)
{ 
    STAT1_SetInterruptHandler(handler);
}

void BIT4_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    BIT4_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void BIT4_SetIOCInterruptHandler(void *handler)
{ 
    BIT4_SetInterruptHandler(handler);
}

void DUAL_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    DUAL_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void DUAL_SetIOCInterruptHandler(void *handler)
{ 
    DUAL_SetInterruptHandler(handler);
}

void LMC_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    LMC_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void LMC_SetIOCInterruptHandler(void *handler)
{ 
    LMC_SetInterruptHandler(handler);
}

void MAN_HL_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    MAN_HL_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void MAN_HL_SetIOCInterruptHandler(void *handler)
{ 
    MAN_HL_SetInterruptHandler(handler);
}

void DIP2_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    DIP2_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void DIP2_SetIOCInterruptHandler(void *handler)
{ 
    DIP2_SetInterruptHandler(handler);
}

void DIP1_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    DIP1_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void DIP1_SetIOCInterruptHandler(void *handler)
{ 
    DIP1_SetInterruptHandler(handler);
}

void STAT2_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    STAT2_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void STAT2_SetIOCInterruptHandler(void *handler)
{ 
    STAT2_SetInterruptHandler(handler);
}

void DIP3_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    DIP3_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void DIP3_SetIOCInterruptHandler(void *handler)
{ 
    DIP3_SetInterruptHandler(handler);
}

void DIP4_SetInterruptHandler(void (* InterruptHandler)(void))
{ 
    IEC1bits.IOCIE = 0; //Disable IOCI interrupt
    DIP4_InterruptHandler = InterruptHandler; 
    IEC1bits.IOCIE = 1; //Enable IOCI interrupt
}

void DIP4_SetIOCInterruptHandler(void *handler)
{ 
    DIP4_SetInterruptHandler(handler);
}

/* Interrupt service routine for the IOCI interrupt. */
void __attribute__ (( interrupt, no_auto_psv )) _IOCInterrupt ( void )
{
    if(IFS1bits.IOCIF == 1)
    {
        if(IOCFBbits.IOCFB6 == 1)
        {
            if(AUTO_HL_InterruptHandler) 
            { 
                AUTO_HL_InterruptHandler(); 
            }
            
            IOCFBbits.IOCFB6 = 0;  //Clear flag for Pin - RB6

        }
        
        if(IOCFCbits.IOCFC13 == 1)
        {
            if(E_IN_InterruptHandler) 
            { 
                E_IN_InterruptHandler(); 
            }
            
            IOCFCbits.IOCFC13 = 0;  //Clear flag for Pin - RC13

        }
        
        if(IOCFCbits.IOCFC12 == 1)
        {
            if(HI_InterruptHandler) 
            { 
                HI_InterruptHandler(); 
            }
            
            IOCFCbits.IOCFC12 = 0;  //Clear flag for Pin - RC12

        }
        
        if(IOCFDbits.IOCFD4 == 1)
        {
            if(BIT2_InterruptHandler) 
            { 
                BIT2_InterruptHandler(); 
            }
            
            IOCFDbits.IOCFD4 = 0;  //Clear flag for Pin - RD4

        }
        
        if(IOCFDbits.IOCFD3 == 1)
        {
            if(BIT1_InterruptHandler) 
            { 
                BIT1_InterruptHandler(); 
            }
            
            IOCFDbits.IOCFD3 = 0;  //Clear flag for Pin - RD3

        }
        
        if(IOCFDbits.IOCFD6 == 1)
        {
            if(STAT1_InterruptHandler) 
            { 
                STAT1_InterruptHandler(); 
            }
            
            IOCFDbits.IOCFD6 = 0;  //Clear flag for Pin - RD6

        }
        
        if(IOCFDbits.IOCFD5 == 1)
        {
            if(BIT4_InterruptHandler) 
            { 
                BIT4_InterruptHandler(); 
            }
            
            IOCFDbits.IOCFD5 = 0;  //Clear flag for Pin - RD5

        }
        
        if(IOCFDbits.IOCFD10 == 1)
        {
            if(DUAL_InterruptHandler) 
            { 
                DUAL_InterruptHandler(); 
            }
            
            IOCFDbits.IOCFD10 = 0;  //Clear flag for Pin - RD10

        }
        
        if(IOCFEbits.IOCFE3 == 1)
        {
            if(LMC_InterruptHandler) 
            { 
                LMC_InterruptHandler(); 
            }
            
            IOCFEbits.IOCFE3 = 0;  //Clear flag for Pin - RE3

        }
        
        if(IOCFEbits.IOCFE2 == 1)
        {
            if(MAN_HL_InterruptHandler) 
            { 
                MAN_HL_InterruptHandler(); 
            }
            
            IOCFEbits.IOCFE2 = 0;  //Clear flag for Pin - RE2

        }
        
        if(IOCFEbits.IOCFE7 == 1)
        {
            if(DIP2_InterruptHandler) 
            { 
                DIP2_InterruptHandler(); 
            }
            
            IOCFEbits.IOCFE7 = 0;  //Clear flag for Pin - RE7

        }
        
        if(IOCFEbits.IOCFE6 == 1)
        {
            if(DIP1_InterruptHandler) 
            { 
                DIP1_InterruptHandler(); 
            }
            
            IOCFEbits.IOCFE6 = 0;  //Clear flag for Pin - RE6

        }
        
        if(IOCFGbits.IOCFG2 == 1)
        {
            if(STAT2_InterruptHandler) 
            { 
                STAT2_InterruptHandler(); 
            }
            
            IOCFGbits.IOCFG2 = 0;  //Clear flag for Pin - RG2

        }
        
        if(IOCFGbits.IOCFG7 == 1)
        {
            if(DIP3_InterruptHandler) 
            { 
                DIP3_InterruptHandler(); 
            }
            
            IOCFGbits.IOCFG7 = 0;  //Clear flag for Pin - RG7

        }
        
        if(IOCFGbits.IOCFG8 == 1)
        {
            if(DIP4_InterruptHandler) 
            { 
                DIP4_InterruptHandler(); 
            }
            
            IOCFGbits.IOCFG8 = 0;  //Clear flag for Pin - RG8

        }
        
        
        // Clear the flag
        IFS1bits.IOCIF = 0;
    }
}

