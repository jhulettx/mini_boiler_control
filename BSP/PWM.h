/* 
 * File:   PWM.h
 * Author: loganbenda
 *
 * Created on February 28, 2022, 4:23 PM
 */

#ifndef PWM_H
#define	PWM_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <stdint.h>

void STG_SetPWMDuty(uint16_t all_stg_dutycycle);
void STGS_On(void);
void STGS_Off(void);

#ifdef	__cplusplus
}
#endif

#endif	/* PWM_H */

