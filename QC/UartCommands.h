/* 
 * File:   UartCommands.h
 * Author: traisanen
 *
 * Created on December 20, 2022, 9:21 AM
 */

#ifndef UARTCOMMANDS_H
#define	UARTCOMMANDS_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <stdint.h> 
#include "UartPython.h"
#include "help_func.h"
#include "../Application/Global.h"
#include "../BSP/Pumps.h"
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define UART_BUF_SIZE 100

/*********************************************************************
* Function: void doCommand(char CMD, int channel, int data);
*
* Overview: assigns tasks based on command received via UART
*
* PreCondition: command received/flagged and in test mode
*
* Input:  CMD - the command character received:
 *              C: turn on/off output
 *              R: software reset
 *              E: end test mode
 *              S: send state message to external device
 *        channel - the selected channel to command
 *              1: stg1
 *              2: stg2
 *              3: pump 1
 *              4: pump 2
 *              5: ext gas boiler
 *              6: inlet temp
 *              7: outlet temp
 *              8: outside temp
 *        data - state to set the channel to (1 = on, 0 = off)
*
* Output: None
*
********************************************************************/
void doCommand(char CMD, int channel, int data);

/*********************************************************************
* Function: void clearCommand(void);
*
* Overview: assigns tasks based on command received via UART
*
* PreCondition: command received/flagged and in test mode
*
* Input:  None
*
* Output: Clear pyuart.currCmd = '\0', pyuart.currChannel = '\0'; pyuart.currCmdSet = '\0';
*
********************************************************************/
void clearCommand(void);

/*********************************************************************
* Function: void sendCompleteCommand(void);
*
* Overview: sends completed msg ('S') received via UART
*
* PreCondition: command received/flagged and in test mode
*
* Input:  None
*
* Output: 'S';
*
********************************************************************/
void sendCompleteCommand(void);

/*********************************************************************
* Function: void SendMsg(void);
*
* Overview: creates and sends state message via UART
*
* PreCondition: 'S' command received
*
* Input:  None
*
* Output: None
*
********************************************************************/
void SendMsg(void);

/*********************************************************************
* Function: void getStates(uint16_t intVals[], float floatVals[]);
*
* Overview: gets the state of each channel and saves it into arrays
*
* PreCondition: 'S' command received
*
* Input:  intVals[] - array to save integer channel states into
 *        floatVals[] - array to save float channel states(temperatures) into
*
* Output: None
*
********************************************************************/
void getStates(uint16_t intVals[], float floatVals[]);

#ifdef	__cplusplus
}
#endif

#endif	/* UARTCOMMANDS_H */

