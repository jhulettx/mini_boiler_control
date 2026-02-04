/* 
 * File:   sk6812.c
 * Author: lbenda
 *
 * Created on August 5, 2022, 1:09 PM
 */

//*********************************************************************************
// Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: Library for setting SK6812 RGB LED Colors
// 
//*********************************************************************************

/*
MIT License

Copyright (c) 2020 Broadwell Consulting Inc.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

//*********************************************************************************
// Included Files
//*********************************************************************************
#include "sk6812.h"

#include <stdint.h>
#include <stdbool.h>
//#include "../mcc_generated_files/system.h"

#define WAIT_UNTIL_SPI_NOT_FULL() { while( SPI1STATLbits.SPITBF == 1 );}

#define SPI_1_BIT 0xFC00
#define SPI_0_BIT 0xE000

#define NUMBER_OF_LEDS 5
#define RESET_SIGNAL_LENGTH 80
uint16_t dmaBuffer[24 * NUMBER_OF_LEDS + RESET_SIGNAL_LENGTH];
uint16_t dmaQueuePosition = 0;

// Define a variable to hold the current fade direction
int fadeDirection = FADE_IN;
// Define a variable to hold the current brightness level
int brightnessLevel = MIN_BRIGHTNESS;
// Define a variable to hold the target color
uint32_t targetColor = 0x00FF0000; // Red color
// Define a variable to hold the last fade update time
unsigned long lastFadeUpdateTime = 0;


inline void queue1Bit(uint8_t count)
{
    uint8_t i;
    for (i = 0; i < count; ++i)
    {
        {
         dmaBuffer[dmaQueuePosition] = SPI_1_BIT;
         ++dmaQueuePosition;
        }
    }
}


inline void queue0Bit(uint8_t count)
{
    uint8_t i;
    for (i = 0; i < count; ++i)
    {
         dmaBuffer[dmaQueuePosition] = SPI_0_BIT;
         ++dmaQueuePosition;
    }
}

//Queue R, G, B values to the SPI.  For each of R, G, and B send 8 bits, MSB first
//SK6812B requires that we send G, then R, then B (not R,G,B).
//The queue1Bit / queue0Bit functions will take 1 bit of color information and
//expand that bit into multiple bits to send to the SPI which represent the waveform
//that the SK6812B requires for 

inline void QueueRGB(uint32_t RGB)
{
	uint8_t r = (uint8_t)(RGB >>16);
	uint8_t g = (uint8_t)(RGB >>8);
	uint8_t b = (uint8_t)(RGB);
	uint8_t bitmask;
	for (bitmask = 0x80; bitmask > 0; bitmask >>= 1)  // Loop through 8 bits of G
	{
		if (g & bitmask)
		{
			queue1Bit(1);
		}
		else
		{
			queue0Bit(1);
		}
	}
	for (bitmask = 0x80; bitmask > 0; bitmask >>= 1)
	{
		if (r & bitmask)
		{
			queue1Bit(1);
		}
		else
		{
			queue0Bit(1);
		}
	}
	for (bitmask = 0x80; bitmask > 0; bitmask >>= 1)
	{
		if (b & bitmask)
		{
			queue1Bit(1);
		}
		else
		{
			queue0Bit(1);
		}
	}

}

inline void SendResetSignal()
{
	uint8_t i;
	for (i = 0; i < RESET_SIGNAL_LENGTH; ++i)
	{
         dmaBuffer[dmaQueuePosition] = 0;
         ++dmaQueuePosition;
	}
}


#define NUMBER_OF_COLORS 7
uint32_t ColorTable[] = 
{
	0x00100000, // Red
	0x00001000, // Green
	0x00000035, // Blue
	0x00353535, // White
	0x00101000, // Yellow
	0x00100040, // Purple
	0x001F1400, // Orange
    0x00000000, // Off
    
//    0x00FF0000, // Red
//	0x0000FF00, // Green
//	0x000000FF, // Blue
//	0x00FFFFFF, // White
//	0x00FFFF00, // Yellow
//	0x00800080, // Purple
//	0x00FDA600, // Orange
//    0x00000000, // Off
};

void StartDMA()
{
    
    DMACONbits.DMAEN = 1;
    //DMACONbits.PRSSEL = 1;
    
    DMASRC0 = &dmaBuffer; //set source to beginning of DMA buffer
    DMADST0 = &SPI1BUFL; //set destination to SPI Buffer
    DMACNT0 = dmaQueuePosition; // set count to number of words to move out.
    
    DMACH0 = 0x49 & 0xFFFE; //Enable DMA Channel later;
    // HALFIF disabled; LOWIF disabled; HALFEN disabled; DONEIF disabled; OVRUNIF disabled; CHSEL SPI1 Transmit Interrupt; HIGHIF disabled; 
    DMAINT0= 0x2700;
    DMACH0bits.CHEN = 1; //enable channel
    DMACH0bits.CHREQ = 1; //enable transfer by software trigger
    while(DMACH0bits.CHREQ); //wait until CHREQ is cleared (i.e. data sent)
    memset(dmaQueuePosition, 0, sizeof(dmaQueuePosition));
    dmaQueuePosition = 0;    
}

void SK6812B_SetLED(uint8_t SelectedLED, uint32_t Color)
{
	int i;
	// Send out LED Data.  Out of NUMBER_OF_LEDS Leds, only one is on at a time.
	
    for (i = 0; i < NUMBER_OF_LEDS; ++i)
	{
		if (i == SelectedLED)
		{
			// This is the current LED.  Turn it on with the color stored in r,g,b
			//QueueRGB(ColorTable[Color]);
            QueueRGB(Color);
		}
		else
		{
			QueueRGB(0); // This is not the current LED.  Turn it off.
		}   
	}
    SendResetSignal();
    StartDMA();

	{
		//Busy loop for a while to slow down the sequence.  This delay is a qualatative value I played with until
		//I liked the result.
//		volatile uint32_t delay = 0;
//		for (delay = 0; delay < 50000; ++delay);
	}
    
}

// Define the non-blocking fade function
void fadeColor(uint32_t color, uint16_t duration) 
{
  // Calculate the step size for the brightness level based on the duration
  uint16_t numSteps = duration / FADE_STEP_MS;
  uint16_t stepSize = (MAX_BRIGHTNESS - MIN_BRIGHTNESS) / numSteps;
  
  // Set the initial brightness level and fade direction
//  brightnessLevel = MIN_BRIGHTNESS;
//  fadeDirection = FADE_IN;
  
  // Set the target color to the specified color
  targetColor = color;
  
  // Set the initial state to idle
  static FadeState state = FADE_IDLE;
  
  // Check the current state and take appropriate action
  switch (state) {
    case FADE_IDLE:
      // If the fade is not in progress, start the fade
      state = FADE_IN_PROGRESS;
      break;
    case FADE_IN_PROGRESS:
      // If the fade is in progress, check if it's time for a new fade update
      if (c_millis() - lastFadeUpdateTime >= FADE_STEP_MS) {
        lastFadeUpdateTime = c_millis();
        
        // Update the brightness level based on the current fade direction
        if (fadeDirection == FADE_IN) {
          brightnessLevel += stepSize;
          if (brightnessLevel >= MAX_BRIGHTNESS) {
            brightnessLevel = MAX_BRIGHTNESS;
            fadeDirection = FADE_OUT;
          }
        }
        else {
          brightnessLevel -= stepSize;
          if (brightnessLevel <= MIN_BRIGHTNESS) {
            brightnessLevel = MIN_BRIGHTNESS;
            fadeDirection = FADE_IN;
            // If the fade is complete, set the state to complete
            //state = FADE_COMPLETE;
          }
        }
        
        // Calculate the new color based on the current brightness level and target color
        uint8_t red = (targetColor >> 16) & 0xFF;
        uint8_t green = (targetColor >> 8) & 0xFF;
        uint8_t blue = targetColor & 0xFF;
        uint32_t newColor = ((uint32_t) (brightnessLevel * red / MAX_BRIGHTNESS) << 16) |
                            ((uint32_t) (brightnessLevel * green / MAX_BRIGHTNESS) << 8) |
                            ((uint32_t) (brightnessLevel * blue / MAX_BRIGHTNESS));
                            
        // Set the new color for the LED
        SK6812B_SetLED(0, newColor);
      }
      break;
    case FADE_COMPLETE:
      // If the fade is complete, do nothing
      break;
  }
}

