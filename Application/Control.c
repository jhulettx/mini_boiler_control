/***********************************************************************
 * File:   Control.c
 * Author: lbenda
 *
 * Created on 29 June, 2021, 11:12 AM
 * 
 * Determine what function the boiler will preform according to the
 * current state.
 ***********************************************************************/

//******************************************************************************
// Control Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: The main library for enabling boiler temperature control
// 
//*****************************************************************************

//******************************************************************************
// Headers
//******************************************************************************
#include "Control.h"
#include "Global.h"
#include "Model.h"
#include "Debug.h"
#include "../BSP/PIcalc.h"
#include "../BSP/Temperature.h"
#include "../BSP/Timer_1ms.h"
#include "../BSP/PID.h"
#include "../BSP/PWM.h"
#include "../BSP/PPS.h"
#include "../BSP/Inputs.h"
#include "../BSP/Timer_1ms.h"
#include "../BSP/Pumps.h"
#include "../mcc_generated_files/adc1.h"
#include "limits.h"
#include "../mcc_generated_files/pin_manager.h"
#include "../BSP/Errors.h"
#include "../lib/lib_system.h"
#include "../lib/lib_comm.h"
#include "../lib/lib_delay.h"

extern pinInputs_st pin;
extern GlobalControl global;
extern GlobalConfig config;
extern GlobalStatus status;
extern GlobalAttribute model;
extern pinOutputs_st outputs;
extern PIDControl pid;
extern elementCtrl_st ssr;
extern PythonUART pyuart;

//******************************************************************************
// Function Prototypes
//******************************************************************************
static void StageElements(void);
static void debounceISR(void);
//static void estimate_gpm(void);
//static void updateSysErrors(void);
static void status_led(void);
static void pumpPrePurge(void);
static void pumpPostPurge(void);
static void pumpExercise(void);
static void modulatedTimeComplete(void);
static void StartLEDSequence(void);
static void updateGasBoiler(bool gasEnabled);
//static void SwapPWMStage ();
uint8_t updateStagePWMDuties(float pid_output);
void Stage1_SoftwarePWM_10s(uint32_t ms10_counter);
uint8_t spCalc(void); //

//******************************************************************************
// Application related definitions
//******************************************************************************
#define SWITCH_DEBOUNCE_TIME_MS      10

//******************************************************************************
// Global Variables
//******************************************************************************
volatile uint8_t g_on_seconds_cmd = 0;
//static uint16_t stg1_duty = STG1_DUTYCYCLE;
//static uint16_t stg2_duty = STG2_DUTYCYCLE;
static uint32_t pwmsecondcounter = 0;
static uint32_t pump1PreCounter = 0;
static uint32_t pump2PreCounter = 0;
static uint32_t pump1PostCounter = 0;
static uint32_t pump2PostCounter = 0;
static uint16_t debounceDualCounter = SWITCH_DEBOUNCE_TIME_MS;

static uint8_t stageup_count = 0;
static uint8_t elements[NUM_ELEMENTS] = {0};
//static int last_element_on = -1;
static uint32_t element_active_time[NUM_ELEMENTS] = {0};
static uint32_t element_accumulated_time[NUM_ELEMENTS] = {0};
//static uint32_t earliest_active_element_time = 0;
static uint32_t stageup_start_time = 0;
static uint8_t stagedown_count = 0;
static uint32_t stagedown_start_time = 0;
static uint32_t timeouts[NUM_ELEMENTS] = {0};
static uint32_t stg1_on_delay = 0;
//static uint32_t powerled_toggle_count = 0;
//static uint32_t powerled_toggle_time = 0;

//static unsigned long int  mLastSwapTimeMs = 0;
static uint32_t Start_time = 0; // delay timer  
//static uint32_t wait_time = 0;  // timer to delay stage 2 activation
static uint32_t ms10_counter;  // for counting 10 milliseconds, increments every 10ms
static uint32_t previous10ms;  // previous value of ms10_counter
static uint32_t PWM_10ms;      // holds previous value of ms10_counter used in PWM
bool _busy;  // 1 = we are doing a pwm cycle
static uint8_t timeOn = 0; // how long the stage stays on
uint8_t duty = 0;   // duty cycle timer
uint8_t onTime = 0; // PWM on time
uint8_t test; // for testing code delete after testing
uint8_t Zone1; // used for debugging zone 1 set point

typedef enum {
    STG1_PWM_STG2_STAGE, STG2_PWM_STG1_STAGE
} SwapState_t;

//static SwapState_t mLastSwapState = STG1_PWM_STG2_STAGE;

