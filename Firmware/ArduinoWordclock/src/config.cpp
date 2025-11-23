/*
 * config.c
 *
 *  Created on: 06.07.2016
 *      Author: Carsten
 */
#include "config.h"
#include "eeprom.h"
#include "string.h"

struct _config wordclock_config;

#define DEFAULT_HEADER 0x1234

void config_setDefault(void)
{
    wordclock_config.header = DEFAULT_HEADER;

    wordclock_config.daylightOffset_sec = 0;
    strcpy(wordclock_config.ssid, "");
    strcpy(wordclock_config.pw, "");
    wordclock_config.gmtOffset_sec = 3600;
    wordclock_config.brightness = 10;
    wordclock_config.colorRed = 0;
    wordclock_config.colorGreen = 255;
    wordclock_config.colorBlue = 0;
    for (uint8_t index = 0; index < sizeof(wordclock_config.wordColor); index++)
    {
        wordclock_config.wordColor[index].r = wordclock_config.colorRed;
        wordclock_config.wordColor[index].g = wordclock_config.colorGreen;
        wordclock_config.wordColor[index].b = wordclock_config.colorBlue;
    }
}

uint8_t config_init(void)
{

    /*
    for (uint16_t index = 0; index < sizeof(config); index++){
        VirtAddVarTab[index] = index;
    }
    FLASH_Unlock();
    if (EE_Init() != FLASH_COMPLETE){
        Serial.print("EEPROM init not OK \r\n");
        return 1;
    }
    else return 0;
    */
}

uint8_t config_read(void)
{

    /*
    uint8_t* ptr;
    uint16_t tmpData;

    ptr = (uint8_t*)&config;
    for (uint16_t index = 0; index < sizeof(config); index++){
        EE_ReadVariable(index,&tmpData);
        *ptr++ = (uint8_t)tmpData;
    }
    if (DEFAULT_HEADER == config.header){
        // There is a configuration in EEPROM
        Serial.print("EEPROM header OK \r\n");
    }
    else{
        Serial.print("EEPROM header not OK \r\n");
        return 1;
    }
    return 0;
    */
    return 1;
}

uint8_t config_write(void)
{
    /*
    uint8_t* ptr;

    ptr = (uint8_t*)&config;
    for (uint16_t index = 0; index < sizeof(config); index++){
        EE_WriteVariable(index,*ptr++);
    }
    return 0;
    */
}
