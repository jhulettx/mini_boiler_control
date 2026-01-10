/*
 * File:   Model.c
 * Author: lbenda
 *
 * Created on October 16, 2023, 1:23 PM
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "Model.h"
#include "Global.h"

#include "../lib/lib_comm.h"

extern GlobalControl global;
extern GlobalAttribute model;

const boilerAttributes_st as_boilerAttributesTable[MAX_BOILER_MODELS] =
    {
        {"EMB-R1-01-120-1",  EMB_R, ONE_ZONE, ONE_KW, ONE_TWENTY_V},
        {"EMB-R1-03-120-1",  EMB_R, ONE_ZONE, THREE_KW, ONE_TWENTY_V},
        {"EMB-R1-05-240-1",  EMB_R, ONE_ZONE, FIVE_KW, TWO_FOURTY_V},
        {"EMB-R1-07-240-1",  EMB_R, ONE_ZONE, SEVEN_KW, TWO_FOURTY_V},
        {"EMB-R1-09-240-1",  EMB_R, ONE_ZONE, NINE_KW, TWO_FOURTY_V},
        {"EMB-M2-01-120-1",  EMB_M, TWO_ZONE, ONE_KW, ONE_TWENTY_V},
        {"EMB-M2-03-120-1",  EMB_M, TWO_ZONE, THREE_KW, ONE_TWENTY_V},
        {"EMB-M2-05-240-1",  EMB_M, TWO_ZONE, FIVE_KW, TWO_FOURTY_V},
        {"EMB-M2-07-240-1",  EMB_M, TWO_ZONE, SEVEN_KW, TWO_FOURTY_V},
        {"EMB-M2-09-240-1",  EMB_M, TWO_ZONE, NINE_KW, TWO_FOURTY_V},
        {"EMB-M2-12-240-1",  EMB_M, TWO_ZONE, TWELVE_KW, TWO_FOURTY_V},
        {"EMB-M2-15-240-1",  EMB_M, TWO_ZONE, FIFTEEN_KW, TWO_FOURTY_V},
        {"EMB-M2-18-240-1",  EMB_M, TWO_ZONE, EIGHTEEN_KW, TWO_FOURTY_V}
};

void setBoilerModel(void)
{
    const char* modelString = COMM_getModel();
    
    if (modelString != NULL) {
        strncpy(model.modelName, modelString, sizeof(model.modelName) - 1);
        model.modelName[sizeof(model.modelName) - 1] = '\0'; // Ensure null-termination
    } else {
        // Handle the case where COMM_getModel() returns NULL
    }
}
int getModelType(const char *pKeyStr)
{
    size_t length = strlen(pKeyStr);
    
    for (uint8_t j = 0; j < MAX_BOILER_MODELS; j++)
    {
        if (strcmp(pKeyStr, as_boilerAttributesTable[j].modelIDStr) == 0)
        {
            size_t maxLength = sizeof(as_boilerAttributesTable[j].modelIDStr) - 1;
            if (length <= maxLength) {
                // The string fits within the allocated memory.
                global.boilerModel = as_boilerAttributesTable[j].boilerModel_e;
                return as_boilerAttributesTable[j].boilerModel_e;
            } else {
                // The string is too long to fit in the allocated memory.
            }


        }
    }
    return 0;
}


int getBoilerZones(const char *pKeyStr)
{
    for (uint8_t j = 0; j < MAX_BOILER_MODELS; j++)
    {
        if (strcmp(pKeyStr, as_boilerAttributesTable[j].modelIDStr) == 0)
        {
            return as_boilerAttributesTable[j].boilerZones_e;
        }
    }
    return 0;
}

int getBoilerPower(const char *pKeyStr)
{
    for (uint8_t j = 0; j < MAX_BOILER_MODELS; j++)
    {
        if (strcmp(pKeyStr, as_boilerAttributesTable[j].modelIDStr) == 0)
        {
            return as_boilerAttributesTable[j].boilerPower_e;
        }
    }
    return 0;
}

int getBoilerVoltage(const char *pKeyStr)
{
    for (uint8_t j = 0; j < MAX_BOILER_MODELS; j++)
    {
        if (strcmp(pKeyStr, as_boilerAttributesTable[j].modelIDStr) == 0)
        {
            return as_boilerAttributesTable[j].boilerVoltage_e;
        }
    }
    return 0;
}