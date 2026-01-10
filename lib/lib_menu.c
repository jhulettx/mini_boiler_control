#include <stdio.h>
#include <string.h>

#include "lib_menu.h"
#include "lib_system.h"
#include "lib_comm.h"
#include "lib_delay.h"
#include "lib_packet.h"
#include "lib_ringBuffer.h"
#include "./../mcc_generated_files/uart1.h"
#include "../mcc_generated_files/clock.h"
#include <xc.h>

#include "../QC/UartPython.h"
#include "../QC/UartCommands.h"

#define PACKET_DELIMITER '#'
qcSerialPacket_st qc_rxPacket = {0};

static uint8_t hashCount_u8 = 0;

// typedef void (*pktCallBack_t)(serialPacket_st *ps_Pkt);

extern PythonUART pyuart;
extern GlobalControl global;

typedef void (*menuFunPtr_t)(uint8_t inputVal_u8);

typedef struct
{
    char menuSelection_u8;
    uint8_t menuIndex_u8;
    uint8_t numOfMenuOptions_u8;
    const char **menuOptions;
    menuFunPtr_t menuCallBackFunPtr;
} menuConfigTable_st;

static menusLibModule_et e_CurrentMenu = LIB_MODULE_MAIN_MENU;

const char *pMainMenuOptions[] = {"Main Menu", "1: System", "2: Comm", "3: Data", "4: QC Menu", "5: QC Channel Menu", "6: QC Action Menu"};
const char *pSystemeMenuOptions[] = {"System Menu", "1: Status", "2: Config", "9: Restart"};
const char *pCommMenuOptions[] = {"Comm Menu", "1: Interval dump", "2: Send status", "3: Send events", "4: Send config", "5: Ping status", "6: Ping events", "7: Ping config", "8: Ping Status Interval", "9: Ping Events Interval"};
const char *pDataMenuOptions[] = {"Data Menu", "1: Data dump", "2: Status inc", "3: Events inc", "4: Config inc"};

const char *pQCMenuOptions[] = {"QC Menu", "C or c: Channel", "S or s: Send State Message", "E or e: End of Test", "R or r: Reset Board", "-: Return to Previous Menu"};
const char *pChannelMenuOptions[] = {"QC Channel Menu", "0: Stage 1 Element", "1: Stage 2 Element", "2: Zone 1 Pump", "3: Zone 2 Pump", "4: Gas Boiler Output", "5: Master Pump", "-: Return to Previous Menu"};
const char *pActionMenuOptions[] = {"QC Channel Action Menu", "0: OFF", "1: ON", "-: Return to Previous Menu"};

static void menu_processInput(uint8_t inputVal_u8);
static void menu_printOptions(uint8_t moduleNum_u8, const char **ptr, uint8_t menuLen_u8);
static void menu_printCurrentMenu();
static void menu_processMainMenu(uint8_t inputVal_u8);
static void menu_printDeviceInfo();
static void menu_printLicense();
static void menu_comm(uint8_t inputVal_u8);
static void menu_data(uint8_t inputVal_u8);
static void menu_system(uint8_t inputVal_u8);
static void menu_switch(menusLibModule_et e_menu);
static void menu_printFooterWithOptions();
static void menu_printFooter();
static void menu_printHeader(const char *ptr);

static void menu_qc(uint8_t inputVal_u8);
static void menu_channel(uint8_t inputVal_u8);
static void menu_action(uint8_t inputVal_u8);

