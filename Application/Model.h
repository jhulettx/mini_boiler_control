/* 
 * File:   Model.h
 * Author: loganbenda
 *
 * Created on May 3, 2022, 11:33 AM
 */

#ifndef VERSION_H
#define	VERSION_H

#ifdef	__cplusplus
extern "C" {
#endif

#define MINI_VERSION_MAJOR      1
#define MINI_VERSION_MINOR      1
#define MINI_VERSION_PATCH      0
    
#define MAX_BOILER_MODELS       13
    
 /**
 * @brief boiler model type structure
 */
typedef enum
{
    EMB_R,
    EMB_M
} boilerModelType;

 /**
 * @brief boiler number of zones structure
 */
typedef enum
{
    DUMMY_ZONE,     /* No Zone */
    ONE_ZONE,       /*!< One Zone Pump/Valves*/
    TWO_ZONE,       /*!< Two Zone Pump/Valves*/
    THREE_ZONE,     /*!< Three Zone Pump/Valves*/
    FOUR_ZONE       /*!< Four Zone Pump/Valves*/
} boilerZones;

 /**
 * @brief boiler power rating structure
 */
typedef enum
{
    DUMMY_KW,     /*!< No/0 kW*/
    ONE_KW,       /*!< 1 kW*/
    TWO_KW,       /*!< 2 kW*/
    THREE_KW,     /*!< 3 kW*/
    FOUR_KW,      /*!< 4 kW*/
    FIVE_KW,      /*!< 5 kW*/
    SIX_KW,       /*!< 6 kW*/
    SEVEN_KW,     /*!< 7 kW*/
    EIGTH_KW,     /*!< 8 kW*/
    NINE_KW,      /*!< 9 kW*/
    TEN_KW,       /*!< 10 kW*/
    ELEVEN_KW,    /*!< 11 kW*/
    TWELVE_KW,    /*!< 12 kW*/
    THIRTEEN_KW,  /*!< 13 kW*/
    FOURTEEN_KW,  /*!< 14 kW*/
    FIFTEEN_KW,   /*!< 15 kW*/
    SIXTEEN_KW,   /*!< 16 kW*/
    SEVENTEEN_KW, /*!< 17 kW*/
    EIGHTEEN_KW   /*!< 18 kW*/           
} boilerPower;

 /**
 * @brief boiler voltage rating structure
 */
typedef enum
{
    ONE_TWENTY_V = 120,         /*!< 120 V*/
    TWO_ZERO_EIGHT_V = 208,     /*!< 208 V*/
    TWO_FOURTY_V = 240          /*!< 240 V*/         
} boilerVoltage;

///**
// * @brief comm value of union
// */
//typedef union
//{
//  char str[15];         /*!< Character string for Model*/
//} modelValue_ut;

/**
 * @brief boiler model attribute data set structure
 */
typedef struct
{
  char modelIDStr[16];         /*!< Model key string*/
  uint8_t boilerModel_e;       /*!< Enum boilerModelType */
  uint8_t boilerZones_e;       /*!< Enum boilerZones  */
  uint8_t boilerPower_e;       /*!< Enum boilerPower  */
  uint8_t boilerVoltage_e;     /*!< Enum boilerVoltage  */
} boilerAttributes_st;    
    
/**
 * @brief get model type from Model Table
 *
 * @param[in] pKeyStr pointer to the modelIDStr
 * @returns enum boilerModelType
 */
int getModelType(const char *pKeyStr);

/**
 * @brief get boiler zones from Model Table
 *
 * @param[in] pKeyStr pointer to the modelIDStr
 * @returns enum boilerZones
 */
int getBoilerZones(const char *pKeyStr);

/**
 * @brief get boiler power from Model Table
 *
 * @param[in] pKeyStr pointer to the modelIDStr
 * @returns enum boilerPower
 */
int getBoilerPower(const char *pKeyStr);

/**
 * @brief get boiler voltage from Model Table
 *
 * @param[in] pKeyStr pointer to the modelIDStr
 * @returns enum boilerVoltage
 */
int getBoilerVoltage(const char *pKeyStr);

void setBoilerModel(void);
   
#ifdef	__cplusplus
}
#endif

#endif	/* MODEL_H */

