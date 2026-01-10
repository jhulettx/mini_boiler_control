/**
 *
 * \file lib_menu.h
 * \brief Menu library header file
 *
 */

#ifndef _LIB_MENU_H_
#define _LIB_MENU_H_

/* Includes ------------------------------------------------------------------*/

#include "lib_utils.h"

/**
 * @brief Enums of menu module
 */
typedef enum
{
    LIB_MODULE_MAIN_MENU, /*!< Main Menu*/
    LIB_MODULE_SYSTEM,    /*!< System Menu */
    LIB_MODULE_COMM,      /*!< Communication Menu  */
    LIB_MODULE_DATA,      /*!< Data Menu  */
    LIB_MODULE_QC,        /*!< QC Menu  */
    LIB_MODULE_CHANNEL,   /*!< QC Channel Menu  */
    LIB_MODULE_ACTION,    /*!< QC Channel Action Menu  */
    LIB_MODULE_MAX        /*!< Max */
} menusLibModule_et;

/**
 * @brief Enum states of a QC packet processing.
 */
typedef enum
{
  QC_HASH,          /*!< Delimit state */
  QC_TYPE,          /*!< Command state */
  QC_CHANNEL,       /*!< Channel state */
  QC_ACTION,       /*!< Action state */
} qcpacketState_et;

/**
 * @brief Serial packet structure.
 */
typedef struct
{
  uint8_t command_ch;    /*!< Command of packet (qcpacketType_et) */
  uint8_t channel_u8; /*!< Channel 0-255 */
  uint8_t action_u8;  /*! Action to take on Channel */
  //uint8_t buff[100];  /*!< Buffer for payload data */
} qcSerialPacket_st;

/**
 * @brief Synchronize menu.
 * @param    none
 * @returns  none
 */
void MENU_sync();

#endif