#define NUM_OF_OPTIONS(op) ((sizeof(op)) / (sizeof(op[0])))
const menuConfigTable_st menuConfigTable[LIB_MODULE_MAX] =
    {
        {'m', LIB_MODULE_MAIN_MENU,  NUM_OF_OPTIONS(pMainMenuOptions),    pMainMenuOptions,    menu_processMainMenu},
        {'1', LIB_MODULE_SYSTEM,     NUM_OF_OPTIONS(pSystemeMenuOptions), pSystemeMenuOptions, menu_system         },
        {'2', LIB_MODULE_COMM,       NUM_OF_OPTIONS(pCommMenuOptions),    pCommMenuOptions,    menu_comm           },
        {'3', LIB_MODULE_DATA,       NUM_OF_OPTIONS(pDataMenuOptions),    pDataMenuOptions,    menu_data           },
        {'4', LIB_MODULE_QC,         NUM_OF_OPTIONS(pQCMenuOptions),      pQCMenuOptions,      menu_qc             },
        {'5', LIB_MODULE_CHANNEL,    NUM_OF_OPTIONS(pChannelMenuOptions), pChannelMenuOptions, menu_channel        },
        {'6', LIB_MODULE_ACTION,     NUM_OF_OPTIONS(pActionMenuOptions),  pActionMenuOptions,  menu_action         },
        
};

#define PRINTF printf

void MENU_sync()
{
    uint8_t ch_u8;

    if (UART1_IsRxReady())
    {
        ch_u8 = UART1_Read();
        menu_processInput(ch_u8);
    }
}

static void menu_printHeader(const char *ptr)
{
    PRINTF("\n\r-----------------------------\n\r");
    PRINTF("       %s\n\r", ptr);
    PRINTF("-----------------------------\n\r");
}

static void menu_printFooterWithOptions()
{
    PRINTF("\n\r*****\n\rp: Current Menu \n\rm: Main Menu\n\r");
    menu_printFooter();
}

static void menu_printFooter()
{
    PRINTF("-----------------------------\n\r");
    PRINTF("-----------------------------\n\r");
}

static void menu_printOptions(uint8_t moduleNum_u8, const char **ptr, uint8_t menuLen_u8)
{
    menu_printHeader(ptr[0]);

    for (uint8_t i = 1; i < menuLen_u8; i++)
    {
        PRINTF("%s\n\r", ptr[i]);
    }

    if (0 == strcmp(ptr[0], "Main Menu"))
    {
        menu_printFooter();
    }
    else
    {
        menu_printFooterWithOptions();
    }
}

static void menu_printCurrentMenu()
{
    if(!global.inTestMode)
    {       
        for (uint8_t i = 0; i < LIB_MODULE_MAX; i++)
        {
            if (menuConfigTable[i].menuIndex_u8 == e_CurrentMenu)
            {
                menu_printOptions(e_CurrentMenu, menuConfigTable[i].menuOptions, menuConfigTable[i].numOfMenuOptions_u8);

                break;
            }
        }
    }
}

#if (CLIENT_LICENSE_END_TIME)
static uint8_t vCnt = 0;
#endif

