/* 
 * File:   Debug.h
 * Author: loganbenda
 *
 * Created on July 8, 2024, 11:59 AM
 */

#ifndef DEBUG_H
#define	DEBUG_H

#ifdef	__cplusplus
extern "C" {
#endif

/*Comment out to turn off Debug*/
//#define DEBUG
//#define QC
    
#ifdef DEBUG
#include <stdio.h>
#define DEBUG_PRINT(fmt, args...) fprintf(stderr, fmt, ##args)
#else
#define DEBUG_PRINT(fmt, args...) /* Don't do anything in release builds */
#endif

#ifdef	__cplusplus
}
#endif

#endif	/* DEBUG_H */

