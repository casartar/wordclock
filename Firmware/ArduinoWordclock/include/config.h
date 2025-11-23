/*
 * cinfig.h
 *
 *  Created on: 06.07.2016
 *      Author: Carsten
 */

#ifndef CONFIG_H_
#define CONFIG_H_

#include "led_matrix.h"
#include <inttypes.h>

#define SSID_MAX_LEN 32
#define PW_MAX_LEN 63

struct _config
{
    uint16_t header;
    char ssid[SSID_MAX_LEN];
    char pw[PW_MAX_LEN];
    int32_t gmtOffset_sec;
    uint8_t brightness;
    uint8_t colorRed;
    uint8_t colorGreen;
    uint8_t colorBlue;
    int32_t daylightOffset_sec;
    rgb_t wordColor[24];
};

extern struct _config wordclock_config;

void config_setDefault(void);
uint8_t config_init(void);
uint8_t config_read(void);
uint8_t config_write(void);

#endif /* CONFIG_H_ */