static void menu_processInput(uint8_t inputVal_u8)
{
    uint8_t i;
    inputVal_u8 = (uint8_t)util_toLower(inputVal_u8);
    
    static uint8_t ipPacketStatus_e = 0;

    if ((inputVal_u8 == '\n') || (inputVal_u8 == '\r'))
    {
        return; //  Ignore Enter key, else it keeps printing the menu options
    }
    
    if(inputVal_u8 == PACKET_DELIMITER || hashCount_u8 > 0) //enter if '#' or '#' count is greater than zero.
    {
        switch (ipPacketStatus_e)
        {
            case QC_HASH:
                if (inputVal_u8 == PACKET_DELIMITER)
                {
                    global.inTestMode = true;//exit test mode by resetting flag, re-enables control tasks 
                    hashCount_u8++;
                    switch(hashCount_u8)
                    {
                        case 0:
                            break;
                        case 1:
                            ipPacketStatus_e = QC_TYPE; //move to receive CMD
                            menu_switch(LIB_MODULE_QC);
                            break;
                        case 2:
                            ipPacketStatus_e = QC_CHANNEL; //move to receive Channel
                            break;
                        case 3:
                            ipPacketStatus_e = QC_ACTION; //move to receive Action
                            break;
                        case 4: 
                            ipPacketStatus_e = QC_HASH; //move to receive Action
                            hashCount_u8 = 0;
                            break;
                        default:
                            //PRINTF("-------INVALID TEST CMD - HASH RESET-------\n\r");
                            clearCommand();
                            hashCount_u8 = 0;
                            break; 
                    }
                    //ipPacketStatus_e = QC_TYPE;
                    // printf("\n PKT_START: \n");
                }
                else
                {
                   //PRINTF("\n-------ERROR: EXPECTING a '#' NEXT-------\n\r"); 
                }
                break;

            case QC_TYPE: //receive command type
                ipPacketStatus_e = QC_HASH; //move back to receive next hash (second #).
                break;
            case QC_CHANNEL: //receive channel number
                ipPacketStatus_e = QC_HASH; //move back to receive next hash (second #).
                break;
            case QC_ACTION: //received qc action
                ipPacketStatus_e = QC_HASH; //move back to receive next hash (second #).
                break;
            default:
                break;
        }
    }

    switch (inputVal_u8)
    {
    case 'l':
        menu_printLicense();
        break;

    case 'm':
        menu_switch(LIB_MODULE_MAIN_MENU);
        clearCommand();
        hashCount_u8 = 0; //reset QC # count so to allow new receipt of '#' test messages
        global.inTestMode = false;
        break;

    case 'p': // Print the Present menu //used to be c
        menu_printCurrentMenu();
        break;

    case 'r':
        __asm__ volatile ("reset");
        //SYSTEM_restart(2000);
        break;

    case 'i': // Print Device Info //used to be 
        menu_printDeviceInfo();
        break;
    default:
    {
        for (i = 0; i < LIB_MODULE_MAX; i++)
        {
            if (menuConfigTable[i].menuIndex_u8 == e_CurrentMenu)
            {
                menuConfigTable[i].menuCallBackFunPtr(inputVal_u8);
                break;
            }
        }
        if (i >= LIB_MODULE_MAX)
        {
            menu_printCurrentMenu(); 
        }
    }
    }
}

static void menu_processMainMenu(uint8_t inputVal_u8)
{
    uint8_t i;
    for (i = 0; i < LIB_MODULE_MAX; i++)
    {
        if (inputVal_u8 == menuConfigTable[i].menuSelection_u8)
        {
            menu_switch(menuConfigTable[i].menuIndex_u8);
            break;
        }
    }

    if (i >= LIB_MODULE_MAX)
    {
        menu_printCurrentMenu(); 
    }
}

static void menu_system(uint8_t inputVal_u8)
{
    switch (inputVal_u8)
    {
    case '1':
        menu_printDeviceInfo();
        break;

    case '2':
        menu_printHeader("Device Config");
        //  FLASH_printConfig();
        menu_printFooter();
        break;

    case '9':
        SYSTEM_restart(2000);
        break;

    default:
        break;
    } // switch
}

static void menu_comm(uint8_t inputVal_u8)
{
    switch (inputVal_u8)
    {
    case '1':
        menu_printHeader("Comm Intervals");
        COMM_dumpInvervals();
        menu_printFooter();
        break;

    case '2':
        COMM_sendPingResponse(SPING_STS);
        break;

    case '3':
        COMM_sendPingResponse(SPING_EVENTS);
        break;

    case '4':
        COMM_sendPingResponse(SPING_CFG);
        break;

    case '5':
        COMM_sendPingRequest(SPING_STS);
        break;

    case '6':
        COMM_sendPingRequest(SPING_EVENTS);
        break;

    case '7':
        COMM_sendPingRequest(SPING_CFG);
        break;
        
    case '8':
        COMM_sendPingRequest(SPING_STS_INTERVAL);
        break;
        
    case '9':
        COMM_sendPingRequest(SPING_EVENTS_INTERVAL);
        break;

    default:
        break;
    } // switch
}

