#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "lib_utils.h"
#include "lib_comm.h"
#include "lib_json.h"
#include "lib_packet.h"
#include "lib_delay.h"
#include "../Application/Debug.h"

static uint32_t gNextCommSendTime_u32 = 0;
static char modelNumberStr[16]={0}; 

const commDataSetConfig_st as_commDataConfigTable[COMM_MAX_ELEMENTS] =
    {
        {"s01",  COMM_TYPE_FLOAT},
        {"s02",  COMM_TYPE_FLOAT},
        {"s03",  COMM_TYPE_FLOAT},
        {"s04",  COMM_TYPE_FLOAT},
        {"s05",  COMM_TYPE_FLOAT},
        {"s06",  COMM_TYPE_FLOAT},
        {"s07",  COMM_TYPE_INT},
        {"s08",  COMM_TYPE_INT},
        {"e01",  COMM_TYPE_INT},
        {"e02",  COMM_TYPE_INT},
        {"e03",  COMM_TYPE_INT},
        {"e04",  COMM_TYPE_INT},
        {"e05",  COMM_TYPE_INT},
        {"e06",  COMM_TYPE_INT},
        {"e07",  COMM_TYPE_INT},
        {"e08",  COMM_TYPE_INT},
        {"e09",  COMM_TYPE_INT},
        {"e10",  COMM_TYPE_INT},
        {"e11",  COMM_TYPE_INT},
        {"e12",  COMM_TYPE_INT},
        {"e13",  COMM_TYPE_INT},
        {"e14",  COMM_TYPE_INT},
        {"e15",  COMM_TYPE_INT},
        {"e16",  COMM_TYPE_INT},
        {"e17",  COMM_TYPE_INT},
        {"e18",  COMM_TYPE_INT},
        {"e19",  COMM_TYPE_INT},
        {"c01",  COMM_TYPE_INT},
        {"c02",  COMM_TYPE_INT},
        {"c03",  COMM_TYPE_INT},
        {"c04",  COMM_TYPE_INT},
        {"c05",  COMM_TYPE_INT},
        {"c06",  COMM_TYPE_INT},
        {"c07",  COMM_TYPE_INT},
        {"c08",  COMM_TYPE_INT},
        {"c09",  COMM_TYPE_FLOAT},
        {"c10",  COMM_TYPE_INT},
        {"c11",  COMM_TYPE_INT},
        {"c12",  COMM_TYPE_INT},
        {"c13",  COMM_TYPE_FLOAT},
        {"c14",  COMM_TYPE_FLOAT},
        {"dmy",  COMM_TYPE_INT}
};

#ifdef QC
commDataSet_st as_commDataTable[COMM_MAX_ELEMENTS] =
    {
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_01                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_02                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_03                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_04                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_05                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_06                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_STS_07                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_STS_08                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_01                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_02                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_03                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_04                  */
       {s_val : {s32 : 0},  FALSE, FALSE}, /* COMM_EVENT_05                   */
       {s_val : {s32 : 0},  FALSE, FALSE}, /* COMM_EVENT_06                   */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_07                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_08                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_09                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_10                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_11                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_12                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_13                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_14                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_15                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_16                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_17                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_18                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_19                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_01                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_02                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_03 -Zone1 PrePurge    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_04 -Zone2 PrePurge    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_05 -Zone1 Postpurge  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_06 -Zone2 Postpurge  */
       {s_val : {s32 : 86400},   FALSE, FALSE}, /* COMM_CFG_07 -Zone1 PumpEx  */
       {s_val : {s32 : 86400},   FALSE, FALSE}, /* COMM_CFG_08 -Zone2 PumpEx  */
       {s_val : {f32 : 70.0}, FALSE, FALSE}, /* COMM_CFG_09 -Warm Wx Shutdown */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_10 -Zone 1 ODR Curve  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_11 -Zone 2 ODR Curve  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_12    */
       {s_val : {f32 : 90.0}, FALSE, FALSE}, /* COMM_CFG_13 -Zone 1 Setpoint  */
       {s_val : {f32 : 90.0}, FALSE, FALSE}, /* COMM_CFG_14 -Zone 2 Setpoint  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_DUMMY     */
	};
