/* 
 * File:   PPS.h
 * Author: loganbenda
 *
 * Created on March 4, 2022, 2:44 PM
 */

#ifndef PPS_H
#define	PPS_H

#ifdef	__cplusplus
extern "C" {
#endif

/*********************************************************************
* Function: void unlockPPS(void)
*
* Overview: Unlock for permission to remap physical pins functions
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
void unlockPPS(void);

/*********************************************************************
* Function: void lockPPS(void)
*
* Overview: Lock permission in re-mapping physical pins functions
*
* PreCondition: None
*
* Input:  None
*
* Output: None
*
********************************************************************/
void lockPPS(void);

/*********************************************************************
* Function: char ppsMapping(char rp_num, char input_output, char funct_name)
*
* Overview: Re-mapping physical pins function
*
* Parameters: rp_num: Remappable stage number (enumerated).
*             input_output: Sets requested pin to be used as an input or output.
*             funct_name: Selects internal MCU module for usage.
*
* Input:  None
*
* Output: None
*
********************************************************************/
void ppsMapping(char rp_num, char input_output, char funct_name);


#ifdef	__cplusplus
}
#endif

#endif	/* PPS_H */

