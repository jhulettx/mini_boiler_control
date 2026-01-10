/* 
 * File:   Errors.h
 * Author: loganbenda
 *
 * Created on February 16, 2023, 11:48 AM
 */

#ifndef ERRORS_H
#define	ERRORS_H

#ifdef	__cplusplus
extern "C" {
#endif

#include "sk6812.h"
#include <time.h>
    
typedef enum
{
    NORMAL = 0, 
    DEGRADED = 1,
    FAULTY = 2, 
}SensorState;

/**
 * @brief parse the send data
 *
 * @param   none
 * @returns LED Color enum typedef
 */
LEDColor_et getLEDStatus(void);

/**
 * @brief set Status LED color
 *
 * @param[in] action integer for 
 * @returns none
 */
void setLEDStatus(uint8_t action_u8);

/**
 * @brief check Auto Lockout Error
 *
 * @param[in] none 
 * @returns none
 */
void checkAutoLockout(void);

/**
 * @brief check Low Temperature Error
 *
 * @param[in] none 
 * @returns none
 */
void checkLowTemperature(void);

/**
 * @brief check High Temperature Error
 *
 * @param[in] none 
 * @returns none
 */
void checkHighTemperature(void);

/**
 * @brief check Heat Failure Error
 *
 * @param[in] none 
 * @returns none
 */
void checkHeatFailure(void);

#ifdef	__cplusplus
}
#endif

#endif	/* ERRORS_H */

