/*
 * File:   lib_system.c
 * Author: bagwan
 *
 * Created on 1 September, 2023, 11:12 AM
 */

#include "../Application/Debug.h"
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "lib_system.h"
#include "lib_packet.h"
#include "lib_json.h"
#include "lib_utils.h"
#include "lib_comm.h"
#include "lib_delay.h"
#include "lib_menu.h"
#include "lib_print.h"
#include "lib_state.h"
#include "../mcc_generated_files/tmr4.h"

static uint32_t gResetWaitTime_u32 = 0;
static void system_handleEvents();

void SYSTEM_init()
{
    TMR4_SetInterruptHandler(millis_isr);
    PACKET_init(5);
    COMM_init();
    printf("Product:%s, sw Ver:%s %s %s\n\r",PRODUCT_NAME, PIC_VERSION,__DATE__,__TIME__);
    printf("Press 'm' for menu options\n\r");
}

void SYSTEM_sync(void)
{
    
    STATE_sync(); //comment out for QC firmware
    MENU_sync();
    PACKET_sync();
    COMM_sync();
    system_handleEvents();
//    menu_dataInc();
}

void SYSTEM_restart(uint32_t restartDelay_u32)
{
    if (0 == gResetWaitTime_u32)
    {
        gResetWaitTime_u32 = millis() + ((restartDelay_u32 > 2000) ? restartDelay_u32 : 2000);
        gResetWaitTime_u32 = gResetWaitTime_u32+50;
        // ResetWaitTime_u32 = millis() + restartDelay_u32;
        print_info("rebootTime:%ld", (gResetWaitTime_u32-millis())/1000);
    }
}

char *SYSTEM_getAppVersion()
{
    return PIC_VERSION;
}

static void system_handleEvents()
{
    static uint32_t nextPrintTime_u32 = 0;

    if (gResetWaitTime_u32)
    {
        if (millis() > gResetWaitTime_u32)
        {
            asm("RESET");
        }
        else if (millis() > nextPrintTime_u32)
        {
            printf("\n\r\n\r Reboot in %ld...", (gResetWaitTime_u32 - millis()) / 1000);
            nextPrintTime_u32 = millis() + 1000;
        }
    }
}