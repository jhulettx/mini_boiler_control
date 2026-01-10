/* 
 * File:   UartPython.h
 * Author: loganbenda
 *
 * Created on March 9, 2022, 12:42 PM
 */

#ifndef UARTPYTHON_H
#define	UARTPYTHON_H

#ifdef	__cplusplus
extern "C" {
#endif

    
#include <libpic30.h>   // add this so we can use "__delay"
#include "../Application/Global.h"
#include "UartCommands.h"
#include <string.h>
#include <xc.h>
#include "../mcc_generated_files/uart1.h"
#include "../mcc_generated_files/uart2.h"
    
#define PRINT_BUFFER_SIZE 255
    
#define UART_BUF_SIZE 100
    
//static uint8_t uartRXMsgBuf[UART_BUF_SIZE];
//static uint8_t rollingUartMsgBuf[UART_BUF_SIZE];
//static uint8_t buffer_count = 0;
//static uint8_t hash_count = 0;

typedef struct
{
    uint8_t sendMsgRdyFlag;
    uint8_t msgRdyFlag;
    int currChannel;
    int currCmdSet;
    char currCmd;
}
PythonUART;

/*********************************************************************
* Function: void UART_TX(unsigned short uart, char c);
*
* Overview: Transmits data to external device by sending one bit at a time to 
 *          the UART TX buffer.
*
* PreCondition: UART enabled
*
* Input:  uart - the uart channel to select and send data through
 *        c - the character to be sent
*
* Output: None
*
********************************************************************/
void UART_TX(unsigned short uart, char c);

/*********************************************************************
* Function: void UART_SEND(unsigned short uart, char str[]);
*
* Overview: Sends an array to an external device via UART_TX()
*
* PreCondition: UART enabled, message constructed
*
* Input:  uart - the uart channel to select and send data through
 *        str[] - the array containing the data to be sent
*
* Output: None
*
********************************************************************/
void UART_SEND(unsigned short uart, char str[]);

/*********************************************************************
* Function: char* fastconcatStr( char* dest, char* src );
*
* Overview: Builds message by concatenating data sent in with saved array
*
* PreCondition: None
*
* Input:  *dest - destination array to hold concatenated message
 *        *src - source array to be added to destination array
*
* Output: concatenated destination array
*
********************************************************************/
char* fastconcatStr( char* dest, char* src );


#ifdef	__cplusplus
}
#endif

#endif	/* UARTPYTHON_H */

