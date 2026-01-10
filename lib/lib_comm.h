/**
 * \copyright Copyright (c) 2021, Buildstorm Pvt Ltd
 *
 * \file lib_comm.h
 * \brief Communication library header file.
 */

#ifndef _LIB_COMM_H_
#define _LIB_COMM_H_

#include <stdbool.h>
#include <stdint.h>

#include "stdbool.h"
#include "stdint.h"
#include "lib_packet.h"

/**
 * @brief Enum types of data.
 */
typedef enum
{
  COMM_TYPE_NONE,      /*!< None type */
  COMM_TYPE_INT,       /*!< Integer type */
  COMM_TYPE_FLOAT,     /*!< Float type */
  COMM_TYPE_STR,       /*!< String type */
  COMM_TYPE_MAX        /*!< Max element */
} commDataType_et;

/**
 * @brief comm value of union
 */
typedef union
{
  char str[9];         /*!< Character string */
  float f32;           /*!< Float value */
  int32_t s32;             /*!< Integer value */ 
} commValue_ut;

/**
 * @brief comm data set structure
 */
typedef struct
{
  char keyStr[5];              /*!< key string*/
  uint8_t dataType_e;          /*!< Enum Data type  */
} commDataSetConfig_st;    

/**
 * @brief comm data set structure
 */
typedef struct
{
  commValue_ut s_val;          /*!< value  */
  uint8_t isUpdated_e;         /*!< Updated flag */
  uint8_t needToSend_b8;       /*!< Need to send flag  */
} commDataSet_st;  

/**
 * @brief comm data set structure
 */
typedef struct
{
  int32_t shadowNextPublishTime_s32;         /*!< Updated flag */
  int32_t shadowInterval_s32;       /*!< Need to send flag  */
} commShadowIntervals_st;  

/**
 * @brief Enum of comm data elements
 */
typedef enum
{
  COMM_STS_01,
  COMM_STS_02,
  COMM_STS_03,
  COMM_STS_04,
  COMM_STS_05,
  COMM_STS_06,
  COMM_STS_07,
  COMM_STS_08,
  COMM_EVENT_01,
  COMM_EVENT_02,
  COMM_EVENT_03,
  COMM_EVENT_04,
  COMM_EVENT_05,
  COMM_EVENT_06,
  COMM_EVENT_07,
  COMM_EVENT_08,
  COMM_EVENT_09,
  COMM_EVENT_10,
  COMM_EVENT_11,
  COMM_EVENT_12,
  COMM_EVENT_13,
  COMM_EVENT_14,
  COMM_EVENT_15,
  COMM_EVENT_16,
  COMM_EVENT_17,
  COMM_EVENT_18,
  COMM_EVENT_19,
  COMM_CFG_01,
  COMM_CFG_02,
  COMM_CFG_03,
  COMM_CFG_04,
  COMM_CFG_05,
  COMM_CFG_06,
  COMM_CFG_07,
  COMM_CFG_08,
  COMM_CFG_09,
  COMM_CFG_10,
  COMM_CFG_11,
  COMM_CFG_12,
  COMM_CFG_13,
  COMM_CFG_14,
  COMM_DUMMY,
  COMM_MAX_ELEMENTS
} commDataElements_et;

#define COMFIG_MIN_INDEX COMM_CFG_01
#define COMFIG_MAX_INDEX COMM_CFG_14

/**
 * @brief Enum of comm interval elements
 */
