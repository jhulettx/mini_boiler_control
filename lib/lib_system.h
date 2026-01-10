/**
 * \copyright Copyright (c) 2021, Buildstorm Pvt Ltd
 *
 * \file lib_system.h
 * \brief System library header file.
 */
#ifndef _LIB_SYSTEM_H
#define _LIB_SYSTEM_H

#define PIC_VERSION "1.0.0"
#define PRODUCT_NAME "MINI" //should be less than 15 chars

/**
 * @brief System initilaization
 *
 * @param   none
 * @returns none
 */
void SYSTEM_init();

/**
 * @brief System sync
 *
 * @param   none
 * @returns none
 */
void SYSTEM_sync();

/**
 * @brief Get app version of system
 *
 * @param   none
 * @returns app version
 */
char *SYSTEM_getAppVersion();

/**
 * @brief  Restart System
 *
 * @param   waitTime time before restart
 * @returns app version
 */
void SYSTEM_restart(uint32_t waitTime);

#endif /* XC_HEADER_TEMPLATE_H */
