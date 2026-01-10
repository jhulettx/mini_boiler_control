/* 
 * File:   help_func.c
 * Author: loganbenda
 *
 * Created on April 4, 2022, 1:28 PM
 */

//*****************************************************************************
// Uart Python Communication Help Function Library Version 1.0.0
// 
// Revision: 1.0
// 
// Description: Helper functions for UART communications
// 
// Functions: 
//*****************************************************************************

#include "help_func.h"
#include "UartPython.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

int intToStr(uint16_t num, char str[], int dig)
{
    int i = 0;
    while (num) {
        str[i++] = (num % 10) + '0';
        num = num / 10;
    }
 
    // If number of digits required is more, then
    // add 0s at the beginning
    while (i < dig)
        str[i++] = '0';
 
    reverse(str, i);
    str[i] = '\0';
    
    return i;
}

void floatToStr(float num, char wip[], int dig)
{
    uint16_t intpart = (uint16_t)num;
    float floatpart = num - (float)intpart;
    uint16_t temp = intToStr(intpart, wip, 0);
    
    if(dig != 0)
    {
        wip[temp] = '.';
        floatpart = floatpart * pow(10, dig);
        intToStr((uint16_t)floatpart, wip + temp + 1, dig);
    }
}

void reverse(char* str, int lenstr)
{
    int i = 0, j = lenstr - 1, temp;
    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

void str_empty(char str[])
{
	int i = 0;
	while(str[i] != '\0')
	{
		str[i] = '\0';
		i++;
	}
	
}

/*
1- get the len of a string
*/

int len_str(char str[])
{
int len = 0;
	while(str[len] != '\0')
	{len++;}
	return (len);
}
/*

2- find a string on a string
*/
int find_str(char str1[], char str2[])
{
	int match = 0;
	/*
	1- First loop going through all the chars of STR2
	2- Nested loop inside the first to go through the STR1
	*/
	
	int STRlen = len_str(str1);
	int i = 0;
	int j = 0;
	int test = 0;
	
	while(((str2[i + STRlen-1] != '\0') | (str2[i + STRlen] != '\0')) & (match ==0))
	{
	for(j=0; j<= STRlen;j++)
		{
			if(str1[j] == str2[i+j])
			{
				test ++;
				if(test == STRlen+1)
				{
					match =1 ;
				}
			}
		}
	test = 0;
	i++;
	}



	return match;
}

/*********************************************************************
* Function: int InsertIntData(int num, char * wip)
*
* Overview: Inserts value of one channel into amount of array elements needed.
*
* Input: num - integer value sent to be converted to char and inserted in string
 *       wip - wiper array to store each int value(status) after it's converted into a string
*
* Output: # of chars in the message array
*
********************************************************************/
int InsertIntData(int num, char * wip)
{
    int count = 0;
    char numWip[20];
    //char* m = numWip;
    memset(numWip, 0, sizeof(numWip));
    
    intToStr(num, numWip, 1);
    count = len_str(numWip);
    str_empty(wip);
    //concatStr(wip, numWip);
    wip = fastconcatStr(wip, numWip);
    str_empty(numWip);
    
    return count;
    
    
}

/*********************************************************************
* Function: int InsertFloatData(int num, char * wip)
*
* Overview: Inserts float value of one channel into amount of array elements needed.
*
* Input: num - float value sent to be converted to char and inserted in string
 *       wip - wiper array to store each int value(status) after it's converted into a string
*
* Output: # of chars in the array
*
********************************************************************/
int InsertFloatData(float num, char * wip)
{
    int count = 0;
    //char numWip[20];
    const size_t BUFSIZE = 20;
    char numWip[BUFSIZE];
    memset(numWip, 0, sizeof(numWip));
    
//    *numWip = (float*)num;
//    if(channel == 282 || channel == 285)
//    {
//        //snprintf(numWip, 5, "%f", num);
//        float *num = (float*)numWip;
//    }
//    else
//    {
//        //snprintf(numWip, 9, "%f", num);
//        float *num = (float*)numWip;
//    }
    floatToStr(num, numWip, 2);
    count = len_str(numWip);
    str_empty(wip);
    //concatStr(wip, numWip);
    wip = fastconcatStr(wip, numWip);
    str_empty(numWip);
    
    return count;
    
    
}