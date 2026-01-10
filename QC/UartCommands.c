/* 
 * File:   UartCommands.c
 * Author: traisanen
 *
 * Created on Dec 20, 2022, 9:22 AM
 */

//*****************************************************************************
// Uart Python Command Assignment Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: The uart python interface for handling QC commands
// 
// Functions: 
//*****************************************************************************
#include "UartCommands.h"

pinOutputs_st output;
extern PythonUART pyuart;
extern GlobalControl global;
extern GlobalStatus status;

#define PRINTF printf

void doCommand(char CMD, int channel, int data)
{   
    if(CMD == 'C' || CMD == 'c')
    {
        switch(channel)
        {
            case '0': 
                if(data == '1')//turn on stage 1 
                    manSSR(STG1, ON);
                else
                    manSSR(STG1, OFF);
                break;
            case '1': 
                if(data == '1')//turn on stage 2
                    manSSR(STG2, ON);
                else
                    manSSR(STG2, OFF);
                break;
            case '2': 
                if(data == '1')
                    ZONEPUMP_IsCommanded(ZONE1, ON);//turn on pump1
                else
                    ZONEPUMP_IsCommanded(ZONE1, OFF);//turn off pump1
                break;
            case '3': 
                if(data == '1')
                    ZONEPUMP_IsCommanded(ZONE2, ON);//turn on pump 2
                else
                    ZONEPUMP_IsCommanded(ZONE2, OFF);//turn off pump 2
                break;
            case '4': 
                if(data == '1')//turn on gas output
                    Output_IsCommanded(EXTBOILER, ON);
                else
                    Output_IsCommanded(EXTBOILER, OFF);
                break;
            case '5': 
                if(data == '1')
                    ZONEPUMP_IsCommanded(MASTER, ON);//turn on pump 2
                else
                    ZONEPUMP_IsCommanded(MASTER, OFF);//turn off pump 2
                break;
            default: 
                break;
        }
        sendCompleteCommand();
    }
    if(CMD == 'S' || CMD == 's')
    {
        SendMsg();
    }
    if(CMD == 'E' || CMD == 'e')
    {
        manSSR(STG1, OFF);//turn of stg1
        manSSR(STG2, OFF);//turn off stg2
        ZONEPUMP_IsCommanded(ZONE1, OFF);//turn off pump1
        ZONEPUMP_IsCommanded(ZONE2, OFF);//turn off pump 2
        ZONEPUMP_IsCommanded(MASTER, OFF);//turn off pump 2
        Output_IsCommanded(EXTBOILER, OFF);//turn off gas boiler
        global.inTestMode = false;//exit test mode by resetting flag, re-enables control tasks
    }
}

void sendCompleteCommand(void)
{
    char cmd_complete = 'S';
    unsigned short uart = 1;
    UART_TX(uart, cmd_complete); //verify to python testing that command received properly
}

void clearCommand(void)
{
    pyuart.currCmd = '\0';
    pyuart.currChannel = '\0'; 
    pyuart.currCmdSet = '\0';
    //PRINTF("-------TEST CMD CLEARED-------\n\r");
}

void getStates(uint16_t intVals[], float floatVals[])
{
    floatVals[0] = status.returnTemp;
    floatVals[1] = status.supplyTemp;
    floatVals[2] = status.outsideTemp;
    
    memset(intVals, 0, sizeof(intVals));
    if(output.stg1 == ON || _RB7)  //RB7_GetValue()
        intVals[0]=1;  
    else  
        intVals[0]=0;
    if(output.stg2 == ON || _RB8) //RB8_GetValue()
        intVals[1]=1;
    else
        intVals[1]=0;
    if(output.pump1 == ON || PUMP1_GetValue() == 1)
        intVals[2]=1;
    else
        intVals[2]=0;
    if(output.pump2 == ON || PUMP2_GetValue() == 1)
        intVals[3]=1;
    else
        intVals[3]=0;
    if(output.gas == ON || EXT_HEAT_GetValue() == 1)
        intVals[4]=1;
    else
        intVals[4]=0;
    if(output.master == ON || MASTER_PUMP_GetValue() == 1)
        intVals[5]=1;
    else
        intVals[5]=0;
}

void SendMsg(void)
{
    uint16_t intVals[6];
    memset(intVals, 0, sizeof(intVals));
    
    float floatVals[3];
    memset(floatVals, 0, sizeof(floatVals));
   
    
    int ch = 0;
    
    char msg[50] = "#D"; //declare message array, beginning with #D
    char* p = msg; 
    char wip[20];
    int msg_len = 0;
    int f = 0;
    
    getStates(intVals, floatVals);
    
    for(ch=0; ch<=8; ch++)
    {
        if(ch==6 || ch==7 || ch==8) //float thermistor channels are 7, 8, 9
        {
            switch(ch)
            {
                case 6: 
                    f = 0;
                    break;
                case 7: 
                    f = 1;
                    break;
                case 8:      
                    f = 2;
                    break;
                default:
                    f = 0;
                    break;
            }
            p = fastconcatStr(p, "#");
            msg_len+= InsertFloatData(floatVals[f], wip);
            p = fastconcatStr(p, wip);

        }
        else
        {
            p = fastconcatStr(p, "#"); //add a hashtag after each value
            msg_len += InsertIntData(intVals[ch], wip); //insert the value of each channel into an array 
            p = fastconcatStr(p, wip); //concatenate array with channel values and message array
        }
    }
    p = fastconcatStr(p, "#"); //add a '#' after all status values are entered
    InsertIntData(msg_len, wip); //add the total number of chars to the wip array to be concatenated into msg[]
    p = fastconcatStr(p, wip); //concatenate the # of chars with the message
    p = fastconcatStr(p, "#\n"); //signify end of data string
    
    UART_SEND(1,msg); //send data out via UART to Python test script
    
    str_empty(wip); //empty arrays for the next status value 
    str_empty(msg);
}