typedef enum
{
  COMM_INTERVAL_STS_01,
  COMM_INTERVAL_STS_02,
  COMM_INTERVAL_STS_03,
  COMM_INTERVAL_STS_04,
  COMM_INTERVAL_STS_05,
  COMM_INTERVAL_STS_06,
  COMM_INTERVAL_STS_07,
  COMM_INTERVAL_STS_08,
  COMM_INTERVAL_EVENT_01,
  COMM_INTERVAL_EVENT_02,
  COMM_INTERVAL_EVENT_03,
  COMM_INTERVAL_EVENT_04,
  COMM_INTERVAL_EVENT_05,
  COMM_INTERVAL_EVENT_06,
  COMM_INTERVAL_EVENT_07,
  COMM_INTERVAL_EVENT_08,
  COMM_INTERVAL_EVENT_09,
  COMM_INTERVAL_EVENT_10,
  COMM_INTERVAL_EVENT_11,
  COMM_INTERVAL_EVENT_12,
  COMM_INTERVAL_EVENT_13,
  COMM_INTERVAL_EVENT_14,
  COMM_INTERVAL_EVENT_15,
  COMM_INTERVAL_EVENT_16,
  COMM_INTERVAL_EVENT_17,
  COMM_INTERVAL_EVENT_18,
  COMM_INTERVAL_EVENT_19,
  COMM_INTERVAL_CONFIG_01,
  COMM_INTERVAL_CONFIG_02,
  COMM_INTERVAL_CONFIG_03,
  COMM_INTERVAL_CONFIG_04,
  COMM_INTERVAL_CONFIG_05,
  COMM_INTERVAL_CONFIG_06,
  COMM_INTERVAL_CONFIG_07,
  COMM_INTERVAL_CONFIG_08,
  COMM_INTERVAL_CONFIG_09,
  COMM_INTERVAL_CONFIG_10,
  COMM_INTERVAL_CONFIG_11,
  COMM_INTERVAL_CONFIG_12,
  COMM_INTERVAL_CONFIG_13,
  COMM_INTERVAL_CONFIG_14,
  COMM_INTERVAL_MAX_ELEMENTS
} commIntervalElements_et;

#define MAX_ELEMENTS_PER_SHADOW 20
/**
 * @brief initialize the COMM
 * @param   none
 * @returns none
 */
void COMM_init();

/**
 * @brief parse the send data
 *
 * @param   none
 * @returns none
 */
void COMM_sync(void);

/**
 * @brief get data type from COMM Table
 *
 * @param[in] index_u8 index of the element
 * @returns data type
 */
commDataType_et COMM_getDataType(uint8_t index_u8);

/**
 * @brief get update status from COMM Table
 *
 * @param[in] index_u8 index of the element
 * @returns update status
 */
commDataType_et COMM_isUpdated(uint8_t index_u8);

/**
 * @brief get data from COMM Table
 *
 * @param[in] index_u8 index of the element
 * @param[out] ptr pointer to store read data
 * @returns data
 */
commDataType_et COMM_getData(uint8_t index_u8, void *ptr);

/**
 * @brief send data from COMM Table
 *
 * @param[in] index_u8 index of the element
 * @param[out] ptr pointer to store read data
 * @returns status of send operation
 * @retval true on successful send
 * @retval false on errors
 */
bool COMM_sendData(uint8_t index_u8, const void *ptr);

/**
 * @brief send data with key from COMM Table
 *
 * @param[in] pKeyStr pointer to the key
 * @param[out] ptr pointer to store read data
 * @returns status of send operation
 * @retval true on successful send
 * @retval false on errors
 */
bool COMM_sendDataWithKey(const char *pKeyStr, const void *ptr);

/**
 * @brief  prints all data from the COMM table
 *
 * @param   none
 * @returns none
 */
void COMM_dumpTable();

/**
 * @brief  sends a ping request
 *
 * @param   pingType type of ping
 * @returns none
 */
void COMM_sendPingRequest(serialPingType_et pingType_e);

/**
 * @brief  sends a ping response
 *
 * @param   pingType type of ping
 * @returns none
 */
void COMM_sendPingResponse(serialPingType_et pingType_e);

void COMM_dumpInvervals();
int32_t COMM_getInterval(uint8_t index_u8);
void COMM_updatePublishTime(uint8_t index_u8);
void COMM_updateModel(char *ptr);
char* COMM_getModel();
#endif