#else
commDataSet_st as_commDataTable[COMM_MAX_ELEMENTS] =
    {
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_01                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_02                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_03                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_04                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_05                    */
       {s_val : {f32 : 3.1}, FALSE, FALSE}, /* COMM_STS_06                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_STS_07                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_STS_08                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_01                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_02                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_03                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_04                  */
       {s_val : {s32 : 0},  FALSE, FALSE}, /* COMM_EVENT_05                   */
       {s_val : {s32 : 0},  FALSE, FALSE}, /* COMM_EVENT_06                   */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_07                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_08                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_09                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_10                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_11                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_12                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_13                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_14                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_15                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_16                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_17                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_18                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_EVENT_19                  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_01                    */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_02                    */
       {s_val : {s32 : 5},   FALSE, FALSE}, /* COMM_CFG_03 -Zone1 PrePurge    */
       {s_val : {s32 : 5},   FALSE, FALSE}, /* COMM_CFG_04 -Zone2 PrePurge    */
       {s_val : {s32 : 20},   FALSE, FALSE}, /* COMM_CFG_05 -Zone1 Postpurge  */
       {s_val : {s32 : 20},   FALSE, FALSE}, /* COMM_CFG_06 -Zone2 Postpurge  */ 
       {s_val : {s32 : 86400},   FALSE, FALSE}, /* COMM_CFG_07 -Zone1 PumpEx  */
       {s_val : {s32 : 86400},   FALSE, FALSE}, /* COMM_CFG_08 -Zone2 PumpEx  */
       {s_val : {f32 : 70.0}, FALSE, FALSE}, /* COMM_CFG_09 -Warm Wx Shutdown */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_10 -Zone 1 ODR Curve  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_11 -Zone 2 ODR Curve  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_CFG_12    */
       {s_val : {f32 : 90.0}, FALSE, FALSE}, /* COMM_CFG_13 -Zone 1 Setpoint  */
       {s_val : {f32 : 90.0}, FALSE, FALSE}, /* COMM_CFG_14 -Zone 2 Setpoint  */
       {s_val : {s32 : 0},   FALSE, FALSE}, /* COMM_DUMMY     */
	};
#endif

const char commIntervalKeysStr[COMM_INTERVAL_MAX_ELEMENTS][5]=
{
    "st01",
    "st02",
	"st03",
	"st04",
	"st05",
	"st06",
	"st07",
	"st08",
	"et01",
	"et02",
	"et03",
	"et04",
	"et05",
	"et06",
	"et07",
	"et08",
	"et09",
	"et10",
	"et11",
	"et12",
	"et13",
	"et14",
	"et15",
	"et16",
	"et17",
	"et18",
	"et19"
};

commShadowIntervals_st as_commInterval[COMM_INTERVAL_MAX_ELEMENTS];


tagKeyValuePair_st s_serialPacketTags[MAX_ELEMENTS_PER_SHADOW] = {};
static void comm_parser(serialPacket_st *ps_pkt);
static void comm_intervalParser(serialPacket_st *ps_pkt);

void COMM_init()
{
    PACKET_register(SPKT_DATA, comm_parser);
    PACKET_register(SPKT_INTERVAL, comm_intervalParser);
    
    COMM_sendPingRequest(SPING_CFG);
    COMM_sendPingRequest(SPING_STS_INTERVAL);
    COMM_sendPingRequest(SPING_EVENTS_INTERVAL);
    COMM_sendPingRequest(SPING_MODEL);
}

void COMM_sync(void) {
    if ((millis() > gNextCommSendTime_u32)) {
        uint8_t count_u8 = 0;
        serialPacket_st pkt = {0};

        pkt.buff[0] = '{';
        pkt.length_u8 = 1;

        for (uint8_t i = 0; i < COMM_MAX_ELEMENTS; i++) 
        {
            if (as_commDataTable[i].needToSend_b8) 
            {
                if (millis() > as_commInterval[i].shadowNextPublishTime_s32) 
                {
                    as_commDataTable[i].needToSend_b8 = 0;
                    switch (as_commDataConfigTable[i].dataType_e) 
                    {
                        case COMM_TYPE_STR:
                            pkt.length_u8 += sprintf((char *) (&pkt.buff[pkt.length_u8]), "\"%s\":\"%s\",", as_commDataConfigTable[i].keyStr, as_commDataTable[i].s_val.str);
                            break;

                        case COMM_TYPE_FLOAT:
                            pkt.length_u8 += sprintf((char *) (&pkt.buff[pkt.length_u8]), "\"%s\":%.2f,", as_commDataConfigTable[i].keyStr, (double) as_commDataTable[i].s_val.f32);
                            break;

                        case COMM_TYPE_INT:
                            pkt.length_u8 += sprintf((char *) (&pkt.buff[pkt.length_u8]), "\"%s\":%ld,", as_commDataConfigTable[i].keyStr, as_commDataTable[i].s_val.s32);
                            break;

                        default:
                            break;
                    }

                    COMM_updatePublishTime(i);

                    count_u8++;
                    if (count_u8 >= 19) 
                    {
                        pkt.length_u8--;
                        pkt.buff[pkt.length_u8] = '}';
                        pkt.length_u8++;
                        pkt.buff[pkt.length_u8] = 0;
                        pkt.type_e = SPKT_DATA;
                        PACKET_send(&pkt);
                        gNextCommSendTime_u32 = millis() + 100;
                        printf("Sending :%s\n\r", pkt.buff);
                        
                        pkt.length_u8 = 1; // reset the packet length
                        
                        count_u8 = 0;
                    }
                }
            }
        }

        if (count_u8) 
        {
            pkt.length_u8--;
            pkt.buff[pkt.length_u8] = '}';
            pkt.length_u8++;
            pkt.buff[pkt.length_u8] = 0;
            pkt.type_e = SPKT_DATA;
            PACKET_send(&pkt);
            gNextCommSendTime_u32 = millis() + 100;
            printf("Sending :%s\n\r", pkt.buff);

            pkt.length_u8 = 1; // reset the packet length

            count_u8 = 0;
        }
    }
}

