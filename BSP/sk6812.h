/* 
 * File:   SK6812.h
 * Author: loganbenda
 *
 * Created on February 8, 2023, 3:47 PM
 */

#ifndef SK6812_H
#define	SK6812_H

#ifdef	__cplusplus
extern "C" {
#endif
    
#include <string.h>
#include <stdio.h>
#include "../mcc_generated_files/pin_manager.h"
#include "../mcc_generated_files/system.h"
#include "../Application/Control.h"
#include <math.h>
#include <xc.h>
    
// Define the maximum brightness value
#define MAX_BRIGHTNESS 255
// Define the duration of each fade in and out step
#define FADE_STEP_MS 10
// Define the minimum brightness level before reversing the fade direction
#define MIN_BRIGHTNESS 5
// Define the fade direction constants
#define FADE_IN 1
#define FADE_OUT 0    
    
typedef enum
{
    LED_COLOR_NONE,  /*!< None type */
    RED,             /*!< LED = RED */
    GREEN,           /*!< LED = GREEN */
    BLUE,            /*!< LED = BLUE */
    WHITE,           /*!< LED = WHITE */
    YELLOW,          /*!< LED = YELLOW */
    PURPLE,          /*!< LED = PURPLE */
    ORANGE,          /*!< LED = ORANGE */
    BLACK,           /*!< LED = BLACK */
    FLASHRED,        /*!< LED = FLASHRED */
    FLASHBLUE,       /*!< LED = FLASHBLUE */
    FLASHYELLOW,     /*!< LED = FLASHYELLOW */
    GREENWHITE,      /*!< LED = GREENWHITE */
    GREENBLUE,       /*!< LED = GREENBLUE */
    FLASHGREEN,      /*!< LED = FLASHGREEN */
    FADEGREEN,       /*!< LED = FADEGREEN */
    LED_COLOR_MAX    /*!< LED_COLOR_MAX */
}LEDColor_et;

typedef enum
{
    hRED = 0x00100000, 
    hGREEN = 0x00001000,
    hBLUE = 0x00000035, 
    hWHITE = 0x00353535, 
    hYELLOW = 0x00101000, 
    hPURPLE = 0x00100040, 
    hORANGE = 0x001F1400,
    hBLACK = 0x00000000,
}LEDHEXColor;

// Define the possible states for the fade process
typedef enum {
  FADE_IDLE,
  FADE_IN_PROGRESS,
  FADE_COMPLETE
} FadeState;

void QueueRGB(uint32_t RGB);
void queue1Bit(uint8_t count);
void queue0Bit(uint8_t count);
void SendResetSignal();
void SK6812B_SetLED(uint8_t SelectedLED, uint32_t Color);
void fadeColor(uint32_t color, uint16_t duration);

#ifdef	__cplusplus
}
#endif

#endif	/* SK6812_H */