/*********************************************************************
* Function: void initializeElementTypes(void)
*
* Overview: Initializes the element GPIO output upon startup
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
void initializeElementTypes(void)
{
    //Set Configuration Based on DIP4
    for(int i = 0; i < 2; i++)
    {
        switch(getModelType(model.modelName))
        {
            case EMB_R:
                ppsMapping(STG1, _OUTPUT, _STAGE); //_STAGE
                ppsMapping(STG2, _OUTPUT, _STAGE); //_STAGE
                ssr.element[i].elementenabled = 1; // enable the stage
                ssr.element[i].elementCtrlType = _STAGE; //Mechanical type
                ssr.element[i].stageupdelaycounter = STAGEUP_DELAY_MS; // 20s
                ssr.element[i].stagedowndelaycounter = STAGEDOWN_DELAY_MS; // 5s
                global.boilerModelSelected = EMB_R;
                break;
            case EMB_M:
                ppsMapping(STG1, _OUTPUT, _PWM); //_PWM   
                ppsMapping(STG2, _OUTPUT, _PWM); //_PWM
                ssr.element[i].elementenabled = 1; // enable the stage
                ssr.element[i].elementCtrlType = _PWM; //SSR type
                global.boilerModelSelected = EMB_M;
                break;
            default:
                ppsMapping(STG1, _OUTPUT, _STAGE); //_STAGE
                ppsMapping(STG2, _OUTPUT, _STAGE); //_STAGE 
                ssr.element[i].elementenabled = 1; // enable the stage
                ssr.element[i].elementCtrlType = _STAGE; //Mechanical type
                ssr.element[i].stageupdelaycounter = STAGEUP_DELAY_MS; // 20s
                ssr.element[i].stagedowndelaycounter = STAGEDOWN_DELAY_MS; // 5s
                global.boilerModelSelected = EMB_R;
                break;
        }   
    }
}

// set up stages for PWM or relay type input
//static void SwapPWMStage( SwapState_t swapState )
//{   
//    switch ( swapState )
//    {
//        case STG1_PWM_STG2_STAGE:
//            ppsMapping(STG1, _OUTPUT, _PWM); //_PWM  
//            ppsMapping(STG2, _OUTPUT, _STAGE); //_PWM
//
//            ssr.element[0].elementenabled = 1;
//            ssr.element[0].elementCtrlType = _PWM; //SSR type
//
//            ssr.element[1].elementenabled = 1;
//            ssr.element[1].elementCtrlType = _STAGE; //SSR type
//            
//            break;
//        case STG2_PWM_STG1_STAGE:
//            ppsMapping(STG1, _OUTPUT, _STAGE); //_PWM 
//            ppsMapping(STG2, _OUTPUT, _PWM); //_PWM  
//
//            ssr.element[0].elementenabled = 1;
//            ssr.element[0].elementCtrlType = _STAGE; //SSR type
//
//            ssr.element[1].elementenabled = 1;
//            ssr.element[1].elementCtrlType = _PWM; //SSR type
//            
//            break;
//    }
//    
//    mLastSwapTimeMs = c_millis();
//    global.boilerModelSelected = EMB_M;
//}

//! Timebase swap, use SwapPWMStage().
//static void SwapManager()
//{
//    mLastSwapState = (STG2_PWM_STG1_STAGE == mLastSwapState) ? STG1_PWM_STG2_STAGE : STG2_PWM_STG1_STAGE;
//    SwapPWMStage( mLastSwapState );    
//}

/*********************************************************************
* Function: void updateStagePWMDuties(float pid_output)
* Modified by: Jeff H
* Overview: Update the duty cycle
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
uint8_t updateStagePWMDuties(float pid_output)
{
    // Low-pass filter on the duty command ---
    // Choose a time constant tau and a sample time Ts (PID Writes here every 16ms).
    // alpha = Ts / (tau_s + Ts);
//    static float duty_smooth = 0.0f;
//    const float Ts = 0.016f;       // 16ms typical "old value"
//    const float Ts = 1.0f;       // 1 second #this could be wrong#
//    const float tau_s = 1.0f;    // 0.5s smoothing; increase for slower response
//    const float alpha = Ts / (tau_s + Ts);
//    
//    // Clamp incoming PID output to 0..100 just in case
//    if(pid_output < 0.0f) pid_output = 0.0f;
//    if(pid_output > 100.0f) pid_output = 100.0f;
    
    // One-pole IIR: y[k] = y[k-1] + alpha*(u[k] - y[k-1])
//    duty_smooth += alpha * (pid_output - duty_smooth);
    
    // Snap and convert to 0..10 seconds ON
//    uint8_t percent10  = round_to_nearest_10_percent(duty_smooth);
//    uint8_t on_seconds = percent10_to_on_seconds(percent10);
//    
//    return on_seconds;
    
    // --- Convert filtered % into 16-bit duty cycle ---
//    uint16_t duty = (uint16_t)((duty_smooth * 65535.0f) / 100.0f);

//    for (int i = 0; i < 2; i++)
//    {
//        if (ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
//        {
//            if (i == 0)
//            {
//                stg1_duty = duty;
//                STG_SetPWMDutyToElement0(stg1_duty);  
//            }
//            else
//            {
//                stg2_duty = duty;
//                STG_SetPWMDutyToElement1(stg2_duty);  
//            }
//        }
//    }
}

/*****************New 1/11/26 *************************************************/
//static inline uint8_t round_to_nearest_10_percent(float x)
//{
//    // Clamp
//    if (x <= 0.0f)   return 0;
//    if (x >= 100.0f) return 100;
//
//    // Nearest 10: add 5 then truncate, then snap to multiple of 10
//    int v = (int)(x + 5.0f);
//    v = (v / 10) * 10;
//
//    // Safety clamp
//    if (v < 0)   v = 0;
//    if (v > 100) v = 100;
//
//    return (uint8_t)v; // {0,10,...,100}
//}

/******************New 1/21/26 ***********************************************/
/**
 * calculate setpoint from tank output temp and make sure it is not negative
 */
uint8_t spCalc(void)
{
    float temp;        // output of subtraction
    uint8_t Ctemp;     // used for result

    temp = config.temps[ZONE1].zoneSetPointTemp - status.supplyTemp;

    if (temp < 0.0f)
    {
        Ctemp = 0;
    }
    else
    {
        Ctemp = (uint8_t)temp;
    }
    
    return(Ctemp);
}
            
