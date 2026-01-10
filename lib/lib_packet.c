#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include "lib_packet.h"
#include "lib_ringBuffer.h"
#include "lib_system.h"
#include "./../mcc_generated_files/uart2.h"
#include "lib_comm.h"
#include <xc.h>

#define START_OF_PACKET 0xAA
serialPacket_st s_rxPacket = {0};

rb_st rb_send = {0};
rb_st rb_recv = {0};

pktCallBack_t pa_funCallbackTable[SPKT_MAX] = {0};
static void packet_handleSend();
static void packet_handleRecieve();
static void packet_parseISR(uint8_t ch_u8);
static void packet_handlePingRequest(serialPacket_st *sp_pkt);

void packet_RxINTR()
{

    IFS1bits.U2RXIF = 0;

    char ch;
    while ((U2STAbits.URXDA == 1))
    {
        ch = U2RXREG;
        packet_parseISR(ch);
    }
}

bool PACKET_init(uint16_t rbSize_u16)
{
    bool sts_b8 = false;
    if (RB_init(&rb_send, sizeof(serialPacket_st), rbSize_u16))
    {
        if (RB_init(&rb_recv, sizeof(serialPacket_st), rbSize_u16))
        {
            /* code */
            sts_b8 = true;
            UART2_SetRxInterruptHandler(packet_RxINTR);
        }
    }

    return sts_b8;
}

bool PACKET_register(serialpacketType_et pktType_e, pktCallBack_t pktCallbackHandler)
{
    bool retSts_b8 = false;

    if (pktType_e < SPKT_MAX)
    {
        pa_funCallbackTable[pktType_e] = pktCallbackHandler;
        retSts_b8 = true;
    }

    return retSts_b8;
}

void PACKET_sync()
{
    packet_handleSend();
    packet_handleRecieve();
}

static void packet_handleSend()
{
    if (RB_available(&rb_send))
    {
        serialPacket_st tempPkt = {0};
        if (RB_read(&rb_send, &tempPkt))
        {
            uint8_t startByte_u8 = START_OF_PACKET, i = 0;
            UART2_Write(startByte_u8);
            UART2_Write(tempPkt.type_e);
            UART2_Write(tempPkt.length_u8);
            for (i = 0; i < tempPkt.length_u8; i++)
            {
                UART2_Write(tempPkt.buff[i]);
            }
        }
    }
}

static void packet_handleRecieve()
{
    if (RB_available(&rb_recv))
    {
        serialPacket_st tempPkt = {0};
        if (RB_read(&rb_recv, &tempPkt))
        {
            tempPkt.buff[tempPkt.length_u8] = 0;

            if ((tempPkt.type_e == SPKT_DEVICE_PING) || (tempPkt.type_e == SPKT_BLE_PING))
            {
                printf("Ping Request:%d\r\n", tempPkt.buff[0]);
                packet_handlePingRequest(&tempPkt);
            }
            else if(tempPkt.type_e == SPKT_RESTART)
            {
                SYSTEM_restart(2000);
            }
            else if(tempPkt.type_e == SPKT_MODEL)
            {   
                COMM_updateModel((char *)tempPkt.buff);
                printf("Boiler Model :%s\r\n", tempPkt.buff); 
            }
            else if (tempPkt.type_e < SPKT_MAX)
            {
                printf("type_e:%d %s\r\n", tempPkt.type_e, tempPkt.buff); 
                if (pa_funCallbackTable[tempPkt.type_e])
                {
                    pa_funCallbackTable[tempPkt.type_e](&tempPkt);
                }
            }
        }
    }
}

static void packet_handlePingRequest(serialPacket_st *sp_pkt)
{
    uint8_t pingtype = sp_pkt->buff[0];
    
    if ((pingtype >= SPING_STS) && (pingtype <= SPING_CFG))
    {
        COMM_sendPingResponse(pingtype);
    }
    else if(pingtype == SPING_DEVICE_INFO)
    {
        sp_pkt->type_e= SPKT_DEVICE_INFO;
        sp_pkt->length_u8=sprintf((char *)sp_pkt->buff,"{\"ver\":\"%s\",\"prod\":\"%s\"}",PIC_VERSION,PRODUCT_NAME);
        PACKET_send(sp_pkt);
    }
}

static void packet_parseISR(uint8_t ch_u8)
{
    static uint8_t rxLen_u8 = 0;
    static uint8_t ipPacketStatus_e = 0;

    switch (ipPacketStatus_e)
    {
    case PKT_START:
        if (ch_u8 == START_OF_PACKET)
        {
            ipPacketStatus_e = PKT_TYPE;
            // printf("\n PKT_START: \n");
        }
        break;

    case PKT_TYPE:
        s_rxPacket.type_e = ch_u8;
        ipPacketStatus_e = PKT_LEN;
        // printf("\n PKT_TYPE: ");
        break;

    case PKT_LEN:
        s_rxPacket.length_u8 = ch_u8;
        ipPacketStatus_e = PKT_PAYLOAD;
        rxLen_u8 = 0;
        //            printf("%d",s_rxPacket.length);
        // printf("\n\r PKT_LEN: %ld",s_rxPacket.ipByte);
        break;

    case PKT_PAYLOAD:
        s_rxPacket.buff[rxLen_u8++] = ch_u8;
        //  printf("%c",(char)ch);
        if (rxLen_u8 >= s_rxPacket.length_u8)
        {
            ipPacketStatus_e = PKT_START;
            //                 printf("DOne:%d %d\n",rxLen,s_rxPacket.length);
            RB_write(&rb_recv, &s_rxPacket);
        }
        break;

    default:
        break;
    }
}

uint16_t PACKET_available()
{
    return RB_available(&rb_recv);
}

bool PACKET_read(serialPacket_st *ps_pkt)
{
    return RB_read(&rb_recv, ps_pkt);
}

bool PACKET_send(serialPacket_st *ps_pkt)
{
    bool sts_b8 = false;
    if (RB_hasSpace(&rb_send) == 0) // In case RB is pull
    {                               // Create a space by clearing/sending one packet
        packet_handleSend();
    }

    sts_b8 = RB_write(&rb_send, ps_pkt);

    return sts_b8;
}
