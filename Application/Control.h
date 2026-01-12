 /* File: Control.h  
 * Author: loganbenda
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  
#ifndef XC_HEADER_TEMPLATE_H
#define	XC_HEADER_TEMPLATE_H

#include <xc.h> // include processor files - each processor file is guarded. 
#include "Global.h"
#include "Debug.h"

//*********************************************************************************
// Application related definitions
//*********************************************************************************
#define SWITCH_DEBOUNCE_TIME_MS     10
#define PUMP_COUNTDELAY_TIME_MS     1000
#define HIGHTEMP_TIMEOUT_MS         7200000 // 7200000= 7200 sec = 120 minutes.
#define STG1_DUTYCYCLE              65535
#define STG2_DUTYCYCLE              65535
#define LED_TOGGLE_TIME_MS          300 //300 ms
#define LED_TOGGLE_TIME_SLOW        500 //500 ms
#define dutyCycle                   10  // 10 seconds

#ifdef QC
#define PWM_FULL_DELAY_TIME_MS      10 //QC value
#else
#define PWM_FULL_DELAY_TIME_MS      20000 //production value
#endif

void initializeElementTypes(void);
void controlInitialize(void);
void controlTasks(void);
void updateThermistors(void);
void updateWarmWeather(void);
void adc_isr(void);
void c_millis_isr(void);
unsigned long int c_millis(void);
float outdoorReset (float targetTemp, uint8_t efficiency);
//uint8_t updateStagePWMDuties(float pid_output)
void testing(void);
uint8_t TestPwm(float pid_output);
void PWMduty(void);

#ifdef	__cplusplus
extern "C" {
#endif /* __cplusplus */

    // linkage so the functions can be used by the c code. 

#ifdef	__cplusplus
}
#endif /* __cplusplus */

#endif	/* XC_HEADER_TEMPLATE_H */