/*********************************************************************
* Function: void controlInitialize(void)
*
* Overview: Initializes the boiler control by configuring the required peripherals.
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
void controlInitialize(void)
{
    initializeElementTypes();
    
    global.isstageupcomplete = false;
    global.pwm_delayelapsed = false;
    global.ledrestartcomplete = false;
    global.statusledtoggle = false;
    global.ledToggleCounter = 0;
    global.milliseconds = 0;
    global.active_element = -1;
    global.inTestMode = false; //disables test mode after reset 
    pyuart.msgRdyFlag = 0;
    
    STGS_Off(); // start with stages off and PWM off
    global.pwm_on = INACTIVE;
    
    //Turn on a timer, so to generate periodic interrupts.
    TIMER_SetConfiguration(TIMER_CONFIGURATION_1MS);
    
    //Register callback functions, so it gets called periodically
    //when the timer interrupts occur (in this case at 1:1 rate, so StageElements()
    //executes once per 1ms).
//    TIMER_RequestTick(&StageElements, 1);  // turn stages on/off as needed
//    TIMER_RequestTick(&updateSysErrors, 1);
    TIMER_RequestTick(&debounceISR, 1);
    TIMER_RequestTick(&status_led, 1);
    TIMER_RequestTick(&pumpPrePurge, 1);
    TIMER_RequestTick(&pumpPostPurge, 1);
    TIMER_RequestTick(&pumpExercise, 1);
    TIMER_RequestTick(&modulatedTimeComplete, 1);
    TIMER_RequestTick(&StartLEDSequence, 300);
}

/*********************************************************************
* Function: void StartLEDSequence(void)
*
* Overview: Control task function which updates the value LEDs as 
*   commanded at 300ms interrupt call rate.
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
void StartLEDSequence(void)
{ 
    if(!global.ledrestartcomplete)
    {
        global.ledToggleCounter++;
        if(global.ledToggleCounter >= LED_TOGGLE_TIME_MS)
        {
            global.ledToggleCounter = 0;
        }
    }  
}

/* ## TESTING GET PWM ON TIME: delete after testing ##*/
void testing(void)
{    
    if((pin.w1_stat || pin.w2_stat))
    {
        if((ms10_counter - previous10ms) >= 100)
        {
//            PIDCompute(&pid); 
//            status.one_second = ON;
//            pid.output = 50.00;
//            onTime = updateStagePWMDuties(pid.output);
            updateThermistors(); // for testing
            test = 1;
            onTime = PIcalc();
//            Stage1_SoftwarePWM_10s(onTime);
//            uint8_t sec_in_window = (uint8_t)((ms10_counter / 100u) % 10u); // 0..9
//            bool on = (sec_in_window < g_on_seconds_cmd); // 0..10 maps nicely
            previous10ms = ms10_counter;
            PWMduty();  // go handle PWM duties
        }
    }
}

//^^^^^^^^^^^^^^ PWM TESTING ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
/**
 * @brief set stage1 on / off % cycle, keep stage1 on until the counter = 0
 */
void PWMduty(void)
{     
    printf("Do PWM \r\n");  // Section 4 PWM @@@@@@@@@@@@@@@@@@@@@@@@
    if(!_busy)
    {
        timeOn = onTime;    // load stage on time
        duty = dutyCycle;   // 10s duty
    }

    if(global.pwm_on)  // are we in PWM mode
    {   
        _busy = 1;  // yes, set busy flag so we can finish a complete duty cycle
    }

    if(timeOn)
    {
        STAGE1_SetHigh();
    }

    if((!timeOn)&&(duty))
    {
        STAGE1_SetLow();
    }

    if((timeOn)||(duty))
    {   // decrement counters
        if(timeOn)
            timeOn--;
        duty--;
    }

    if(!duty)
        _busy = 0; // duty cycle is done turn off busy flag  
}
//######################## END TESTING AREA ####################################

/*********************************************************************
* Function: void controlTasks(void)
*
* Overview: Control task function which updates the value of the
*           commanded PWM to enable proper temperature control
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
void controlTasks(void)
{     
    static uint32_t lastPIDTime = 0;
    uint32_t CurrentTime = c_millis();
    const float TEMP_DIFF_WITHIN_2_DEGREES = 2.0;
    const uint8_t TEMP_WITHIN_10_DEGREES = 10;
    static uint8_t Tcalc, spDiff; // used in (setpoint - boiler output temp)
    Zone1 = config.temps[ZONE1].zoneSetPointTemp; // copy zone 1 set point for debugging
    
    if(global.inTestMode == false)
    {           
        if(!pin.eheat) //E Heat not active, normal control
        {
            updateThermistors(); 
            updateGasBoiler(global.gasboilerenabled);
            pid.setpoint = updateSystemSetpoint();
            updateWarmWeather();

            if((ms10_counter - previous10ms) >= 100)
            {
                onTime = PIcalc();
                previous10ms = ms10_counter;
                Tcalc = spCalc();
                test = 0;   // delete after testing
            } //end of new section
              
            test = 1;   // delete after testing
            
/***************************************************************************
 *                           EMB-M SECTION
 *                        HANDLES PWM SERVICES
 *          This section is only run if the following is true. 
 * dualfuel = electric, W1 or W2 are active, high limits are inactive, 
 * LMC is active, pump 1 & 2 prepurge is done, warm weather is off.
 ***************************************************************************/
        if(global.boilerModel == EMB_M)
        {
            spDiff = spCalc();  // subtract ST temp from setpoint
            if((!pin.dualfuel) && (pin.w1_stat || pin.w2_stat) && (pin.autohighlimit == INACTIVE && pin.manhighlimit == INACTIVE) 
                && (pin.lmcsw == ACTIVE) && (global.pump1prepurgedone || global.pump2prepurgedone) && (status.warmwxactivated == OFF))
            {    // control 1
                if((global.boilerModel == EMB_M)&&(!global.pwm_on) && (spDiff)) // This section is for model EMB_M
                {
                    if(!outputs.stg2)
                        printf("stage2 ON control 1 \r\n"); //control 1 @@@@@@@@
                    STAGE2_SetHigh();
                    outputs.stg2 = ON;
                    
    // subtract setpoint from supply temp, if the result is greater than 2.0 and
    // PWM is INACTIVE turn stage 1 on full
                    if((spDiff >= TEMP_WITHIN_10_DEGREES) && (!global.pwm_on))
                    {   
                        if((stg1_on_delay == 0)&&(outputs.stg1 == OFF))
                            stg1_on_delay = c_millis();
    
                        if((c_millis() - stg1_on_delay) >= 5000)
                        {   // wait 5 seconds then turn on stage 1
                            if(!outputs.stg1)
                                printf("stage1 ON control 1 after delay \r\n"); // @@@@@@@
                            STAGE1_SetHigh();
                            outputs.stg1 = ON;
                            stg1_on_delay = 0;  // reset counter
                        }  
                    }
                    else if((spDiff < TEMP_WITHIN_10_DEGREES) && (!global.pwm_on))
                    {
                        global.pwm_on = ACTIVE;  // turn on PWM
                    }
                }    
                    if((spDiff < TEMP_WITHIN_10_DEGREES) && (global.pwm_on))  // stage 1 is now using PWM 
                    {
                        if((ms10_counter - PWM_10ms) >= 100)
                        {
                            PWM_10ms = ms10_counter;
                            PWMduty();  // go handle PWM duties
                        }
                        
                        spDiff = spCalc();  // subtract ST temp from setpoint
                        if(spDiff == 0)
                        {
                            global.pwm_on = INACTIVE;  // turn off PWM
                            STGS_Off();
                        }
                    }
                   
            }
        } // end of EMB-M section
            
