/***********************************************************************
 * File:   PIcalc.c
 * Author: Jhulett
 *
 * Created on 17 Jan, 2026
 * 
 * PI stuff
 ***********************************************************************/

#include "PIcalc.h"
#include "../Application/Global.h"

extern GlobalStatus status;
extern GlobalConfig config;

static float kp = 7.0;
static float ki = 0.0001;
static float deadband = 0.5;
static float Ts = 1.0;
static float iterm;

static uint8_t round_to_nearest_10_percent(float yyz);

uint8_t stop;

extern GlobalControl global;

/**
*  PIcalc  Calculate PI output
*/
uint8_t PIcalc(void)
{    
    volatile double pi_error;
    volatile float Pi_output;

    // calc error - subtract current boiler output temp from desired temp
    pi_error = (float)config.temps[ZONE1].zoneSetPointTemp - status.supplyTemp;
    
    if(fabs(pi_error) < deadband)  // make sure error is not negative
        pi_error = 0.0f;
    
    iterm += ki * pi_error * Ts;
    Pi_output = pi_error + iterm;
    Pi_output = (kp * pi_error) + iterm;
    
    if(Pi_output < 0.0f)
        Pi_output = 0.0f;
    
    if(Pi_output > 100.0f)
        Pi_output = 100.0f;
    
   uint8_t output = (uint8_t)(Pi_output + 0.5f); // rounded
    
    // Clamp incoming PID output to 0..100 just in case
    if(output < 0.0f) 
    {   
        output = 0.0f;
        global.pwm_on = INACTIVE; // we are not using PWM
    }
    if(output > 100.0f) 
    {   
        output = 100.0f;
        global.pwm_on = INACTIVE; // we are not using PWM
    }
    
//    if((output > 0.0f)||(output < 100))
//        global.pwm_on = ACTIVE;   // output is currently using PWM
    
    // One-pole IIR: y[k] = y[k-1] + alpha*(u[k] - y[k-1])
    //duty_smooth += alpha * (pid_output - duty_smooth);
    
    // Snap and convert to 0..10 seconds ON
    uint8_t percent10  = round_to_nearest_10_percent(Pi_output);
    printf("On Time = %u\r\n", percent10);
    stop = 4;  // delete after testing
//    if((percent10 >= 0)&&(percent10 < 10))
//        global.pwm_on = ACTIVE;   // output is currently using PWM
    
    return percent10;
}

/**
 * @file round to nearest 10%
 * @param yyz
 * @return 
 */
static uint8_t round_to_nearest_10_percent(float yyz)
{
    // Clamp
    if (yyz < 0.0f)   return 0;
    if (yyz > 100.0f) return 100;

    // Nearest 10: add 5 then truncate, then snap to multiple of 10
    int v = (int)(yyz + 5.0f);
    v = (v / 10) * 10;

    // Safety clamp
    if (v < 0)   v = 0;
    if (v > 100) v = 100;

//    return (uint8_t)v; // {0,10,...,100}
    return (uint8_t)(v / 10); // {0..10}
}