static void comm_parser(serialPacket_st *ps_pkt)
{
    uint8_t cnt_u8 = JSON_extractKeyValuePair((char *)ps_pkt->buff, s_serialPacketTags,MAX_ELEMENTS_PER_SHADOW);
    for (uint8_t i = 0; i < cnt_u8; i++)
    {
        for (uint8_t j = 0; j < COMM_MAX_ELEMENTS; j++)
        {
            if (s_serialPacketTags[i].keyStr[0] == as_commDataConfigTable[j].keyStr[0])
            {
                if (strcmp(s_serialPacketTags[i].keyStr, as_commDataConfigTable[j].keyStr) == 0)
                {
                    //                    printf("[%s]%s\n\r", s_serialPacketTags[i].keyStr, s_serialPacketTags[i].pValueStr);
                    switch (as_commDataConfigTable[j].dataType_e)
                    {
                    case COMM_TYPE_STR:
                        strcpy(as_commDataTable[j].s_val.str, s_serialPacketTags[i].pValueStr);
                        as_commDataTable[j].isUpdated_e = COMM_TYPE_STR;
                        break;

                    case COMM_TYPE_INT:                  
                        as_commDataTable[j].s_val.s32 = util_getNumFromStringI32(s_serialPacketTags[i].pValueStr);
                        as_commDataTable[j].isUpdated_e = COMM_TYPE_INT;
//                        printf("[%d]s32: %d\n\r", j, as_commDataTable[j].s_val.s32);
                        break;

                    case COMM_TYPE_FLOAT:
                        as_commDataTable[j].s_val.f32 = (float)util_getFloatFromString(s_serialPacketTags[i].pValueStr, 2);
                        as_commDataTable[j].isUpdated_e = COMM_TYPE_FLOAT;
                        //                        printf("[%d]f32: %f\n\r", j, as_commDataTable[j].s_val.f32);
                        break;

                    default:
                        break;
                    }
                }
            }
        }
    }
}

commDataType_et COMM_getDataType(uint8_t index_u8)
{
    commDataType_et retSts_e = COMM_TYPE_NONE;
    if (index_u8 < COMM_MAX_ELEMENTS)
    {
        retSts_e = as_commDataConfigTable[index_u8].dataType_e;
    }

    return retSts_e;
}

commDataType_et COMM_isUpdated(uint8_t index_u8)
{
    commDataType_et type_e = COMM_TYPE_NONE;
    if (index_u8 < COMM_MAX_ELEMENTS)
    {
        type_e = as_commDataTable[index_u8].isUpdated_e;
    }

    return type_e;
}

commDataType_et COMM_getData(uint8_t index_u8, void *ptr)
{
    commDataType_et type_e = COMM_TYPE_NONE;
    if (index_u8 < COMM_MAX_ELEMENTS)
    {
        type_e = as_commDataConfigTable[index_u8].dataType_e;
        as_commDataTable[index_u8].isUpdated_e = FALSE;
        switch (type_e)
        {
        case COMM_TYPE_STR:
            strcpy((char *)ptr, as_commDataTable[index_u8].s_val.str);
            break;

        case COMM_TYPE_INT:
            *((int32_t *)ptr) = as_commDataTable[index_u8].s_val.s32;
            break;

        case COMM_TYPE_FLOAT:
            *((float *)ptr) = as_commDataTable[index_u8].s_val.f32;
            break;

        default:
            break;
        }
    }

    return type_e;
}