/*******************************************************************************
 *                          EMB-R SECTION                   
 ******************************************************************************/                
//            if(global.boilerModel == EMB_R) // This section is for model EMB_R
//            {
//                // TODO: put boiler relay model here 1/15/25
//            }
//      }  
//            else  // no w in or hi-limit open or LMC active or dual fuel mode active
//            {     // or a prepurge is happening or warm air is active
//                if((outputs.stg1)||(outputs.stg2))
//                {
//                    printf("control section 1 stages off \r\n"); //@@@@@@@@@@@@
//                    STGS_Off(); // something is wrong turn off stages.
//                }
//            } 
        }  // TODO: a different system will have to be use for the E jumper active section
        else //********* E JUMPER IS IN ACTIVE POSITION *************
        {   // control section 2
            printf("E jumper active control 2\r\n"); // control section 2 @@@@@@@
            updateThermistors();
            
            if((CurrentTime - lastPIDTime) >= 500)
            {   
                EL_LED_Toggle();
                lastPIDTime=CurrentTime;
            }    

            config.temps[ZONE1].zoneSetPointTemp = 180.0;
            config.temps[ZONE2].zoneSetPointTemp = 180.0;
            test = 6; // delete after testing
            if(pin.autohighlimit == INACTIVE && pin.manhighlimit == INACTIVE && pin.lmcsw == ACTIVE)
            { // S2        
                ZONEPUMP_IsCommanded(ZONE1, ACTIVE); // turn on pumps
                ZONEPUMP_IsCommanded(ZONE2, ACTIVE);
                if(status.supplyTemp>=pid.setpoint)
                {   // if the tank outlet is higher than the set point, kill stages
                    pid.output=0.0;
                    updateStagePWMDuties(pid.output);
//                    for(int i=0;i<2;i++)
//                    {
//                        if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
//                        {
                            STGS_Off();
//                        }
//                        if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _STAGE) 
//                        {
//                            manSSR(i, 0);         
//                            ssr.element[i].isstaging = 0; 
//                         }
//                }
//            }
                
                }
                else  // temp is good
                {
                    pid.output = 100.0;
                    STGS_On(); 
                }
//                int i;
//                for(i = 0; i < 2; i++)
//                {    
//                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
//                    {
//                        STGS_On();
//                    }
//                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _STAGE)
//                    {   
//                        if((pid.setpoint-status.supplyTemp)>TEMP_DIFF_WITHIN_2_DEGREES)
// ***************        {   if(Start_time == 0)
//                            { 
//                                Start_time = c_millis();
//                            }
//                            if((c_millis()- Start_time)>=10000)
//                            {
//                              manSSR(i, 1);         
//                              ssr.element[i].isstaging = 1;
//                            }
//                            else
//                            {
//                                manSSR(i, 0);         
//                              ssr.element[i].isstaging = 0;
//                            }
//                    }
//                    else
//                    {
//                        Start_time = 0;
//                        manSSR(i, 0);         
//                        ssr.element[i].isstaging = 0;
//                    }
//                            if((pid.output)<=0.0)
//                            {
//                                for(int i = 0; i < 2; i++)
//                                {
//                                    if(ssr.element[i].elementCtrlType == _STAGE)
//                                    {
//                                         // TO DO
//                                    }
//                                }
//                            }
//                    }
//                }
            }  //S2
//            } 
            if(pin.autohighlimit == ACTIVE || pin.manhighlimit == ACTIVE || pin.lmcsw == INACTIVE)
            {   // one of the hi-limits is open or LMC is open 
                printf("E active error control 2 \r\n"); // control section 2 @@@@@@
//                pid.output = 0.0;
//                updateStagePWMDuties(pid.output);
                STGS_Off(); 

//                int i;
//                for(i = 0; i < 2; i++)
//                  {
//                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
//                    {
//                        STGS_Off();
//                    }
//                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _STAGE)
//                    {
//                        manSSR(i, 0);
//                        ssr.element[i].isstaging = 0;
//                    }
//                  } // end of for(i = 0; i < 2; i++)
             }
        } // end of E active section 
    } // end of if(not in test mode)
    else
    {
        updateThermistors(); //continually update thermistor readings if in test mode
    } 
}  // END of controlTasks

/***********************************************************************
* Function: void millis_isr(void)
*
* Overview: TMR2 interrupt service routine refresh c_millis
*
* PreCondition: None
*
* Input:  None
*
* Output: None
************************************************************************/
void c_millis_isr(void)
{
    global.milliseconds++;
}

unsigned long int c_millis(void)
{
    return global.milliseconds;
}

/**
 * @brief ISR debounce for mechanical switch jitter.
 */
