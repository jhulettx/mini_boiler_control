/**
 * \copyright Copyright (c) 2021, Buildstorm Pvt Ltd
 *
 * \file lib_packet.h
 * \brief Packet library header file.
 */

#ifndef _LIB_PACKET_H_
#define _LIB_PACKET_H_
#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Enum states of a packet processing.
 */
typedef enum
{
  PKT_START,   /*!< Start state */
  PKT_TYPE,    /*!< Command state */
  PKT_LEN,     /*!< Length state */
  PKT_PAYLOAD, /*!< Payload state */
} packetState_et;

/**
 * @brief Serial packet structure.
 */
typedef struct
{
  uint8_t type_e;    /*!< Command of packet (serialpacketType_et) */
  uint8_t length_u8; /*!< Length of packet */
  uint8_t buff[256]; /*!< Buffer for payload data */
} serialPacket_st;

/**
 * @brief Enum states of a packet type.
 */
typedef enum
{
  SPKT_NONE,        /*!< None*/
  SPKT_DATA,        /*!< Data state */
  SPKT_BLE_DATA,    /*!< BLE Data state*/
  SPKT_DEVICE_PING, /*!< Device ping state */
  SPKT_BLE_PING,    /*!< BLE ping  state*/
  SPKT_INTERVAL,    /*!< Interval ping */
  SPKT_RESTART,     /*!< RESTART */
  SPKT_MODEL,       /*!< Boiler Model */
  SPKT_DEVICE_INFO, /*!< Device info packet */ 
  SPKT_MAX          /*!< MAX*/
} serialpacketType_et;

/**
 * @brief Enum of serial ping type
 */
typedef enum
{
  SPING_NONE,        /*!< Start state */
  SPING_STS,         /*!< Ping for Status */
  SPING_EVENTS,      /*!< Ping for Events */
  SPING_CFG,         /*!< Ping for Config */
  SPING_STS_INTERVAL,    /*!< Ping for Status Interval */
  SPING_EVENTS_INTERVAL, /*!< Ping for Events Interval */
  SPING_MODEL,         /*!< Ping Model */
  SPING_DEVICE_INFO,   /*!< Ping for device Info */
  SPING_MAX          /*!< Ping for Events */
} serialPingType_et;


/**
 * @brief packet callback handler type. The application should provide
 * this handler to perform actions based on the packet.
 */
typedef void (*pktCallBack_t)(serialPacket_st *ps_Pkt);

/**
 * @brief Initialize a ring buffer of the specified size.
 * @param[in] rbSize_u16 Size of the ring buffer.
 * @returns status of initialization
 * @retval true on success
 * @retval false on errors
 */
bool PACKET_init(uint16_t rbSize_u16);

/**
 * @brief Parse the received data.
 * @param    none
 * @returns  none
 */
void PACKET_sync();

/**
 * @brief Number of bytes available in a ring buffer
 * @param    none
 * @returns Number of bytes available in a ring buffer
 */
uint16_t PACKET_available();

/**
 * @brief Read a packet from the ring buffer.
 *
 * @param[out] ps_pkt Pointer to the structure to store the read packet data.
 * @returns status of read operation
 * @retval true on successful read
 * @retval false on errors
 */
bool PACKET_read(serialPacket_st *ps_pkt);

/**
 * @brief Send a packet.
 *
 * @param[in] ps_pkt Pointer to the structure containing the packet to be sent.
 * @returns   none
 */

bool PACKET_send(serialPacket_st *ps_pkt);

/**
 * @brief Send a packet.
 *
 * @param[in] pktType type to for which the call back is generated.
 * @param[in] pktCallbackHandler : call back function pointer to register
 * @returns   none
 */
bool PACKET_register(serialpacketType_et pktType, pktCallBack_t pktCallbackHandler);

#endif