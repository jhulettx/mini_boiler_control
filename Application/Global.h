/* 
 * File:   Global.h
 * Author: loganbenda
 *
 * Created on February 28, 2022, 2:01 PM
 */

#ifndef GLOBAL_H
#define	GLOBAL_H

#ifdef	__cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "Debug.h"
    
//*********************************************************************************
// Macros and Globals
//*********************************************************************************
    
#define NUM_ELEMENTS 2
#define NUM_PUMPS 3 //two zone + one master
#define NUM_ZONES 2
#define MAX_STAGEUP_ELEMENTS 2
#define POWER_LEDTOGGLE_MS 500
#define MAX_AUTO_LIMIT_EVENTS 5
    
#ifdef QC
#define STAGEUP_DELAY_MS 10         //QC value, stageup delay
#define STAGEDOWN_DELAY_MS 10       //QC value, stagedown delay
#define STG_TIMEOUT_MS 10           //QC value, timeout between staging events for independent stat calls.
#else
#define STAGEUP_DELAY_MS 20000      //Production value 20 seconds
#define STAGEDOWN_DELAY_MS 5000     //Production value 5 seconds
#define STG_TIMEOUT_MS 120000       //Production value, timeout between staging events for independent stat calls.
#endif
    
typedef enum
{
    INACTIVE,
    ACTIVE
}interruptStatus_et;

typedef enum
{
    OFF,
    ON
}activeStatus_et;

typedef enum
{
    _INPUT,
    _OUTPUT,
}inout_et;

typedef enum
{
    _STAGE,
    _PWM,
}elementCtrlType_et;

/*** Pump Definitions *********************************************/
typedef enum
{
    ZONE1,
    ZONE2, 
    MASTER
}pumps_et;

typedef enum
{
    EXTBOILER,
}outputs_et;

typedef enum
{
    STG1,
    STG2
}stages_et;

typedef struct
{
    interruptStatus_et AUTO_LOCKOUT;       /* More than 5 Auto Limit Failures Within 1 Day */
    bool AUTO_LOCKOUT_RESET_ALLOWED;       /* Only allow AUTO_LOCKOUT to be reset from AWS */
    interruptStatus_et HEAT_FAILURE;       /* Elements activated, no ST temp rise (>5 deg)in 5 mins */
    uint32_t startTimeForHeatFailure;      /* Timestamp for when Heat Failure measurement starts */
    interruptStatus_et LOW_TEMPERATURE;    /* Boiler Cannot Reach Supply Temperature within 6 hours */
    uint32_t startTimeForLowTemperature;   /* Timestamp for when Heat Call and Temp Not Reached */
    interruptStatus_et HIGH_TEMPERATURE;   /* Boiler Supply Temp greater than setpoint by 10 degrees */
    uint32_t startTimeForHighTemperature;  /* Timestamp for when Heat Call and Temp Is Too High */
    interruptStatus_et FAST_TEMP_RISE;     /* Boiler Supply Temp rising faster than 5 deg / 10 sec  */
    interruptStatus_et ICE_DETECTED;       /* Supply Temp less than 32 degrees F */
}errors_st; // error section is not currently in use 1/19/26

typedef struct
{ 
    // State of the input(s)
    // INACTIVE:  Pin Input is off.
    // ACTIVE: Pin Input is on.
    // 
    interruptStatus_et tmr1_isr;   // timer 1 interrupt service 
    interruptStatus_et w1_stat;    // stat 1 input
    interruptStatus_et w2_stat;    // stat 2 input 
    interruptStatus_et lmcsw;      // LMC active = electric mode 
    interruptStatus_et autohighlimit;
    uint32_t autohighlimitcount;
    interruptStatus_et manhighlimit;
    interruptStatus_et eheat;
    interruptStatus_et assem;
    interruptStatus_et hightemp;
    interruptStatus_et dualfuel;  // active = front switch in gas position
    interruptStatus_et dip1;      // dip 1 - 3 controls zone 2 set point
    interruptStatus_et dip2;
    interruptStatus_et dip3;
    interruptStatus_et dip4;      // controls mode switch up = PWM 
}pinInputs_st;

typedef struct
{
    activeStatus_et stg1;  // stage 1 
    activeStatus_et stg2;  // stage 2 
    activeStatus_et pump1; // pump 1  
    activeStatus_et pump2; // pump 2
    activeStatus_et master; //master pump
    activeStatus_et gas; //external heat gas boiler
}pinOutputs_st;

