/*
 * led.c
 *
 *  Created on: 31.05.2016
 *      Author: Carsten
 */

#include "led.h"
#include <Arduino.h>

void led_init(void)
{
    pinMode(8, OUTPUT);

    led_greenOFF();
    led_redOFF();
}
void led_Handler(void)
{
    static uint16_t tick = 0;

    if (tick++ > 1000)
        tick = 0;
    if (tick <= 500)
        led_greenON();
    else
        led_greenOFF();
}
void led_greenON(void)
{
    digitalWrite(8, LOW);
}
void led_greenOFF(void)
{
    digitalWrite(8, HIGH);
}
void led_redON(void)
{
}
void led_redOFF(void)
{
}
