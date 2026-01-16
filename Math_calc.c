// test math stuff
#include "Math_calc.h"
#include <math.h>

float kp;
float ki;
float deadband;
float iterm;
float Ts;

void setup_pi(void)
{
    kp = 7.0;   // 5
    ki = 0.001; // 0.01
    Ts = 1.0;
    deadband = 0.5; // 0.4
}

uint8_t calc_pi(uint8_t setpoint, float sensor)
{    
    volatile float pi_error;
    volatile float output;

    pi_error = (float)setpoint - sensor;
    
    if(fabs(pi_error) < deadband)  // make sure error is not negative
        pi_error = 0.0f;
    
    iterm += ki * pi_error * Ts;
    output = pi_error + iterm;
    output = (kp * pi_error) + iterm;
    
    if(output < 0.0f)
        output = 0.0f;
    
    if(output > 100.0f)
        output = 100.0f;
    
    return (uint8_t)(output + 0.5f); // rounded
}