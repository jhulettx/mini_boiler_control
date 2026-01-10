/***********************************************************************
 * File:   States.c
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
static void updateSysErrors(void);
static void status_led(void);
static void pumpPrePurge(void);
static void pumpPostPurge(void);
static void pumpExercise(void);
static void modulatedTimeComplete(void);
static void StartLEDSequence(void);
static void updateGasBoiler(bool gasEnabled);
static void SwapPWMStage ();
void updateStagePWMDuties(float pid_output);


//*********************************************************************************
// Application related definitions
//*********************************************************************************
#define SWITCH_DEBOUNCE_TIME_MS      10

//*********************************************************************************
// Global Variables
//*********************************************************************************

static uint16_t stg1_duty = STG1_DUTYCYCLE;
static uint16_t stg2_duty = STG2_DUTYCYCLE;
static uint32_t pwmsecondcounter = 0;
static uint32_t pump1PreCounter = 0;
static uint32_t pump2PreCounter = 0;
static uint32_t pump1PostCounter = 0;
static uint32_t pump2PostCounter = 0;
static uint16_t debounceDualCounter = SWITCH_DEBOUNCE_TIME_MS;

static uint8_t stageup_count = 0;
static uint8_t elements[NUM_ELEMENTS] = {0};
static int last_element_on = -1;
static uint32_t element_active_time[NUM_ELEMENTS] = {0};
static uint32_t element_accumulated_time[NUM_ELEMENTS] = {0};
static uint32_t earliest_active_element_time = 0;
static uint32_t stageup_start_time = 0;
static uint8_t stagedown_count = 0;
static uint32_t stagedown_start_time = 0;
static uint32_t timeouts[NUM_ELEMENTS] = {0};

static uint32_t powerled_toggle_count = 0;
static uint32_t powerled_toggle_time = 0;

static unsigned long int  mLastSwapTimeMs = 0;
static uint32_t Start_time[2]={0};

typedef enum {
    STG1_PWM_STG2_STAGE, STG2_PWM_STG1_STAGE
} SwapState_t;

static SwapState_t mLastSwapState = STG1_PWM_STG2_STAGE;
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
*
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
                ssr.element[i].elementenabled = 1;
                ssr.element[i].elementCtrlType = _STAGE; //Mechanical type
                ssr.element[i].stageupdelaycounter = STAGEUP_DELAY_MS;
                ssr.element[i].stagedowndelaycounter = STAGEDOWN_DELAY_MS;
                global.boilerModelSelected = EMB_R;
                break;
            case EMB_M:
                ppsMapping(STG1, _OUTPUT, _PWM); //_PWM   
                ppsMapping(STG2, _OUTPUT, _PWM); //_PWM
                ssr.element[i].elementenabled = 1;
                ssr.element[i].elementCtrlType = _PWM; //SSR type
                global.boilerModelSelected = EMB_M;
                break;
            default:
                ppsMapping(STG1, _OUTPUT, _STAGE); //_STAGE
                ppsMapping(STG2, _OUTPUT, _STAGE); //_STAGE 
                ssr.element[i].elementenabled = 1;
                ssr.element[i].elementCtrlType = _STAGE; //Mechanical type
                ssr.element[i].stageupdelaycounter = STAGEUP_DELAY_MS;
                ssr.element[i].stagedowndelaycounter = STAGEDOWN_DELAY_MS;
                global.boilerModelSelected = EMB_R;
                break;
        }   
    }
}


static void SwapPWMStage( SwapState_t swapState )
{   
    switch ( swapState )
    {
        case STG1_PWM_STG2_STAGE:
            ppsMapping(STG1, _OUTPUT, _PWM); //_PWM  
            ppsMapping(STG2, _OUTPUT, _STAGE); //_PWM

            ssr.element[0].elementenabled = 1;
            ssr.element[0].elementCtrlType = _PWM; //SSR type

            ssr.element[1].elementenabled = 1;
            ssr.element[1].elementCtrlType = _STAGE; //SSR type
            
            break;
        case STG2_PWM_STG1_STAGE:
            ppsMapping(STG1, _OUTPUT, _STAGE); //_PWM 
            ppsMapping(STG2, _OUTPUT, _PWM); //_PWM  

            ssr.element[0].elementenabled = 1;
            ssr.element[0].elementCtrlType = _STAGE; //SSR type

            ssr.element[1].elementenabled = 1;
            ssr.element[1].elementCtrlType = _PWM; //SSR type
            
            break;
    }
    
    mLastSwapTimeMs = c_millis();
    global.boilerModelSelected = EMB_M;
}

//! Timebase swap, use SwapPWMStage().
static void SwapManager()
{
    mLastSwapState = (STG2_PWM_STG1_STAGE == mLastSwapState) ? STG1_PWM_STG2_STAGE : STG2_PWM_STG1_STAGE;
    SwapPWMStage( mLastSwapState );    
}
/*********************************************************************
* Function: void updateStagePWMDuties(float pid_output)
*
* Overview: Update the duty cycle
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
void updateStagePWMDuties(float pid_output)
{
    // Low-pass filter on the duty command ---
    // Choose a time constant tau and a sample time Ts (PID Writes here every 16ms).
    // alpha = Ts / (tau_s + Ts);
    static float duty_smooth = 0.0f;
    const float Ts = 0.016f;       // 16ms typical
    const float tau_s = 1.0f;      // 0.5s smoothing; increase for slower response
    const float alpha = Ts / (tau_s + Ts);
    
    // Clamp incoming PID output to 0..100 just in case
    if (pid_output < 0.0f) pid_output = 0.0f;
    if (pid_output > 100.0f) pid_output = 100.0f;
    
    // One-pole IIR: y[k] = y[k-1] + alpha*(u[k] - y[k-1])
    duty_smooth += alpha * (pid_output - duty_smooth);
    
    // --- Convert filtered % into 16-bit duty cycle ---
    uint16_t duty = (uint16_t)((duty_smooth * 65535.0f) / 100.0f);
 //   uint16_t duty = (((uint32_t)(pid_output)) * 65535U) / 100U;

    for (int i = 0; i < 2; i++)
    {
        if (ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
        {
            if (i == 0)
            {
                stg1_duty = duty;
                STG_SetPWMDutyToElement0(stg1_duty);  
            }
            else
            {
                stg2_duty = duty;
                STG_SetPWMDutyToElement1(stg2_duty);  
            }
        }
    }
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
*
********************************************************************/
void controlInitialize(void)
{
    //global.boilerModel = EMB_R;
    //global.ismccp8Enabled = true;
    initializeElementTypes();
    
    global.isstageupcomplete = false;
    global.pwm_delayelapsed = false;
    global.ledrestartcomplete = false;
    global.statusledtoggle = false;
    global.ledToggleCounter = 0;
    global.milliseconds = 0;
    global.active_element = -1;
    //global.ismccp8Enabled = true;
    global.inTestMode = false; //disables test mode after reset 
    pyuart.msgRdyFlag = 0;
    
    STGS_Off();
    
    //Turn on a timer, so to generate periodic interrupts.
    TIMER_SetConfiguration(TIMER_CONFIGURATION_1MS);
    
    //Register callback functions, so it gets called periodically
    //when the timer interrupts occur (in this case at 1:1 rate, so StageElements()
    //executes once per 1ms).
    TIMER_RequestTick(&StageElements, 1);
    //TIMER_RequestTick(&estimate_gpm, 1);
    TIMER_RequestTick(&updateSysErrors, 1);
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
*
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
*
********************************************************************/

void controlTasks(void)
{     static bool swapManagerCalled = false;
      static uint32_t  lastPIDTime=0;
      uint32_t CurrentTime=c_millis();
          
    if(global.inTestMode == false)
    {   const float TEMP_DIFF_WITHIN_2_DEGREES = 2.0;
        if(!pin.eheat) //E Heat not active, normal control
        {
            updateThermistors(); 
            updateGasBoiler(global.gasboilerenabled);
            pid.setpoint = updateSystemSetpoint();
            updateWarmWeather();
            
            pid.input = status.supplyTemp;
            if(global.SupplySensorOk == true)
            {   
                if((CurrentTime-lastPIDTime)>=16)
                {
                    PIDCompute(&pid);     
                    lastPIDTime=CurrentTime;
                }    
            }
            else
            {
                pid.output = 00.0;
            }

           updateStagePWMDuties(pid.output);

            if((!pin.dualfuel) && (pin.w1_stat || pin.w2_stat) && (pin.autohighlimit == INACTIVE && pin.manhighlimit == INACTIVE) 
                    && (pin.lmcsw == ACTIVE) && (global.pump1prepurgedone|| global.pump2prepurgedone) && (status.warmwxactivated == OFF))
            {    
                if(global.boilerModel == EMB_M)
                {
                   
                    if  ( false == swapManagerCalled )
                    { 
                        SwapManager();
                        Start_time[0]=0;
                        Start_time[1]=0;
                        swapManagerCalled = true;
                    }
                for(int i = 0; i < 2; i++)
                {
                    if(ssr.element[i].elementenabled)
                    {
                        if(ssr.element[i].elementCtrlType == _PWM)
                        {
                           STGS_On(); 
                            //DEBUG_PRINT("MCCP status: STG1=%d, STG2=%d\n",global.ismccp8Enabled,global.ismccp7Enabled);
                             
                            //printf("MCCP status: STG1=%d, STG2=%d\n",global.ismccp8Enabled,global.ismccp7Enabled");
                        }
                        else if(ssr.element[i].elementCtrlType == _STAGE)
                        {   
                           if((pid.setpoint-status.supplyTemp)>TEMP_DIFF_WITHIN_2_DEGREES)
                            {    
                                if(Start_time[i]==0)
                                { 
                                    Start_time[i]=c_millis();
                                }
                                if((c_millis()-Start_time[i])>=10000)
                                {
                                    manSSR(i, 1);         
                                    ssr.element[i].isstaging = 1;
                                 // Start_time=0;
                                }
                                else
                                {
                                    manSSR(i, 0);         
                                    ssr.element[i].isstaging = 0;
                                }
                            }
                            else
                            {
                                Start_time[i]=0;
                                manSSR(i, 0);         
                                ssr.element[i].isstaging = 0;
                            }
                            if((pid.output)<=0.0)
                            {
                                for(int i = 0; i < 2; i++)
                                {
                                    if(ssr.element[i].elementCtrlType == _STAGE)
                                    {
                                         //TO DO
                                    }
                                }
                            }
                        }
                    }
                }
                }
            }
            else
            {   // STGS_Off();
                for(int i = 0; i < 2; i++)
                {
                     if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
                    {
                        STGS_Off();
                    }
                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _STAGE)
                    {
                        manSSR(i, 0);        
                        ssr.element[i].isstaging = 0;
                    }
                }
                 
                swapManagerCalled = false;
            } 
        }
        else
        {  // E jumper is in place active
            updateThermistors();
            
            config.temps[ZONE1].zoneSetPointTemp = 180.0;
            config.temps[ZONE2].zoneSetPointTemp = 180.0;

            if(pin.autohighlimit == INACTIVE && pin.manhighlimit == INACTIVE && pin.lmcsw == ACTIVE)
            {        
                ZONEPUMP_IsCommanded(ZONE1, ACTIVE);
                ZONEPUMP_IsCommanded(ZONE2, ACTIVE);
                if(status.supplyTemp>=pid.setpoint)
                {
                    pid.output=0.0;
                    updateStagePWMDuties(pid.output);
                    for(int i=0;i<2;i++)
                    {
                         if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
                         {
                             STGS_Off();
                         }
                         if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _STAGE) 
                         {
                             manSSR(i, 0);         
                             ssr.element[i].isstaging = 0; 
                         }
                        
                    }
                }
                else
                {
                pid.output = 100.0;
                updateStagePWMDuties(pid.output);
                //STGS_On(); 

                int i;
                for(i = 0; i < 2; i++)
                {    
                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
                    {
                        STGS_On();
                    }
                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _STAGE)
                    {   
                        if((pid.setpoint-status.supplyTemp)>TEMP_DIFF_WITHIN_2_DEGREES)
                            {    if(Start_time[i]==0)
                                { 
                                    Start_time[i]=c_millis();
                                }
                                if((c_millis()- Start_time[i])>=10000)
                                {
                                  manSSR(i, 1);         
                                  ssr.element[i].isstaging = 1;
                                  //Start_time=0;
                                }
                                else
                                {
                                    manSSR(i, 0);         
                                  ssr.element[i].isstaging = 0;
                                }
                            }
                            else
                            {
                                Start_time[i]=0;
                                manSSR(i, 0);         
                                ssr.element[i].isstaging = 0;
                            }
                            if((pid.output)<=0.0)
                            {
                                for(int i = 0; i < 2; i++)
                                {
                                    if(ssr.element[i].elementCtrlType == _STAGE)
                                    {
                                         // TO DO
                                    }
                                }
                            }
                    }
                }
                }
            }
            if(pin.autohighlimit == ACTIVE || pin.manhighlimit == ACTIVE || pin.lmcsw == INACTIVE)
            {
                pid.output = 0.0;
                updateStagePWMDuties(pid.output);
                //STGS_Off(); 

                int i;
                for(i = 0; i < 2; i++)
                {
                     if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _PWM)
                    {
                        STGS_Off();
                    }
                    if(ssr.element[i].elementenabled && ssr.element[i].elementCtrlType == _STAGE)
                    {
                        manSSR(i, 0);
                        ssr.element[i].isstaging = 0;
                    }
                }
            }
        }  
    }
    else
    {
        updateThermistors(); //continually update thermistor readings if in test mode
    }
}

