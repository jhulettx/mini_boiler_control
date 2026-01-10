/* 
 * File:   UartPython.c
 * Author: loganbenda
 *
 * Created on Feb 28, 2022, 1:28 PM
 */

//*****************************************************************************
// Uart Python Communication Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: The uart python interface for handling QC testing functions
// 
// Functions: 
//*****************************************************************************
#include "UartPython.h"


extern GlobalControl global;
PythonUART pyuart;


void UART_TX(unsigned short uart, char c)
{
	if(uart == 1)
    {
		while(U1STAbits.TRMT == 0){   
        }
        U1TXREG = c;
    }
    
}

void UART_SEND(unsigned short uart, char str[])
{
    int i = 0;
    while(str[i] != '\0')
	{
		UART_TX(uart,str[i]);
		i++;
	}
}


char* fastconcatStr( char* dest, char* src )
{
     while (*dest) dest++;
     while (*dest++ = *src++);
     return --dest;
}
