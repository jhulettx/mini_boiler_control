/*
 * File:   lib_state.c
 * Author: lbenda
 *
 * Created on September 27, 2023, 1:23 PM
 */

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include "../Application/Global.h"
#include "../BSP/Temperature.h"
#include "../BSP/Timer_1ms.h"
#include "../BSP/PID.h"
#include "../BSP/PWM.h"
#include "../BSP/Inputs.h"
#include "../BSP/Timer_1ms.h"
#include "../BSP/Pumps.h"
#include "../BSP/Errors.h"
#include "../Application/Model.h"
#include "../Application/Debug.h"

#include "lib_system.h"
#include "lib_packet.h"
#include "lib_json.h"
#include "lib_utils.h"
#include "lib_comm.h"
#include "lib_delay.h"
#include "lib_menu.h"
#include "lib_print.h"
#include "lib_state.h"
#include "../mcc_generated_files/tmr4.h"

#include "xc.h"

/**
 * @brief Extern all OEM Variables into this location.
 */
extern pinInputs_st pin;
extern GlobalControl global;
extern GlobalStatus status;
extern GlobalConfig config;
extern GlobalAttribute model;
extern pinOutputs_st outputs;
extern PIDControl pid;
extern elementCtrl_st ssr;
extern PythonUART pyuart;

void STATE_sync(void)
{   
    if(!global.inTestMode)
    {
       
    /* Update Attributes if Configuration Changes */
//    COMM_getData(COMM_STS_01, &model.modelName);
//    model.modelName = COMM_getModel();
//    COMM_updateModel(&model.modelName);
//    setBoilerModel();
    
    #ifndef DEBUG
    /* Update Statuses if Status Changes */
    COMM_sendData(COMM_STS_01, &status.supplyTemp);
    COMM_sendData(COMM_STS_02, &status.returnTemp);
    COMM_sendData(COMM_STS_03, &status.outsideTemp);
    //COMM_sendData(COMM_STS_04, &status.internalTemp);
    COMM_sendData(COMM_STS_05, &pid.setpoint);
    //COMM_sendData(COMM_STS_06, &status.estGPM);
    #endif

    /* Update Events if Events Changes */
//    
//    int modelType = getModelType(model.modelName);
//    static uint8_t tempVal;
//    switch(modelType)
//    {
//        case EMB_R:
//            COMM_sendData(COMM_EVENT_01, &outputs.stg1);
//            COMM_sendData(COMM_EVENT_02, &outputs.stg2);
//            break;
//        case EMB_M:
//            tempVal = pid.output; 
//            COMM_sendData(COMM_EVENT_01, &tempVal);
//            COMM_sendData(COMM_EVENT_02, &tempVal);
//            break;
//        default:
//            break;
//    }
    
    #ifndef DEBUG
    // Cast enum values to int32_t when passing to COMM_sendData
    int32_t temp_pump1 = (int32_t)outputs.pump1;
    int32_t temp_pump2 = (int32_t)outputs.pump2;
    int32_t temp_master_pump = (int32_t)outputs.master;
    int32_t temp_gas = (int32_t)outputs.gas;
    int32_t temp_w1_stat = (int32_t)pin.w1_stat;
    int32_t temp_w2_stat = (int32_t)pin.w2_stat;
    int32_t temp_lmcsw = (int32_t)pin.lmcsw;
    int32_t temp_autohighlimit = (int32_t)pin.autohighlimit;
    int32_t temp_manhighlimit = (int32_t)pin.manhighlimit;

    COMM_sendData(COMM_EVENT_03, &temp_pump1);
    COMM_sendData(COMM_EVENT_04, &temp_pump2);
    COMM_sendData(COMM_EVENT_05, &temp_gas);
    COMM_sendData(COMM_EVENT_06, &temp_w1_stat);
    COMM_sendData(COMM_EVENT_07, &temp_w2_stat);
    COMM_sendData(COMM_EVENT_08, &temp_lmcsw);
    COMM_sendData(COMM_EVENT_09, &temp_autohighlimit);
    COMM_sendData(COMM_EVENT_10, &temp_manhighlimit);

    COMM_sendData(COMM_EVENT_11, &status.validSupply);
    COMM_sendData(COMM_EVENT_12, &status.validReturn);
    COMM_sendData(COMM_EVENT_13, &status.validOutside);
    COMM_sendData(COMM_EVENT_14, &temp_master_pump);
    
    if (pin.autohighlimitcount > MAX_AUTO_LIMIT_EVENTS && status.errors.AUTO_LOCKOUT_RESET_ALLOWED)
    {
        COMM_sendData(COMM_EVENT_14, &status.errors.AUTO_LOCKOUT);  
    }
    #endif
    
        /* Update Configuration if Configurations have Changes */
    COMM_getData(COMM_CFG_03, &config.pumps[ZONE1].prePurge_s);
    COMM_getData(COMM_CFG_04, &config.pumps[ZONE2].prePurge_s);
    COMM_getData(COMM_CFG_05, &config.pumps[ZONE1].postPurge_s);
    COMM_getData(COMM_CFG_06, &config.pumps[ZONE2].postPurge_s);
    COMM_getData(COMM_CFG_07, &config.pumps[ZONE1].pumpExerciseSettime);
    COMM_getData(COMM_CFG_08, &config.pumps[ZONE2].pumpExerciseSettime);
    COMM_getData(COMM_CFG_09, &config.temps[ZONE1].warmWxShutdown);

    #ifndef DEBUG
    //Allow changes from both app and device (dial switches, physical interface items)
    COMM_sendData(COMM_CFG_13, &config.temps[ZONE1].zoneSetPointTemp);
    COMM_sendData(COMM_CFG_14, &config.temps[ZONE2].zoneSetPointTemp);
    #endif
    
    }
}