/*********************************************************************
* Function: void millis_isr(void)
*
* Overview: TMR3 interrupt service routine (1s) refresh
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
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
 * @brief GPM Estimation. *Not accurate unless power (heat) to elements applied
 * Obsoleting due to inaccuracies. Maintaining commented code for possible future use
 */
//static void estimate_gpm(void)
//{
//    int power = getBoilerPower(model.modelName);
//    int modelType = getModelType(model.modelName);
//    switch(modelType)
//    {
//        case EMB_R:
//            status.estBTU = ((outputs.stg1 + outputs.stg2)/2)* ((float)power * 1000.0);
//            break;
//        case EMB_M:
//            if(outputs.pump1 || outputs.pump2)
//            {
//                if((pin.w1_stat || pin.w2_stat) && (pid.output > 0.0)) //pump on and element heating
//                {
//                    status.estBTU = (pid.output/100.0) * ((float)power * 1000.0);
//                }
//                else
//                {
//                    status.estBTU = status.estBTU; //last known estBTU production
//                }
//            }
//            else
//            {
//                status.estBTU = 0;
//            }
//            break;
//        default: 
//            break;
//    }
//    
//    float deltaT = status.supplyTemp - status.returnTemp;
//    
//    status.estGPM = status.estBTU / (deltaT * 500);
//}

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
static void updateSysErrors(void)
{
 /* Obsoleting due to EC removal. Maintaining commented code for possible future use */
//   checkAutoLockout();
//   checkLowTemperature();
//   checkHighTemperature();
//   checkHeatFailure();
}