typedef struct
{
    uint8_t elementenabled;
    uint8_t elementCtrlType;    // SSR or relay
    uint8_t elementstatus;
    uint8_t elementmanual;
    uint32_t stageupdelaycounter;   // holds remaining stage up time
    uint32_t stagedowndelaycounter; // holds remaining stage down time
    uint8_t isstaging;
    uint8_t ismodulating;
    //store other data, time on, number of times active, last run time
}elementStatus_st;

typedef struct 
{
    elementStatus_st element[NUM_ELEMENTS]; // holds what element stage1 or stage2
}elementCtrl_st;

typedef struct
{
    int32_t pumpExerciseSecCounter;
    int32_t pumpExerciseMSCounter;
    int32_t pumpExerciseSettime;       /* Greater than zero is active */
    bool pumpisexercising;
    bool pumpHighTempTimedOut;
    uint16_t ontimesecondcounter;
    int32_t postPurge_s;
    int32_t prePurge_s;
    //store other data, time on, number of times active, last run time
}pumpStatus_st;

typedef struct
{
    double zoneSetPointTemp;
    double warmWxShutdown;
    uint8_t outdoorResetSetting;
    //store other data, time on, number of times active, last run time
}tempStatus_st;


typedef struct
{  
    int8_t boilerModel; //global to hold model type
    int8_t boilerModelSelected; // holds EMB_R or EMB_M
    
    volatile unsigned long int milliseconds;
    int active_element;
    
    //double Zone1SetPointTemp;    // Zone 1 Setpoint temp in deg F
    //double Zone2SetPointTemp;    // Setpoint temp in deg F

    bool ismccp8Enabled;   // output compare system for PWM active
    bool ismccp7Enabled;   // output compare system for PWM active
    bool pwm_on;           // 1 = PWM output is active
    bool isstageupcomplete;  // 1 = staging up complete
    bool isstagedowncomplete;  // 1 = staging down complete, 2 min lockout to relay
    bool pwm_delayelapsed;   // 1= delay time for PWM active
    bool ledrestartcomplete; // 1= LED restart sequence complete
    bool statusledtoggle;    //
    uint32_t ledToggleCounter; //
    bool OutdoorReset;         // 1 = Outdoor reset is Enabled when Outdoor Sensor is connected.
    bool SupplySensorOk;       // 1 = supply sensor is OK
    bool gasboilerenabled;     // 1 = gas boiler is enabled
    
    int8_t pump1prepurgedone;  //pump has pre-purged
    int8_t pump2prepurgedone;  //pump has pre-purged
    
    bool inTestMode; // 1 = in test mode, some control tasks will be disabled
}GlobalControl;

typedef struct
{
    float returnTemp;      /* tank inlet temp in deg F */
    float supplyTemp;      /* tank outlet temp in deg F */
    float outsideTemp;     /* outside temp in deg F */
    activeStatus_et warmwxactivated; /* Is Warm Weather Activated? */ 
    float internalTemp;    /* estimated boiler internal temp */
    int32_t validSupply;   /* supply sensor status, Normal = 0, Degraded = 1, Faulty = 2 */
    int32_t validReturn;   /* return sensor status, Normal = 0, Degraded = 1, Faulty = 2 */
    int32_t validOutside;  /* outside sensor status, Normal = 0, Degraded = 1, Faulty = 2 */
//    float estGPM;          /* estimated GPM ***Obsoleted 06/05/24 due to inaccuracies */
    float estBTU;          /* estimated instantaneous BTU production */
    errors_st errors;      /* struct for system errors */ 
//    activeStatus_et one_second; // one second flag ON = one second has passed
    uint8_t onTime;         // PWM calculated on time
}GlobalStatus;

typedef struct
{
    char modelName[16];     /* model name in 16 characters with null termination */
    //const char modelName[] = "EMB_M2_18_240_1"; // Properly null-terminated
}GlobalAttribute;


typedef struct
{
    pumpStatus_st pumps[NUM_PUMPS]; //pump output exercise
    tempStatus_st temps[NUM_ZONES]; //temp setpoints
}GlobalConfig;

#ifdef	__cplusplus
}
#endif

#endif	/* GLOBAL_H */