bool COMM_sendData(uint8_t index_u8, const void *ptr) {
    uint8_t sendFlag_b8 = FALSE;
    int32_t interval_s32 = 0;
    int32_t val_s32;
    float val_f32;

    if (index_u8 < COMM_MAX_ELEMENTS) 
    {      
        if((index_u8>=COMFIG_MIN_INDEX) && (index_u8<=COMFIG_MAX_INDEX))
        {
            if(millis()<60000)
            {
                // Do not update config until 1min from reboot
                return sendFlag_b8;
            }
        }
        
        interval_s32 = COMM_getInterval(index_u8);

        if (interval_s32 < 0) 
        {
            return FALSE;
        } 


        switch (as_commDataConfigTable[index_u8].dataType_e) 
        {
            case COMM_TYPE_STR:
                strcpy(as_commDataTable[index_u8].s_val.str, (char *) ptr);
                break;
            case COMM_TYPE_INT:
                val_s32 = *((int32_t *) ptr);
                if (as_commDataTable[index_u8].s_val.s32 != val_s32) 
                {
                    sendFlag_b8 = TRUE;
                }
                
                if (sendFlag_b8 == TRUE) 
                {
                    as_commDataTable[index_u8].s_val.s32 = val_s32;
                }
                break;
            case COMM_TYPE_FLOAT:
                val_f32 = *((float *) ptr);
                if (util_isDifferent(as_commDataTable[index_u8].s_val.s32, val_f32, 0.01)) 
                {
                    sendFlag_b8 = TRUE;
                }
                
                if (sendFlag_b8 == TRUE) 
                {
                    as_commDataTable[index_u8].s_val.f32 = val_f32;
                }
                break;

            default:
                break;
        }

        if (sendFlag_b8) 
        {
            as_commDataTable[index_u8].needToSend_b8 = 1;           
        }

    }
    return sendFlag_b8;
}

bool COMM_sendDataWithKey(const char *pKeyStr, const void *ptr)
{
    uint8_t retSts_b8 = FALSE;
    for (uint8_t j = 0; j < COMM_MAX_ELEMENTS; j++)
    {
        if (pKeyStr[0] == as_commDataConfigTable[j].keyStr[0])
        {
            if (strcmp(pKeyStr, as_commDataConfigTable[j].keyStr) == 0)
            {
                retSts_b8 = COMM_sendData(j, ptr);
//                printf("[%s] send", pKeyStr);
                break;
            }
        }
    }
    return retSts_b8;
}

void COMM_dumpTable()
{
    for (uint8_t i = 0; i < COMM_MAX_ELEMENTS; i++)
    {
        switch (as_commDataConfigTable[i].dataType_e)
        {
        case COMM_TYPE_STR:
            printf("%s :%s\n\r", as_commDataConfigTable[i].keyStr, as_commDataTable[i].s_val.str);
            break;

        case COMM_TYPE_FLOAT:
            printf("%s :%.2f\n\r", as_commDataConfigTable[i].keyStr, (double)as_commDataTable[i].s_val.f32);
            break;

        case COMM_TYPE_INT:
            printf("%s :%ld\n\r", as_commDataConfigTable[i].keyStr, as_commDataTable[i].s_val.s32);
            break;

        default:
            break;
        }
    }
}

void comm_setSendFlag(uint8_t startIndex_u8, uint8_t endIndex_u8)
{
    int temp_s32;
    float temp_f32;
    uint8_t type_e;
    uint8_t sendFlag_b8=0;
    
    for (uint8_t i = startIndex_u8; ((i < COMM_MAX_ELEMENTS) && (i <= endIndex_u8)); i++)
    {
        sendFlag_b8 = 0;
        
        if (i < COMM_MAX_ELEMENTS)
        {
            type_e = COMM_getDataType(i);

            switch (type_e) 
            {
                case COMM_TYPE_STR:
                    //
                    break;

                case COMM_TYPE_INT:
                    COMM_getData(i, &temp_s32);
                    COMM_sendData(i, &temp_s32);
                    sendFlag_b8 = 1;
                    break;

                case COMM_TYPE_FLOAT:
                    COMM_getData(i, &temp_f32);
                    COMM_sendData(i, &temp_f32);
                    sendFlag_b8 = 1;
                    break;

                default:
                    break;
            }

            if (sendFlag_b8) 
            {
                as_commDataTable[i].needToSend_b8 = 1;
                as_commInterval[i].shadowNextPublishTime_s32 = millis();
            }
        }
    }
}

