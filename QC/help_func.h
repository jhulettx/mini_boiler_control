/* 
 * File:   help_func.h
 * Author: loganbenda
 *
 * Created on April 4, 2022, 11:34 AM
 */

#ifndef HELP_FUNC_H
#define	HELP_FUNC_H

#ifdef	__cplusplus
extern "C" {
#endif
#include <stdint.h>

/*********************************************************************
* Function: void str_empty(char str[]);
*
* Overview: empties contents of a string (array) by setting each element to '\0'
*
* PreCondition: None
*
* Input:  str[] - array to be emptied
*
* Output: None
*
********************************************************************/
void str_empty(char str[]);

/*********************************************************************
* Function: int len_str(char str[]);
*
* Overview: calculates the length of the string saved in a char array
*
* PreCondition: None
*
* Input:  str[] - the array containing the string
*
* Output: the length as an integer
*
********************************************************************/
int len_str(char str[]);

/*********************************************************************
* Function: int find_str(char str1[], char str2[]);
*
* Overview: checks for a match between two strings
*
* PreCondition: None
*
* Input:  str1[] - string 1, saved in a char array
 *        str2[] - string 2, saved in a char array
*
* Output: integer value: 1 = match found, 0 = no match found
*
********************************************************************/
int find_str(char str1[], char str2[]);

/*********************************************************************
* Function: int intToStr(uint16_t num, char str[], int dig);
*
* Overview: converts integer value into an array of chars
*
* PreCondition: None
*
* Input:  num - 16-bit integer value
 *        str[] - array to store conversion
 *        dig - # of digits desired in result
*
* Output: number of elements in resulting char array
*
********************************************************************/
int intToStr(uint16_t num, char str[], int dig);

/*********************************************************************
* Function: void floatToStr(float num, char wip[], int dig)
*
* Overview: converts float value into an array of chars
*
* PreCondition: None
*
* Input:  num - float value 
 *        wip[] - array to store conversion
 *        dig - # of digits desired in result
*
* Output: None
*
********************************************************************/
void floatToStr(float num, char wip[], int dig);

/*********************************************************************
* Function: void reverse(char* str, int lenstr);
*
* Overview: reverses order of an array
*
* PreCondition: None
*
* Input:  *str - array to be reversed
 *        lenstr - length of the array
*
* Output: None
*
********************************************************************/
void reverse(char* str, int lenstr);

/*********************************************************************
* Function: int InsertFloatData(float num, char * wip);
*
* Overview: inserts a float value into an array of chars
*
* PreCondition: None
*
* Input:  num - the float value
 *        *wip - the char array to which the value will be concatenated into
*
* Output: char count as an integer value
*
********************************************************************/
int InsertFloatData(float num, char * wip);

/*********************************************************************
* Function: int InsertIntData(int num, char * wip);
*
* Overview: inserts an integer value into an array of chars
*
* PreCondition: None
*
* Input:  num - the integer value
 *        *wip - the char array to which the value will be concatenated into
*
* Output: char count as an integer value
*
********************************************************************/
int InsertIntData(int num, char * wip);

#ifdef	__cplusplus
}
#endif

#endif	/* HELP_FUNC_H */