void menu_incrementData(uint8_t index_u8, uint8_t endIndex_u8)
{
    float readValue_f32 = 0.0;
    int readValue_s32 = 0;
    for (int i = index_u8; ((i < COMM_MAX_ELEMENTS) && (i <= endIndex_u8)); i++)
    {
        if (i < COMM_MAX_ELEMENTS)
        {
            uint8_t type_e = COMM_getDataType(i);

            switch (type_e)
            {
            case COMM_TYPE_STR:
                // strcpy((char *) ptr, commDataTable[index_u8].s_val.str);
                break;

            case COMM_TYPE_INT:
                COMM_getData(i, (void *)&readValue_s32);
                readValue_s32++;
                COMM_sendData(i, (void *)&readValue_s32);
                //                printf("s32: [%d] %ld\n\r", i, readValue_s32);
                break;

            case COMM_TYPE_FLOAT:
                COMM_getData(i, (void *)&readValue_f32);
                readValue_f32 += 1.1;
                COMM_sendData(i, (void *)&readValue_f32);
                //                printf("f32: [%d] %.2f\n\r", i, (double)readValue_f32);
                break;
            }
        }
    }
}

static void menu_data(uint8_t inputVal_u8)
{
    switch (inputVal_u8)
    {
    case '1':
        menu_printHeader("Comm data");
        COMM_dumpTable();
        menu_printFooter();
        break;

    case '2':
        menu_incrementData(COMM_STS_01, COMM_STS_08);
        break;

    case '3':
        menu_incrementData(COMM_EVENT_01, COMM_EVENT_19);
        break;

    case '4':
        menu_incrementData(COMM_CFG_01, COMM_CFG_14);
        break;

    default:
        break;
    } // switch
}

static void menu_qc(uint8_t inputVal_u8)
{
    if(inputVal_u8 == '#')
    {
        if(pyuart.currCmd == 'c' || pyuart.currCmd == 'C') //valid command type received to advance to Channels
        {
            menu_switch(LIB_MODULE_CHANNEL);
        }
        return;
    }
    
    qc_rxPacket.command_ch = inputVal_u8;
    switch (qc_rxPacket.command_ch)
    {
        case 'c':
            pyuart.currCmd = inputVal_u8;
            //PRINTF("\n-------Selected 'C' for Command-------\n\r");
            //PRINTF("\n-------EXPECTING a '#' NEXT-------\n\r");
            break;
        case 's':
            pyuart.currCmd = inputVal_u8;
            //PRINTF("\n-------Selected 'S' for SendData-------\n\r");
            doCommand(pyuart.currCmd, pyuart.currChannel, pyuart.currCmdSet);
            hashCount_u8 = 0; //end of command, reset hash count
            break;
        case 'e':
            pyuart.currCmd = inputVal_u8;
            //PRINTF("\n-------Selected 'E' for End Test-------\n\r");
            doCommand(pyuart.currCmd, pyuart.currChannel, pyuart.currCmdSet);
            hashCount_u8 = 0; //end test command, reset hash count
            break; 
        case 'r':
            pyuart.currCmd = inputVal_u8;
            //PRINTF("\n-------Selected 'R' for Immediate Board Reset-------\n\r");
            hashCount_u8 = 0;
            clearCommand();
            __asm__ volatile ("reset");
            break;
        case '#':
            break;
        case '-':
            pyuart.currCmd = '/0';
            menu_switch(LIB_MODULE_MAIN_MENU);
            break;
        default:
            //PRINTF("-------ERROR EXPECTING 'c', 's', 'e', 'r' or '#' restart command-------\n\r");
            clearCommand();
            hashCount_u8 = 0;
            break;
    } 
}