static void debounceISR(void)
{    
    if(DUAL_GetValue()==0) //Dual Fuel Present
    {
        //Initiate De-bounce checking.
        debounceDualCounter++;
        
        //Check if the de-bounce interval has been satisfied.  If so, set dualfuel active
        if((debounceDualCounter >= SWITCH_DEBOUNCE_TIME_MS) && (DUAL_GetValue()==1))
        {
            pin.dualfuel = ACTIVE;
            debounceDualCounter = 0;
        }
    }
    
    if(DUAL_GetValue()==1) //Dual Fuel Present
    {
        //Initiate De-bounce checking.
        debounceDualCounter++;
        
        //Check if the de-bounce interval has been satisfied.  If so, set dualfuel Inactive
        if((debounceDualCounter >= SWITCH_DEBOUNCE_TIME_MS) && (DUAL_GetValue()==0))
        {
            pin.dualfuel = INACTIVE;
            debounceDualCounter = 0;
        }
    }
}

/**
 * @brief update Status LED to proper color
 */
bool isFading = false;

static void status_led(void)
{
    static uint32_t lastToggleTime = 0;
    uint32_t ledTime = c_millis();

    // Check if it's time to toggle the LED
    if (!isFading && (ledTime - lastToggleTime >= POWER_LEDTOGGLE_MS)) {
      // Toggle the LED
      SYS_LED_Toggle();

      // Get the current color
      LEDColor_et color = getLEDStatus();

      // Set the LED color if it's not currently fading to green
      if (color != FADEGREEN) {
        setLEDStatus(color);
      }

      // Update the last toggle time
      lastToggleTime = ledTime;
    }

    // Fade the LED to green if necessary
    if (getLEDStatus() == FADEGREEN) {
      fadeColor(hGREEN, 1000);
    }
}

/**
 * @brief Update All System Error States
 */
//static void updateSysErrors(void)
//{
 /* Obsoleting due to EC removal. Maintaining commented code for possible future use */
//   checkAutoLockout();
//   checkLowTemperature();
//   checkHighTemperature();
//   checkHeatFailure();
//}

/*********************************************************************
* Function: static void updateGasBoiler(bool gasEnabled)
*
* Overview: This callback function gets called periodically (1/1000ms) in control 
 *          tasks function.  
 *          This function is used to update when the gas boiler should be active 
 *          based on the switched inputs (power load active/inactive, timed out 
 *          heat call)
*   
* PreCondition: None
*
* Input:  updateGasBoiler(bool gasEnabled)
*
* Output: None
********************************************************************/
static void updateGasBoiler(bool gasEnabled)
{
    if(global.inTestMode == false)
    {
        if(!pin.dualfuel) // front switch not in gas position
        {
            if(gasEnabled)
            {
                if(pin.w1_stat || pin.w2_stat)
                {
                    Output_IsCommanded(EXTBOILER, ON);
                }
                if(!pin.w1_stat && !pin.w2_stat)
                {
                    Output_IsCommanded(EXTBOILER, OFF);
                }
            }
            else
            {
                Output_IsCommanded(EXTBOILER, OFF);
            }
        }
        else // front switch in gas position 
        {
            if(pin.w1_stat || pin.w2_stat)
            {
                Output_IsCommanded(EXTBOILER, ON);
            }
            if(!pin.w1_stat && !pin.w2_stat)
            {
                Output_IsCommanded(EXTBOILER, OFF);
            }
        }
    }
    else //Manual Control Overrides Conditions Above
    {
       //Gas Boiler Turned on/off in receive message
    }
}

/*********************************************************************
* Function: static void adc_isr(void)
*
* Overview: TMR5 interrupt service routine (10ms) refresh
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
void adc_isr(void)
{    
    ms10_counter++; // 10ms counter it increments when ADC ISR is called
//    if(Start_time)  // when timer is loaded start decrementing
//        Start_time--;
    ADC1_SoftwareTriggerDisable(); 
}

#define NUM_SAMPLES 10

/**
 *          AVERAGE THERMISTOR READINGS 
 */
float rollingAverage(float newValue, float* samples, uint8_t* index) 
{
    float sum = 0.0;
    samples[*index] = newValue;
    *index = (*index + 1) % NUM_SAMPLES;
    
    for (int i = 0; i < NUM_SAMPLES; i++) {
        sum += samples[i];
    }

    return sum / NUM_SAMPLES;
}

/**
 *          UPDATE THERMISTORS
 */
void updateThermistors(void) 
{
    static float inletTempSamples[NUM_SAMPLES] = {0};
    static float outletTempSamples[NUM_SAMPLES] = {0};
    static float outsideTempSamples[NUM_SAMPLES] = {0};
    
    static uint8_t inletTempIndex = 0;
    static uint8_t outletTempIndex = 0;
    static uint8_t outsideTempIndex = 0;

    if (ADC1_IsConversionComplete(Inlet_Temp)) 
    {
        float inletTemp = updateThermistorValues(Inlet_Temp);
        float outletTemp = updateThermistorValues(Outlet_Temp);
        float outsideTemp = updateThermistorValues(Outside_Temp);
        
        status.returnTemp = rollingAverage(inletTemp, inletTempSamples, &inletTempIndex);
        status.supplyTemp = rollingAverage(outletTemp, outletTempSamples, &outletTempIndex);
        status.outsideTemp = rollingAverage(outsideTemp, outsideTempSamples, &outsideTempIndex);
        status.internalTemp = estimateInternalTemperature(Outlet_Temp, Inlet_Temp);
    } 

    static time_t lastSentTime = 0;
    time_t currentTime = c_millis() / 1000;  // Assuming c_millis() returns time in milliseconds
    test = 2;   // testing
    // Reset count if it's a new day
    if (currentTime > lastSentTime) 
    {
//        DEBUG_PRINT("RT = %.1f ?F, %d ", status.returnTemp, ADC1_ConversionResultGet(Inlet_Temp));
//        DEBUG_PRINT("ST = %.1f ?F, %d ", status.supplyTemp, ADC1_ConversionResultGet(Outlet_Temp));
//        DEBUG_PRINT("OT = %.1f ?F, %d \r\n", status.outsideTemp, ADC1_ConversionResultGet(Outside_Temp));
//        DEBUG_PRINT("1ST = %.1f ?F ", config.temps[ZONE1].zoneSetPointTemp);
//        DEBUG_PRINT("2ST = %.1f ?F ", config.temps[ZONE2].zoneSetPointTemp);
//        DEBUG_PRINT("SP = %.2f ?F ", pid.setpoint);
//        DEBUG_PRINT("PID = %.2f% \r\n", pid.output);
//        DEBUG_PRINT("T,%.1f,%.1f,%u\r\n", status.supplyTemp, status.outsideTemp, status.onTime);
        //DEBUG_PRINT("T,%.1f,%.1f\r\n", status.supplyTemp, status.outsideTemp);
        lastSentTime = currentTime;   
    }
}

