/* 
 * File:   Temperature.h
 * Author: loganbenda
 *
 * Created on April 13, 2021, 9:35 PM
 */

#ifndef TEMPERATURE_H
#define	TEMPERATURE_H

#ifdef	__cplusplus
extern "C" {
#endif

//*********************************************************************************
// Headers
//*********************************************************************************
#include "../mcc_generated_files/adc1.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../Application/Control.h"

#include "Timer_1ms.h"
#include "PID.h"
#include "../QC/UartPython.h"
    
extern pinInputs_st pin;
extern GlobalControl global;
extern GlobalConfig config;
extern PIDControl pid;
    
//Special Data Type for Storing / Loading Floats
typedef union {
    float value;
    uint32_t hexCode;
} float_hex;

//Default Temperature Unit for Printing
#define DEFAULT_TEMP_UNIT 'F'
    
/** Calculate the temperature in °C to °F
 * 
 *  @param   Temperature in °C
 *  @return  Temperature in °F
 */
float convertCelsiusToFahrenheit(float c);

/** Calculate the temperature in °F to °C
 * 
 *  @param   Temperature in °F
 *  @return  Temperature in °C
 */
float convertFahrenheitToCelsius(float f);

/** Calculate the temperature in °C from ADC (analogRead) value (best accuracy).
 *
 *  This conversion should generate reasonably accurate results over the entire range of 
 *  the thermistor, it implements the common 'Beta' approximation for a thermistor
 *  having Beta of 3950, and nominal values of 10000? at 25°C
 *
 *  @param   The result of an ADC conversion (analogRead) in the range 0 to 1023
 *  @return  Temperature in °C
 */
float  convertAnalogToTemperature(unsigned int analogReadValue);    

/** Calculate the temperature in °F from ADC (analogRead) value of 0-10v input.
 *
 *
 *  @param   The result of an ADC conversion (voltage analogRead) in the range 0 to 1023
 *  @return  Temperature in °C
 */

float  convertVoltageToTemperature(unsigned int analogReadValue);


/** Approximate the temperature in °C from ADC (analogRead) value, using floating-point math.
 *
 *  This approximation uses floating point math, but much less complex so may be useful for 
 *  improved performance, reducing program memory consumption, and reducing runtime memory
 *  usage.
 *
 *  This conversion has the following caveats...
 *    Suitable Range              : 10°C to 140°C 
 *    Average Error (Within Range): +/- 12.096 °C°C
 *    Maximum Error (Within Range): 30.597 °C°C
 *
 *  This approximation implements a linear regression of the Beta approximation 
 *  for a thermistor having Beta of 3950, and nominal values of 10000? at 
 *  25°C calculated for temperatures across the range above.
 *
 * @param   The result of an ADC conversion (analogRead) in the range 0 to 1023
 * @return  Temperature in °C (+/- 30.597 °C)
 */

float  approximateTemperatureFloat(unsigned int analogReadValue);


/** Approximate the temperature in °C from ADC (analogRead) value, using integer math.
 *
 *  This approximation uses only integer math, so has a subsequent resolution of
 *  of only 1°C, but for very small micro controllers this is useful as floating point
 *  math eats your program memory.
 *
 *  This conversion has the following caveats...
 *    Suitable Range              : 10°C to 140°C 
 *    Average Error (Within Range): +/- 12.059 °C°C
 *    Maximum Error (Within Range): 31.000 °C°C
 *
 *  This approximation implements a linear regression of the Beta approximation 
 *  for a thermistor having Beta of 3950, and nominal values of 10000? at 
 *  25°C calculated for temperatures across the range above.
 *
 * @param   The result of an ADC conversion (analogRead) in the range 0 to 1023
 * @return  Temperature in °C (+/- 31.000 °C)
 */

int approximateTemperatureInt(unsigned int analogReadValue);

/** Update the temperature in °C from ADC Channel(s).
 *
 *  This function gets the conversion result of the ADC and 
 *  calls the convertAnalogToTemperature(unsigned int analogReadValue)
 *  function. 
 *
 * @param   The ADC channel that is being read from
 * @return  Temperature in °C
 * 
 * @Example
 * 
 * <code>
 *     TempMsg.inletTemp = updateThermistorValues(channel_AN0_InletTemp);
 * </code>
 */

float updateThermistorValues(ADC1_CHANNEL channel);

/** Update the temperature in °F from ADC 0-10v Channel.
 *
 *  This function gets the conversion result of the ADC and 
 *  calls the convertVoltageToTemperature(unsigned int analogReadValue)
 *  function. 
 *
 * @param   The ADC channel that is being read from
 * @return  Temperature in °F
 * 
 * @Example
 * 
 * <code>
 *     TempMsg.targetTemp = (updateTempSetpointFromVoltage(channel_AN4_0_10v) + pid.targetoffset);
 * </code>
 */

float updateTempSetpointFromVoltage(ADC1_CHANNEL channel);


//Call this function to print the temp results to the Bluetooth UART Interface
void tempMonitor_printResults(void);


/**
 * @brief estimate board temperature based on supply and return temps
 *
 * @param[in] The ADC channel(s) that is being read from
 * @returns Averaged Temperature in deg F
 */
float estimateInternalTemperature(ADC1_CHANNEL supply, ADC1_CHANNEL rtn);

/**
 * @brief update System Setpoint based on what zone is active and outdoor reset
 *
 * @param[in] None
 * @returns Setpoint Temperature in deg F
 */
float updateSystemSetpoint(void);

#ifdef	__cplusplus
}
#endif

#endif	/* TEMPERATURE_H */