static void menu_channel(uint8_t inputVal_u8)
{
    if(inputVal_u8 == '#')
    {
        if(pyuart.currChannel == '0' || pyuart.currChannel == '1' || pyuart.currChannel == '2' 
                || pyuart.currChannel == '3' || pyuart.currChannel == '4' || pyuart.currChannel == '5') //valid channel received
        {
            menu_switch(LIB_MODULE_ACTION);
        }
        return;
    }
    
    qc_rxPacket.channel_u8 = inputVal_u8;
    switch (inputVal_u8)
    {
    case '0':
        pyuart.currChannel = inputVal_u8;
        //menu_printHeader("Stage 1 Element");
        //PRINTF("\n-------EXPECTING a '#' NEXT-------\n\r");
        //menu_printFooter();
        break;
    case '1':
        pyuart.currChannel = inputVal_u8;
        //menu_printHeader("Stage 2 Element");
        //PRINTF("\n-------EXPECTING a '#' NEXT-------\n\r");
        //menu_printFooter();
        break;
    case '2':
        pyuart.currChannel = inputVal_u8;
        //menu_printHeader("Zone 1 Pump");
        //PRINTF("\n-------EXPECTING a '#' NEXT-------\n\r");
        //menu_printFooter();
        break;
    case '3':
        pyuart.currChannel = inputVal_u8;
        //menu_printHeader("Zone 2 Pump");
        //PRINTF("\n-------EXPECTING a '#' NEXT-------\n\r");
        //menu_printFooter();
        break;
    case '4':
        pyuart.currChannel = inputVal_u8;
        //menu_printHeader("Gas Boiler");
        //PRINTF("\n-------EXPECTING a '#' NEXT-------\n\r");
        //menu_printFooter();
        break;
    case '5':
        pyuart.currChannel = inputVal_u8;
        //menu_printHeader("Master Pump");
        //PRINTF("\n-------EXPECTING a '#' NEXT-------\n\r");
        //menu_printFooter();
        break;
    case '#':
        break;
    case '-':
        menu_switch(LIB_MODULE_QC);
        pyuart.currChannel = '\0';
        break;
    default:
        clearCommand();
        break;
    } // switch
}
static void menu_action(uint8_t inputVal_u8)
{
    if(inputVal_u8 == '#')
    {
        if(pyuart.currCmdSet == '0' || pyuart.currCmdSet == '1') //valid action received
        {
            if(pyuart.currCmdSet == '0')
            {
                //PRINTF("-------TURNED OFF CHANNEL %c----------\n\r", pyuart.currChannel);
                doCommand(pyuart.currCmd, pyuart.currChannel, pyuart.currCmdSet);
                clearCommand();
            }
            if(pyuart.currCmdSet == '1')
            {
                //PRINTF("-------TURNED ON CHANNEL %c----------\n\r", pyuart.currChannel);
                doCommand(pyuart.currCmd, pyuart.currChannel, pyuart.currCmdSet);
                clearCommand();
            }
        }
        return;
    }
    
   
    switch (inputVal_u8)
    {
    case '0':
        pyuart.currCmdSet = inputVal_u8;
        //PRINTF("\n-------EXPECTING a '#' TO FINISH COMMAND-------\n\r");
//        menu_printCurrentMenu();
        break;
    case '1':
        pyuart.currCmdSet = inputVal_u8;
        //PRINTF("\n-------EXPECTING a '#' TO FINISH COMMAND-------\n\r");
//        menu_printCurrentMenu();
        break;
    case '#':
        break;
    case '-':
        menu_switch(LIB_MODULE_CHANNEL);
        pyuart.currCmdSet = '\0';
        break;
    default:
        clearCommand();
        break;
    } // switch
}



static void menu_switch(menusLibModule_et e_menu)
{
    e_CurrentMenu = e_menu;
    if(!global.inTestMode)
    {
        menu_printCurrentMenu();
    }
} // menu_switch

static void menu_printDeviceInfo()
{
    menu_printHeader("Device Info");
    PRINTF("Model      : %s\n\r", COMM_getModel());
    PRINTF("App ver    : %s\n\r", SYSTEM_getAppVersion());
    PRINTF("Build Time : %s %s\n\r", __DATE__, __TIME__);
    PRINTF("Up Time    : %ldms\n\r", millis());
    PRINTF("Comm Baud  : %ld\n\r",(CLOCK_PeripheralFrequencyGet() / (4 * (U2BRG + 1))));
    menu_printFooter();
}

static void menu_printLicense()
{
    menu_printHeader("Device License");

    menu_printFooter();
}

void menu_dataInc()
{
    static uint32_t nextIncTime_u32 = 0;
    if(millis()>nextIncTime_u32)
    {
    nextIncTime_u32=millis()+5000;
    menu_incrementData(COMM_STS_01, COMM_STS_08);
    menu_incrementData(COMM_EVENT_01, COMM_EVENT_19);
//    menu_incrementData(COMM_CFG_01, COMM_CFG_14); 
    }
}