/*********************************************************************
* Function: static void updateWarmWeather(void)
*
* Overview: Reads the value of the Outside Thermistors to allows/disallows heating
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
void updateWarmWeather(void)
{ 
    if((status.outsideTemp > config.temps[ZONE1].warmWxShutdown) && (status.validOutside == 0)) 
    {
        status.warmwxactivated = ON;
    }
    else
    {
        status.warmwxactivated = OFF;
    }
}

/*********************************************************************
* Function: float outdoorReset(float targetTemp, int16_t efficiency)
*
* Overview: Reads the outside temperature and and adjusts the setpoint accordingly
*
* PreCondition: None
*
* Input:  None
*
* Output: float targetTemp adjusted for outdoorReset
********************************************************************/
float outdoorReset(float targetTemp, uint8_t efficiency)
{
    float tempTarget = targetTemp;
    switch(efficiency)
    {
        case 0:
            tempTarget = (tempTarget)+((-0.2985*status.outsideTemp));
            break;
        case 1:
            tempTarget = (tempTarget)+((-0.4478*status.outsideTemp));
            break;
        case 2:
            tempTarget = (tempTarget)+((-0.5970*status.outsideTemp));
            break;
        case 3:
            tempTarget = (tempTarget)+((-0.7463*status.outsideTemp));
            break;
        case 4:
            tempTarget = (tempTarget)+((-0.8955*status.outsideTemp));
            break;
        case 5:
            tempTarget = (tempTarget)+((-1.0448*status.outsideTemp));
            break;
        case 6:
            tempTarget = (tempTarget)+((-1.1940*status.outsideTemp));
            break;
        case 7:
            tempTarget = (tempTarget)+((-1.3433*status.outsideTemp));
            break;
        default:
            break;
    }
     
    if((efficiency == 0) || (efficiency == 1) || (efficiency == 2) || (efficiency == 3) || (efficiency == 4)) //High Mass
    {
        if(tempTarget >= 160.0)
        {
            tempTarget = 160.0;
            return tempTarget;
        }
        if(tempTarget <= 70.0)
        {
            tempTarget = 70.0;
            return tempTarget;
        }
        else
        {
            return tempTarget;
        }
    }
    if((efficiency == 5) || (efficiency == 6) || (efficiency == 7)) //Low Mass
    {
        if(tempTarget >= 180.0)
        {
            tempTarget = 180.0;
            return tempTarget;
        }
        if(tempTarget <= 70.0)
        {
            tempTarget = 70.0;
            return tempTarget;
        }
        else
        {
            return tempTarget;
        }
    }
    return tempTarget; 
}

