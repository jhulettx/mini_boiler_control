/* 
 * File:   pumps.h
 * Author: loganbenda
 *
 * Created on May 13, 2021, 8:42 AM
 */

#ifndef PUMPS_H
#define	PUMPS_H

#ifdef	__cplusplus
extern "C" {
#endif

//*********************************************************************************
// Headers
//*********************************************************************************

#include <stdbool.h>
#include "../mcc_generated_files/pin_manager.h"
#include "../Application/Global.h"
   
/**
  @Summary
    Sets the GPIO pin, RB7, high using LATB7.
  @Description
    Sets the GPIO pin, RB7, high using LATB7.
  @Preconditions
    The RB7 must be set to an output.
  @Returns
    None.
  @Param
    None.
  @Example
    <code>
    // Set RB7 high (1)
    STG1_Man_SetHigh();
    </code>
*/
#define STG1_Man_SetHigh()          (_LATB7 = 1)

/**
  @Summary
    Sets the GPIO pin, RB7, low using LATB7.
  @Description
    Sets the GPIO pin, RB7, low using LATB7.
  @Preconditions
    The RB7 must be set to an output.
  @Returns
    None.
  @Param
    None.
  @Example
    <code>
    // Set RB7 low (0)
    STG2_Man_SetLow();
    </code>
*/
#define STG1_Man_SetLow()           (_LATB7 = 0)

/**
  @Summary
    Sets the GPIO pin, RB8, high using LATB8.
  @Description
    Sets the GPIO pin, RB8, high using LATB8.
  @Preconditions
    The RB8 must be set to an output.
  @Returns
    None.
  @Param
    None.
  @Example
    <code>
    // Set RB8 high (1)
    STG2_Man_SetHigh();
    </code>
*/
#define STG2_Man_SetHigh()          (_LATB8 = 1)

/**
  @Summary
    Sets the GPIO pin, RB8, low using LATB8.
  @Description
    Sets the GPIO pin, RB8, low using LATB8.
  @Preconditions
    The RB8 must be set to an output.
  @Returns
    None.
  @Param
    None.
  @Example
    <code>
    // Set RB8 low (0)
    STG2_Man_SetLow();
    </code>

*/
#define STG2_Man_SetLow()           (_LATB8 = 0)


/*********************************************************************
* Function: bool ZONEPUMP_IsCommanded(PUMP pump, ActiveStatus running);
*
* Overview: Returns the current state of the requested button
*
* PreCondition: pump configured via ZONEPUMP_SetConfiguration()
*
* Input: PUMP pump - enumeration of the pumps available. 
*        ActiveStatus running - enumeration of the state of the pump.

*         i.e. - ZONEPUMP_IsCommanded(ZONE1, ON);
*
* Output: TRUE if commanded; FALSE if not commanded.
*
********************************************************************/
bool ZONEPUMP_IsCommanded(pumps_et pump, activeStatus_et running);

/*********************************************************************
* Function: bool Output_IsCommanded(OUTPUTS out, ActiveStatus running);
*
* Overview: Sets the output to on or off.
*
* Input: PUMP pump - enumeration of the pumps available. 
*        ActiveStatus running - enumeration of the state of the pump.

*         i.e. - Output_IsCommanded(GASBOILOUT, ON);
*
* Output: TRUE if commanded; FALSE if not commanded.
*
********************************************************************/
bool Output_IsCommanded ( outputs_et out, activeStatus_et running );

/*********************************************************************
* Function: void manSSR(char rp_num, char man_ctrl)
*
* Overview: Manual Control of SSR/Mechanical Pins
*
* Parameters: rp_num: Remappable stage number (enumerated).
*             man_ctrl: Sets requested pin to be high or low.
*
* Input:  None
*
* Output: None
*
********************************************************************/
void manSSR(char rp_num, char man_ctrl);

#ifdef	__cplusplus
}
#endif

#endif	/* PUMPS_H */


