/* 
 * File:   Math_calc.h
 * Author: jeffh
 *
 * Created on January 16, 2026, 8:10 AM
 */

#ifndef MATH_CALC_H
#define	MATH_CALC_H

#include <stdint.h>

#ifdef	__cplusplus
extern "C" {
#endif

void setup_pi(void);
uint8_t calc_pi(uint8_t setpoint, float sensor);


#ifdef	__cplusplus
}
#endif

#endif	/* MATH_CALC_H */