/*********************************************************************
* Function: static void pumpExercise(void)
*
* Overview: This callback function gets called periodically (1/1ms) by the timer 
 *          interrupt event handler.  
 *          This function is used to determine if the pumps have been activated 
 *          within the past 24 hours.
*           If they haven't the system will 'bump' the pumps for 10 seconds.
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
static void pumpExercise(void)
{
    if(global.inTestMode == false)
    {
        int n; 
        for (n = 0; n < 1; n++) 
        {
            if(config.pumps[n].pumpExerciseSettime > 0)
            {
                config.pumps[n].pumpExerciseMSCounter++;
                if(config.pumps[n].pumpExerciseMSCounter >= 1000)
                {
                    config.pumps[n].pumpExerciseMSCounter = 0;
                    config.pumps[n].pumpExerciseSecCounter++;
                    if(config.pumps[n].pumpExerciseSecCounter >= config.pumps[n].pumpExerciseSettime)
                    {
                        ZONEPUMP_IsCommanded(n, ACTIVE);
                        config.pumps[n].pumpExerciseSecCounter = 0;
                    }
                }
            }
        }
    }
}

static uint32_t zone1ActiveTime = 0;

/*********************************************************************
* Function: static void pumpPrePurge(void)
*
* Overview: This callback function gets called periodically (1/1ms) by the timer 
 *          interrupt event handler.  
 *          This function is used to set flag to turn on elements with heat calls
*           after pre purging the system.
*
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
static void pumpPrePurge(void)
{
    bool masterPumpActive = false;
    
    if(global.inTestMode == false)
    {
        if(!pin.eheat)
        {
            if(pin.hightemp && zone1ActiveTime >= HIGHTEMP_TIMEOUT_MS)
            {
                config.pumps[ZONE1].pumpHighTempTimedOut = true;
            }
            else
            {
                config.pumps[ZONE1].pumpHighTempTimedOut = false;
            }
            if(pin.w1_stat == ACTIVE)
            {
                //***Pump is on as long as zone call active.
                ZONEPUMP_IsCommanded(ZONE1, ACTIVE);
                zone1ActiveTime++;

                //Initiate Pre Purge Time checking.
                if(pump1PreCounter >= (PUMP_COUNTDELAY_TIME_MS*config.pumps[ZONE1].prePurge_s))
                {
                    pump1PreCounter = 0;
                    global.pump1prepurgedone = 1;
                }
                pump1PreCounter++;
            }
            else //reset timing for High Temp priority timeout.
            {
                zone1ActiveTime = 0;
            }
            
            if(pin.w2_stat == ACTIVE)
            {
                //***Pump on as long as zone call active and Zone 1 is not high temp priority AND Calling
                if(!pin.hightemp || (pin.hightemp && pin.w1_stat != ACTIVE) || (pin.hightemp && zone1ActiveTime >= HIGHTEMP_TIMEOUT_MS))
                {
                    ZONEPUMP_IsCommanded(ZONE2, ACTIVE);
                }
                else
                {
                    ZONEPUMP_IsCommanded(ZONE2, INACTIVE);
                }
                //Initiate Pre Purge Time checking.
                if(pump2PreCounter >= (PUMP_COUNTDELAY_TIME_MS*config.pumps[ZONE2].prePurge_s))
                {
                    pump2PreCounter = 0;
                    global.pump2prepurgedone = 1;
                }
                pump2PreCounter++;
            }

            // "re-arm" pump pre purge counters when no heat call.
            if(pump1PreCounter != 0 && pin.w1_stat == INACTIVE)
            {
                pump1PreCounter = 0;
                global.pump1prepurgedone = 0;
            }
            // "re-arm" pump pre purge counters when no heat call.
            if(pump2PreCounter != 0 && pin.w2_stat == INACTIVE)
            {
                pump2PreCounter = 0;
                global.pump2prepurgedone = 0;
            }
            
            if(pin.autohighlimit == ACTIVE || pin.manhighlimit == ACTIVE || pin.lmcsw == INACTIVE)
            {
                pump2PreCounter = 0;
                pump1PreCounter = 0;
                global.pump2prepurgedone = 0;
                global.pump1prepurgedone = 0;
            }
        }
        // Master pump control
        if(PUMP1_GetValue() || PUMP2_GetValue())
        {
            masterPumpActive = true;
            ZONEPUMP_IsCommanded(MASTER, masterPumpActive);
        }
        else
        {
            masterPumpActive = false;
            ZONEPUMP_IsCommanded(MASTER, masterPumpActive);
        }  
    } //Test Mode exits this section and does nothing
}


/*********************************************************************
* Function: static void pumpPostPurge(void)
*
* Overview: This callback function gets called periodically (1/1ms) by the timer interrupt event
*           handler.  This function is used to adjust when the pumps turn off after heat call(s).
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
*********************************************************************/
static void pumpPostPurge(void)
{
    if(global.inTestMode == false)
    {
        if(!pin.eheat)
        {
            if(pin.w1_stat == INACTIVE)
            {
                //Check if the post purge interval has been satisfied.
                if(pump1PostCounter >= (PUMP_COUNTDELAY_TIME_MS*config.pumps[ZONE1].postPurge_s))
                {
                    ZONEPUMP_IsCommanded(ZONE1, INACTIVE);
                    pump1PostCounter = 0;
                }
                else
                {
                    pump1PostCounter++;
                }
            }

            if((pin.w2_stat == INACTIVE) || (pin.hightemp && pin.w1_stat == ACTIVE))
            {
                //Check if the post purge interval has been satisfied.
                if(pump2PostCounter >= (PUMP_COUNTDELAY_TIME_MS*config.pumps[ZONE2].postPurge_s))
                {
                    ZONEPUMP_IsCommanded(ZONE2, INACTIVE);
                    pump2PostCounter = 0;
                }
                else
                {
                    pump2PostCounter++;
                }
            }

            // "re-arm" pump post purge counters.
            if(pump1PostCounter != 0 && pin.w1_stat == ACTIVE)
            {
                pump1PostCounter = 0;
            }
            if(pump2PostCounter != 0 && pin.w2_stat == ACTIVE)
            {
                pump2PostCounter = 0;
            }
        }
    }
}