void COMM_sendPingRequest(serialPingType_et pingType_e)
{
    serialPacket_st pkt = {0};
    if (pingType_e < SPING_MAX)
    {
        pkt.type_e = SPKT_DEVICE_PING;
        pkt.length_u8 = 1;
        pkt.buff[0] = pingType_e;
        PACKET_send(&pkt);
    }
}

void COMM_sendPingResponse(serialPingType_et pingType_e)
{

    printf("ping response:%d\n]r",pingType_e);
    switch (pingType_e)
    {
    case SPING_STS:
        comm_setSendFlag(COMM_STS_01, COMM_STS_08);
        break;

    case SPING_EVENTS:
        comm_setSendFlag(COMM_EVENT_01, COMM_EVENT_19);
        break;
    case SPING_CFG:
        comm_setSendFlag(COMM_CFG_01, COMM_CFG_14);
        break;
    default:
        break;
    }
}

bool COMM_isPublishTimeExpired(uint8_t index_u8)
{
    bool retSts_b8 = FALSE;
    int32_t interval_s32;
    if (index_u8 < COMM_INTERVAL_MAX_ELEMENTS)
    {
        interval_s32 = as_commInterval[index_u8].shadowInterval_s32;
        if(interval_s32 != -1)
        {
            if(millis()>as_commInterval[index_u8].shadowNextPublishTime_s32)
            {
                retSts_b8 = TRUE;
            }
        }
    }
    return retSts_b8;
}

void COMM_updatePublishTime(uint8_t index_u8)
{
    int32_t interval_s32;
    if (index_u8 < COMM_INTERVAL_MAX_ELEMENTS)
    {
        interval_s32 = as_commInterval[index_u8].shadowInterval_s32;
        if(interval_s32 != -1)
        {
            if(interval_s32 == 0)
            {
                interval_s32 = 1; // to ensure the data is collected over a sec and sent.
            }
            as_commInterval[index_u8].shadowNextPublishTime_s32 = millis() +  (interval_s32*1000);
        }
    }
}

int32_t COMM_getInterval(uint8_t index_u8)
{
    int32_t interval_s32 = 0;
    if (index_u8 < COMM_INTERVAL_MAX_ELEMENTS)
    {
        interval_s32 = as_commInterval[index_u8].shadowInterval_s32;
    }
    return interval_s32;
}

void COMM_dumpInvervals()
{
    int32_t interval_s32;
    printf("Element   Interval    NextPublish\n\r");        
    for(uint8_t i=0;i<COMM_INTERVAL_MAX_ELEMENTS;i++)
    {   
        interval_s32 = as_commInterval[i].shadowInterval_s32;
        
        if(interval_s32 == -1)
        {
            printf("%s    -1 dns        Never\n\r",commIntervalKeysStr[i]);
        }
        else if(interval_s32 == 0)
        {
            printf("%s     0 On-Change  Next-Change\n\r",commIntervalKeysStr[i]);
        }
        else
        {
            int32_t remainingTime = 0;
            if(as_commInterval[i].shadowNextPublishTime_s32>millis())
            {
                remainingTime = (as_commInterval[i].shadowNextPublishTime_s32 - millis())/1000;
            }
            printf("%s     %ld secs       After %ld secs\n\r",commIntervalKeysStr[i],interval_s32,remainingTime);
        }
    }
}

static void comm_intervalParser(serialPacket_st *ps_pkt)
{
    uint8_t cnt_u8 = JSON_extractKeyValuePair((char *)ps_pkt->buff, s_serialPacketTags ,MAX_ELEMENTS_PER_SHADOW);
    for (uint8_t i = 0; i < cnt_u8; i++)
    {
        for (uint8_t j = 0; j < COMM_INTERVAL_MAX_ELEMENTS; j++)
        {
            if (s_serialPacketTags[i].keyStr[0] == commIntervalKeysStr[j][0])
            {
                if (strcmp(s_serialPacketTags[i].keyStr, commIntervalKeysStr[j]) == 0)
                {
                    as_commInterval[j].shadowInterval_s32 = util_getNumFromStringI32(s_serialPacketTags[i].pValueStr);
                }
            }
        }
    }    
} 

void COMM_updateModel(char *ptr)
{
    strcpy(modelNumberStr, ptr);
}
char* COMM_getModel()
{
    return modelNumberStr;
}