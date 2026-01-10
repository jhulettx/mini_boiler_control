/* 
 * File:   Inputs.h
 * Author: loganbenda
 *
 * Created on February 28, 2022, 1:28 PM
 */

#ifndef INPUTS_H
#define	INPUTS_H

#ifdef	__cplusplus
extern "C" {
#endif
    
#include <stdint.h>
#include <stdbool.h>
#include "../mcc_generated_files/system.h"
#include "../mcc_generated_files/pin_manager.h"
    
//***************** PROTOTYPES **************************
    void ReadZone1Temp(void);
    void ReadInputs(void);
    void SetZone2Temp(void);
    //bool ReadAssm(void);
    
    void w1_stat_isr(void);
    void w2_stat_isr(void);
    void lmcsw_isr(void);
    void autohighlimit_isr(void);
    void manhighlimit_isr(void);
    void eheat_isr(void);
    void assem_isr(void);
    void hightemp_isr(void);
    void dualfuel_isr(void);
    
    void dip1_isr(void);
    void dip2_isr(void);
    void dip3_isr(void);
    void dip4_isr(void);

#ifdef	__cplusplus
}
#endif

#endif	/* INPUTS_H */

