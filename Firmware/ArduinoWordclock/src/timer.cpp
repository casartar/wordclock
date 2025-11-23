/*
 * timer.c
 *
 *  Created on: 01.06.2016
 *      Author: Carsten
 */

#include "timer.h"
#include "led.h"
#include <Arduino.h>
#include <stdlib.h>
#include <string.h>

struct time wordclock_time;

hw_timer_t *Timer0_Cfg = NULL;

static void SysTick_Handler(void);
static void clock_Counter(void);
static void IRAM_ATTR Timer0_ISR();

void sysTick_init(void)
{
    Timer0_Cfg = timerBegin(0, 80, true);
    timerAttachInterrupt(Timer0_Cfg, &SysTick_Handler, true);
    timerAlarmWrite(Timer0_Cfg, 1000, true);
    timerAlarmEnable(Timer0_Cfg);
}

static void SysTick_Handler(void)
{
    clock_Counter();
    led_Handler();
}

static void clock_Counter(void)
{
    static uint16_t millisecondCounter = 0;

    if (millisecondCounter == 500)
    {
        // generate blink pulse
        wordclock_time.blink_2Hz = !wordclock_time.blink_2Hz;
    }
    if (millisecondCounter >= 1000)
    {
        // generate blink pulse
        wordclock_time.blink_1Hz = !wordclock_time.blink_1Hz;
        wordclock_time.blink_2Hz = !wordclock_time.blink_2Hz;
        if (wordclock_time.seconds % 2 == 0)
        {
            wordclock_time.blink_0_5Hz = !wordclock_time.blink_0_5Hz;
        }
        if (wordclock_time.seconds >= 60)
        {
            if (wordclock_time.minutes >= 60)
            {
                if (wordclock_time.hours >= 24)
                {
                    // new day
                    wordclock_time.hours = 0;
                }
                wordclock_time.hours++;
                wordclock_time.minutes = 0;
            }
            wordclock_time.minutes++;
            wordclock_time.seconds = 0;
        }
        wordclock_time.seconds++;
        millisecondCounter = 0;
    }
    millisecondCounter++;
}