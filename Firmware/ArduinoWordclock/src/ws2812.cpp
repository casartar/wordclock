/*
 * ws2812.c
 *
 *  Created on: 28.05.2016
 *      Author: sascha
 */
#include "ws2812.h"
#include <Adafruit_NeoPixel.h>

#define PIN 4
#define NUMPIXELS 110

Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

/* Private variables ---------------------------------------------------------*/

/* Privte define ------------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Public functions ---------------------------------------------------------*/
void WS2812_Init()
{
    pixels.begin();
}

void WS2812_WriteBuffer(uint16_t buffer_pos, uint8_t r, uint8_t g, uint8_t b)
{
    pixels.setPixelColor(buffer_pos, pixels.Color(r, g, b));
}

void WS2812_Update(void)
{
    pixels.show();
}
