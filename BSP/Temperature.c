/* 
 * File:   Temperature.h
 * Author: loganbenda
 *
 * Created on April 13, 2021, 9:35 PM
 */

/**
  Section: Included Files
 */
#include "Temperature.h"

//If set to 'F', results will be printed in Fahrenheit
//Threshold inputs will be considered as numbers in Fahrenheit
//static char tempUnit = DEFAULT_TEMP_UNIT;

// ADC Value to Temperature for NTC Thermistor.
//						
// Thermistor characteristics:
//   Nominal Resistance 10000 at 25°C
//   Beta Value 3950
//
// Usage Examples:
//   float bestAccuracyTemperature    = convertAnalogToTemperature(analogRead(analogPin));
//   float lesserAccuracyTemperature  = approximateTemperatureFloat(analogRead(analogPin));
//   int   lowestAccuracyTemperature  = approximateTemperatureInt(analogRead(analogPin));
//
// Better accuracy = more resource (memory, flash) demands, the approximation methods 
// will only produce reasonable results in the range 10-140°C
//
//
// Thermistor Wiring:
//   Vcc -> [10000 Ohm Resistor] -> Thermistor -> Gnd
//                             |
//                             \-> analogPin
//
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/** Calculate the temperature in °C to °F
 * 
 *  @param   Temperature in °C
 *  @return  Temperature in °F
 */
float convertCelsiusToFahrenheit(float c)
{
    return ((c * 9.0 / 5.0) + 32.0);
}

/** Calculate the temperature in °F to °C
 * 
 *  @param   Temperature in °F
 *  @return  Temperature in °C
 */
float convertFahrenheitToCelsius(float f)
{
    return ((f - 32.0) * 5.0 / 9.0);
}

/** Calculate the temperature in °C from ADC (analogRead) value (best accuracy).
 *
 *  This conversion should generate reasonably accurate results over the entire range of 
 *  the thermistor, it implements the common 'Beta' approximation for a thermistor
 *  having Beta of 3950, and nominal values of 10000? at 25°C
 *
 *  @param   The result of an ADC conversion (analogRead) in the range 0 to 1023
 *  @return  Temperature in °C
 */

//float  convertAnalogToTemperature(unsigned int analogReadValue)
//{
//  // If analogReadValue is 1023, we would otherwise cause a Divide-By-Zero,
//  // Treat as crazy out-of-range temperature.
//  if(analogReadValue == 1023) return 1000.0; 
//                                               
//  return (1/((log(((10000.0 * analogReadValue) / (1023.0 - analogReadValue))/10000.0)/3950.0) + (1 / (273.15 + 25.000)))) - 273.15;
//}

float  convertAnalogToTemperature(unsigned int analogReadValue)
{
  // If analogReadValue is 0, we would otherwise cause a Divide-By-Zero,
  // Treat as crazy out-of-range temperature.
  if(analogReadValue == 0) return -1000.0;
  return (1/((log(((10000.0 * (1023.0 - analogReadValue)) / analogReadValue)/10000.0)/3950.0) + (1 / (273.15 + 25.000)))) - 273.15;
}

/** Calculate the temperature in °F from ADC (analogRead) value of 0-10v input.
 *
 *
 *  @param   The result of an ADC conversion (voltage analogRead) in the range 0 to 1023
 *  @return  Temperature in °C
 */

float  convertVoltageToTemperature(unsigned int analogReadValue)
{
  // If analogReadValue is 1023, we would otherwise cause a Divide-By-Zero,
  // Treat as crazy out-of-range temperature.
  // Voltage divider on voltage follower op-amp is Vin --- 10k --- (to op-amp) --- 3.3k --- GND.
  
  // Voltage per ADC count = 3.3v/1023 = 0.0032258065, i.e. 2.481203008 at 10.0 v in (769 ADC count)
  if(analogReadValue >= 769) return 190.0; 
                                               
  return (((140.0/769)*analogReadValue)+50);
}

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

float  approximateTemperatureFloat(unsigned int analogReadValue)
{
  return -0.183459449709341*analogReadValue+113.989674138723;
}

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

int approximateTemperatureInt(unsigned int analogReadValue)
{
  return ((((((long)analogReadValue*31) / -169)) + 114)) - 1;
}

/** Update the temperature in °C from ADC Channel(s).
 *
 *  This function gets the conversion result of the ADC and 
 *  calls the convertAnalogToTemperature(unsigned int analogReadValue)
 *  function. 
 *
 * @param   The ADC channel that is being read from
 * @return  Temperature in °F
 * 
 * @Example
 * 
 * <code>
 *     TempMsg.inletTemp = updateThermistorValues(channel_AN0_InletTemp) + pid.targetoffset);
 * </code>
 */