/*********************************************************************
* Function: static void modulatedTimeComplete(void)
*
* Overview: This callback function gets called periodically (1/1ms) by the timer 
 *          interrupt event handler.  
 *          This function is used determine if the PWM outputs have been at 100% 
 *          for 20 seconds.
*           This function is only used for EMB_M mode.
 * 
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
static void modulatedTimeComplete(void)
{
    if(global.boilerModel == EMB_M) // only use this function if model is EMB_M
    {
//        if(pid.output >= 100.0 && global.pwm_on && !global.pwm_delayelapsed)
        if(onTime >= 10 && global.pwm_on && !global.pwm_delayelapsed)
        {
            pwmsecondcounter++;
            if(pwmsecondcounter >= PWM_FULL_DELAY_TIME_MS)  // 20s delay
            {
                pwmsecondcounter = 0;
                global.pwm_delayelapsed = true;
            }
        }
        
//        if(pid.output < 100.0 || !global.pwm_on)
        if(onTime < 10 || !global.pwm_on)
        {
            pwmsecondcounter = 0;
            global.pwm_delayelapsed = false;
            int i; 
            for(i=0; i<2; i++)
            {   
                ssr.element[i].isstaging = 0;
            }
        }
    }
//    else
//    {
//        
//    }
}

/*********************************************************************
* Function: static void StageElements(void)
*
* Overview: This callback function gets called periodically (1/1000ms) by the 
 *          timer interrupt event handler.  
 *          This function is used to periodically sample the PWM output and 
 *          implements a staging algorithm to add/remove the relay stage 
 *          without creating transient spike loading on the building power.
*           This 
* PreCondition: None
*
* Input:  None
*
* Output: None
********************************************************************/
static void StageElements(void)
{
    if(global.inTestMode == false)
    {
        printf("Stage Element section \r\n"); //@@@@@@@@@@@@@@@@@@@@@@@
        if(!pin.eheat) //E Heat not active, normal control
        {
            uint8_t i;
            uint32_t current_time = c_millis();
                         
            if((!pin.dualfuel) && (pin.w1_stat) && (pin.autohighlimit == INACTIVE && pin.manhighlimit == INACTIVE) // added || pin.w2_stat
                && (pin.lmcsw == ACTIVE) && (global.pump1prepurgedone || global.pump2prepurgedone) 
                && (global.boilerModel == EMB_R) && (status.warmwxactivated == OFF)) 
            {
                if(pid.output == 0.0)
                {
                    STGS_Off();
                    for (i = 0; i < NUM_ELEMENTS; i++)
                    {
                        if (elements[i])
                        {
                            manSSR(i, 0);
                            elements[i] = 0;
                            // Check if element has timed out
                            if (current_time - timeouts[i] > STG_TIMEOUT_MS)
                            {
                                timeouts[i] = 0;
                            }
                        }
                    }
                    return;
                }
                
                // Count number of currently on elements
                uint8_t num_on = 0;
                for (i = 0; i < NUM_ELEMENTS; i++)
                {   //TODO: change to check if stage1 or stage2 is on 1/16/26
                    if (elements[i])
                    {
                        num_on++;
                    }
                }  
                // Update accumulated time for all active elements
                for (i = 0; i < NUM_ELEMENTS; i++)
                {
                    if (elements[i]) //if element on, recalc accumulated time.
                    {
                        element_accumulated_time[i] += current_time - element_active_time[i];
                        element_active_time[i] = current_time;
                    }
                }
                
                // Check if stageup is required
                if (pid.output >= 50.0 && num_on <= MAX_STAGEUP_ELEMENTS) //Tiered staging. 50% and 75%.
                {
                    // Check if stageup has already started
                    if (stageup_count == 0)
                    {
                        stageup_start_time = current_time;
                        stageup_count++;
                        // Find the next available element to turn on
                        for (i = 0; i < NUM_ELEMENTS; i++)
                        { // TODO: change to just activate stage1 1/16/26
                            if (!elements[i])
                            {
                                global.active_element = i;
                                break;
                            }
                        }
                    }
                    // Check if stageup delay has elapsed
                    if ((current_time - stageup_start_time > STAGEUP_DELAY_MS) && (global.active_element >= 0 || num_on == 0))
                    {
                        // Turn next available element on if Timeout none existent or has timed out.
                        for (i = 0; i < NUM_ELEMENTS; i++)
                        {   //TODO: change this to add stage1 1/16/26
                            if (!elements[i])
                            {
                                if (timeouts[i] == 0 || current_time - timeouts[i] > STG_TIMEOUT_MS)
                                {
                                    int earliest_active_element = 0;
                                    int j;
                                    for (j = 0; j < NUM_ELEMENTS; j++) {
                                        if (((current_time - timeouts[j] > STG_TIMEOUT_MS)||timeouts[j] == 0) && (element_accumulated_time[j] < element_accumulated_time[earliest_active_element])) {
                                            earliest_active_element = j;
                                        }
                                    }

                                    global.active_element = earliest_active_element; //set to earliest active that's timed out.
                                    
                                    // Turn on the currently active element if none are on yet OR PID has reached 75% (*more heat demanded)
                                    if(pid.output >= 75.0 || num_on == 0)
                                    {
                                        element_active_time[global.active_element] = current_time;
                                        manSSR(global.active_element, 1);
                                        elements[global.active_element] = 1;
                                        stageup_start_time = current_time;
                                    }
                                    break;
                                }   
                            }
                        }
                    }
                }
                else
                {
                    stageup_count = 0;
                    stageup_start_time = 0;
                    global.active_element = -1;             
                }

                // Check if stagedown is required
                if (pid.output <= 50.0 && num_on > 0 && pid.output > 0.0)
                {
                    //Check if stagedown has already started
                    if (stagedown_count == 0)
                    {
                        stagedown_start_time = current_time;
                        stagedown_count++; // add this line
                    }
                    // Check if stagedown delay has elapsed
                    if (current_time - stagedown_start_time > STAGEDOWN_DELAY_MS)
                    {
                        // Find next element to turn off, i.e. last element that is on.
                        for (i = NUM_ELEMENTS-1; i >= 0; i--)
                        {
                            if (elements[i])
                            {
                                // Turn off first available active element if all available elements are on OR if PID drops below 50% (*less heat demanded)
                                if(pid.output <= 25.0 || num_on == NUM_ELEMENTS)
                                {
                                    manSSR(i, 0);
                                    elements[i] = 0;
                                    timeouts[i] = current_time;
                                    //element_active_time[i] = current_time;
                                    stagedown_start_time = current_time;
                                    stagedown_count++;
                                }
                                break;
                            }
                        }
                    }
                }
                else
                {   // turn stages off
                    stagedown_count = 0;
                    stagedown_start_time = 0;
                    for (i = 0; i < NUM_ELEMENTS; i++)
                    {
                        if (!elements[i]) // If the element is off/has been off, check if timeout expired
                        {
                            manSSR(i, 0);
                            elements[i] = 0;
                            if (current_time - timeouts[i] > STG_TIMEOUT_MS) // Check if element has timed out
                            {
                                timeouts[i] = 0;
                            }
                        }
                    }
                }  
            }
            else //heat call not active, error popped up, purge not done, etc. 
            {    //turn off stages, except timeouts.
                stageup_count = 0;
                stageup_start_time = 0;
                global.active_element = -1;  
                stagedown_count = 0;
                stagedown_start_time = 0;
                for (i = 0; i < NUM_ELEMENTS; i++)
                {
                    // Force all elements off, check if timeout expired
                    if (elements[i]) // If the element is still on, turn off
                    {
                        manSSR(i, 0);
                        elements[i] = 0;
                        timeouts[i] = current_time;
                        //element_active_time[i] = current_time;
                    }
                    if (current_time - timeouts[i] > STG_TIMEOUT_MS) // Check if element has timed out
                    {
                        timeouts[i] = 0;
                    }
                }
            }
            
            if(pid.output == 0.0 && global.pwm_on == false)
            {
                global.pump1prepurgedone = 0;
                global.pump2prepurgedone = 0;
            }
        } // end of if not E heat
    }
}