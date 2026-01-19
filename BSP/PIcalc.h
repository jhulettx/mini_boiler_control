/* 
 * File:   PIcalc.h
 * Author: jeffh
 *
 * Created on January 17, 2026, 11:03 AM
 */

#ifndef PICALC_H
#define	PICALC_H

#include <stdint.h>
#include <math.h>
#warning "Including BSP/PIcalc.h"

#ifdef	__cplusplus
extern "C" {
#endif

uint8_t PIcalc(void);
void setup_pi(void);

#ifdef	__cplusplus
}
#endif

#endif	/* PICALC_H */

