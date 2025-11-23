/*
 * ws2812.h
 *
 *  Created on: 28.05.2016
 *      Author: sascha
 */

#ifndef WS2812_H_
#define WS2812_H_

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
/* Public typedef -----------------------------------------------------------*/
typedef struct
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RgbLed_t;

/* Public define ------------------------------------------------------------*/

/* Public function prototypes -----------------------------------------------*/
void WS2812_Init(void);
void WS2812_WriteBuffer(uint16_t buffer_pos, uint8_t r, uint8_t g, uint8_t b);
void WS2812_Update(void);

#endif /* WS2812_H_ */