/*********************************************************************
* Function: static void updateGasBoiler(bool gasEnabled)
*
* Overview: This callback function gets called periodically (1/1000ms) in control tasks
*           function.  This function is used to update when the gas boiler should be active based on
*           the switched inputs (power load active/inactive, timed out heat call)
*   
* PreCondition: None
*
* Input:  updateGasBoiler(bool gasEnabled)
*
* Output: None
*
********************************************************************/
static void updateGasBoiler(bool gasEnabled)
{
    if(global.inTestMode == false)
    {
        if(!pin.dualfuel) //not manually commanded to be in gas mode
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
        else //manually commanded to be in gas mode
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
*
********************************************************************/
void adc_isr(void)
{    
    ADC1_SoftwareTriggerDisable(); 
}

#define NUM_SAMPLES 10

float rollingAverage(float newValue, float* samples, uint8_t* index) {
    float sum = 0.0;
    samples[*index] = newValue;
    *index = (*index + 1) % NUM_SAMPLES;
    
    for (int i = 0; i < NUM_SAMPLES; i++) {
        sum += samples[i];
    }

    return sum / NUM_SAMPLES;
}


/*********************************************************************
* Function: static void updateThermistors(void)
*
* Overview: Reads the value of the Thermistors to update the PID Control Loop.
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
//void updateThermistors(void)
//{
//    if(ADC1_IsConversionComplete(Inlet_Temp))
//    {
//        status.returnTemp = (updateThermistorValues(Inlet_Temp));
//        status.supplyTemp = (updateThermistorValues(Outlet_Temp));
//        status.outsideTemp = (updateThermistorValues(Outside_Temp));
//        status.internalTemp = (estimateInternalTemperature(Outlet_Temp, Inlet_Temp));
//    } 
//
//
//      
//    static time_t lastSentTime = 0;
//    time_t currentTime = c_millis() / 100;  // Assuming c_millis() returns time in milliseconds
//
//    // Reset count if it's a new day
//    if (currentTime > lastSentTime)
//    {
//        DEBUG_PRINT("RT = %.1f ?F, %d ", status.returnTemp, ADC1_ConversionResultGet(Inlet_Temp));
//        DEBUG_PRINT("ST = %.1f ?F, %d ", status.supplyTemp, ADC1_ConversionResultGet(Outlet_Temp));
//        DEBUG_PRINT("OT = %.1f ?F, %d \r\n", status.outsideTemp, ADC1_ConversionResultGet(Outside_Temp));
////        DEBUG_PRINT("1ST = %.1f ?F ", config.temps[ZONE1].zoneSetPointTemp);
////        DEBUG_PRINT("2ST = %.1f ?F ", config.temps[ZONE2].zoneSetPointTemp);
////        DEBUG_PRINT("SP = %.2f ?F ", pid.setpoint);
////        DEBUG_PRINT("PID = %.2f% \r\n", pid.output);
//        lastSentTime = currentTime;   
//    }
//}  

void updateThermistors(void) {
    static float inletTempSamples[NUM_SAMPLES] = {0};
    static float outletTempSamples[NUM_SAMPLES] = {0};
    static float outsideTempSamples[NUM_SAMPLES] = {0};
    
    static uint8_t inletTempIndex = 0;
    static uint8_t outletTempIndex = 0;
    static uint8_t outsideTempIndex = 0;

    if (ADC1_IsConversionComplete(Inlet_Temp)) {
        float inletTemp = updateThermistorValues(Inlet_Temp);
        float outletTemp = updateThermistorValues(Outlet_Temp);
        float outsideTemp = updateThermistorValues(Outside_Temp);
        
        status.returnTemp = rollingAverage(inletTemp, inletTempSamples, &inletTempIndex);
        status.supplyTemp = rollingAverage(outletTemp, outletTempSamples, &outletTempIndex);
        status.outsideTemp = rollingAverage(outsideTemp, outsideTempSamples, &outsideTempIndex);
        status.internalTemp = estimateInternalTemperature(Outlet_Temp, Inlet_Temp);
    } 

    static time_t lastSentTime = 0;
    time_t currentTime = c_millis() / 100;  // Assuming c_millis() returns time in milliseconds

    // Reset count if it's a new day
    if (currentTime > lastSentTime) {
        DEBUG_PRINT("RT = %.1f ?F, %d ", status.returnTemp, ADC1_ConversionResultGet(Inlet_Temp));
        DEBUG_PRINT("ST = %.1f ?F, %d ", status.supplyTemp, ADC1_ConversionResultGet(Outlet_Temp));
        DEBUG_PRINT("OT = %.1f ?F, %d \r\n", status.outsideTemp, ADC1_ConversionResultGet(Outside_Temp));
        DEBUG_PRINT("1ST = %.1f ?F ", config.temps[ZONE1].zoneSetPointTemp);
        DEBUG_PRINT("2ST = %.1f ?F ", config.temps[ZONE2].zoneSetPointTemp);
        DEBUG_PRINT("SP = %.2f ?F ", pid.setpoint);
        DEBUG_PRINT("PID = %.2f% \r\n", pid.output);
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
*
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
*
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
* Overview: This callback function gets called periodically (1/1ms) by the timer interrupt event
*           handler.  This function is used determine if the pumps have been activated within the past 24 hours.
*           If they haven't the system will 'bump' the pumps for 10 seconds.
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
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
*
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
********************************************************************/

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
 *          for 10 seconds.
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
static void modulatedTimeComplete(void)
{
    if(global.boilerModel == EMB_M)
    {
        if(pid.output >= 100.0 && global.pwm_on && !global.pwm_delayelapsed)
        {
            pwmsecondcounter++;
            if(pwmsecondcounter >= PWM_FULL_DELAY_TIME_MS)
            {
                pwmsecondcounter = 0;
                global.pwm_delayelapsed = true;
            }
        }
        if(pid.output < 100.0 || !global.pwm_on)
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
    else
    {
        
    }

}

/*********************************************************************
* Function: static void StageElements(void)
*
* Overview: This callback function gets called periodically (1/1000ms) by the timer interrupt event
*           handler.  This function is used to periodically sample the PWM output and implements
*           a staging algorithm to add/remove non-ssr element stages without creating transient spike 
*           loading on the building power.
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
static void StageElements(void)
{
    if(global.inTestMode == false)
    {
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
                {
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
                        {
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
                        //num_on++;
                        // Turn next available element on if Timeout not existent or has timed out.
                        for (i = 0; i < NUM_ELEMENTS; i++)
                        {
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
                                    
                                    //global.active_element = i;
                                    // Turn on the currently active element if none are on yet OR PID has reached 75% (*more heat demanded)
                                    if(pid.output >= 75.0 || num_on == 0)
                                    {
                                        element_active_time[global.active_element] = current_time;
                                        //earliest_active_element_time = current_time;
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
                {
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
            else //heat call not active, error popped up, purge not done, etc. Reset staging state, except timeouts.
            {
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

        }
    }
}