float updateThermistorValues(ADC1_CHANNEL channel)
{
    float tempC = 0; 
    float tempF = 0; 
    tempC = convertAnalogToTemperature(ADC1_ConversionResultGet(channel));
    //printf("Converted Temp(channel %d) = %f °C\n", channel, tempC);
    tempF = convertCelsiusToFahrenheit(tempC);
    return tempF;
}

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

float updateTempSetpointFromVoltage(ADC1_CHANNEL channel)
{
    float tempF = convertVoltageToTemperature(ADC1_ConversionResultGet(channel));
    //printf("ADC Value = %d", ADC1_ConversionResultGet(channel));
    //printf("Converted Voltage Temp(channel %d) = %f °F\n", channel, tempF);
    
    return tempF;
}


void tempMonitor_printResults(void)
{
    
    //Get temp (in Celsius)
    float_hex inletTemp, outletTemp;
    
    if(ADC1_IsConversionComplete(Inlet_Temp))
    {
        inletTemp.value = (updateThermistorValues(Inlet_Temp));      
    }
    if(ADC1_IsConversionComplete(Outlet_Temp))
    {
        outletTemp.value = (updateThermistorValues(Outlet_Temp));
        
    }
    //Data to send
    //USB_sendResults(inletTemp.hexCode, outletTemp.hexCode);
    //ADC1_SoftwareTriggerDisable();
    
    //Print String
//    USB_sendBufferedString();
}

float estimateInternalTemperature(ADC1_CHANNEL supply, ADC1_CHANNEL rtn)
{
    float tempS = convertAnalogToTemperature(ADC1_ConversionResultGet(supply));
    tempS = convertCelsiusToFahrenheit(tempS);
    float tempR = convertAnalogToTemperature(ADC1_ConversionResultGet(rtn));
    tempR = convertCelsiusToFahrenheit(tempR);
    float internalTemp = ((tempS - tempR)/2) + tempR; //estimate internal temp as between Supply and Return Temps
    return internalTemp;
}

float updateSystemSetpoint(void)
{
    float setpoint;
    disableTMR1Interrupts();
  // ODR = out door reset 
    
    if(pin.hightemp) //Zone 1 is High Temp Priority, only Zone 2 can be in ODR mode
    {
        if(pin.dip4 == ACTIVE) //EMB-M2 Mode
        {
            if(pin.w2_stat == ACTIVE && pin.w1_stat == INACTIVE)
            {
                if(global.OutdoorReset) //outside temp is inside of valid range, ODR possible 
                {
                    setpoint = config.temps[ZONE2].zoneSetPointTemp;
                    setpoint = outdoorReset(setpoint, config.temps[ZONE2].outdoorResetSetting);
                }
                else
                {
                    setpoint = config.temps[ZONE2].zoneSetPointTemp;
                }
            }
            else
            {
                if(config.pumps[ZONE1].pumpHighTempTimedOut && pin.w2_stat == ACTIVE) //confirm that Zone 1 HT Priority is not timed out.
                {
                    if(global.OutdoorReset) //outside temp is inside of valid range, ODR possible 
                    {
                        setpoint = config.temps[ZONE2].zoneSetPointTemp;
                        setpoint = outdoorReset(setpoint, config.temps[ZONE2].outdoorResetSetting);
                    }
                    else
                    {
                        setpoint = config.temps[ZONE2].zoneSetPointTemp;
                    }
                }
                else
                {
                    setpoint = config.temps[ZONE1].zoneSetPointTemp;
                }
            }

        }
        else //EMB-R1 Mode
        {
            setpoint = config.temps[ZONE1].zoneSetPointTemp;
        }
    }
    else // Apply outdoor reset adjustments when pin.hightemp is not active
    {
        if(pin.dip4 == ACTIVE && pin.w2_stat == ACTIVE && pin.w1_stat == INACTIVE) //EMB-M2 Mode
        {
            if(global.OutdoorReset) //outside temp is inside of valid range, ODR possible 
            {
                setpoint = config.temps[ZONE2].zoneSetPointTemp; 
                setpoint = outdoorReset(setpoint, config.temps[ZONE2].outdoorResetSetting);
            }
            else
            {
                setpoint = config.temps[ZONE2].zoneSetPointTemp; 
            }
        }
        else //EMB-R1 Mode
        {
            if(global.OutdoorReset) //outside temp is inside of valid range, ODR possible 
            {
                setpoint = config.temps[ZONE1].zoneSetPointTemp;
                setpoint = outdoorReset(setpoint, config.temps[ZONE1].outdoorResetSetting);
            }
            else
            {
                setpoint = config.temps[ZONE1].zoneSetPointTemp;
            }
        }
    }
    enableTMR1Interrupts();
    return setpoint;
}