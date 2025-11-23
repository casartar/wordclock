#include <Arduino.h>

#include "cmdHandler.h"
#include "config.h"
// #include "eeprom.h"
#include "led.h"
#include "led_matrix.h"
#include "timer.h"
#include "word_clock_draw.h"
#include "ws2812.h"
#include <WiFi.h>

void updateTime(bool log = false, bool force = false);
void updateMatrix();

void setup()
{

    WS2812_Init();
    LED_Matrix_GFX_Init(WS2812_WriteBuffer, 10, 11);
    led_init();
    sysTick_init();

    Serial.begin(115200); // Debug Interface and command Handler interface
    Serial.print("Wordclock template \r\n");

    // display red while initializing
    LED_Matrix_Clear(25, 0, 0);
    WS2812_Update();

    config_init();
    if (config_read())
    {
        config_setDefault();
        // config_write();
    }

    Word_Clock_Init(wordclock_config.colorRed, wordclock_config.colorGreen, wordclock_config.colorBlue);

    Serial.printf("Connecting to %s ", wordclock_config.ssid);
    WiFi.begin(wordclock_config.ssid, wordclock_config.pw);
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println(" CONNECTED");
    configTime(wordclock_config.gmtOffset_sec, wordclock_config.daylightOffset_sec, "pool.ntp.org");

    updateTime(true, true);
}
void loop()
{
    static unsigned long previousMillis = 0;
    unsigned long currentMillis = millis();

    cmdHandler();
    updateTime();
    updateMatrix();
}

void updateTime(bool log, bool force)
{
    static unsigned long previousMillis = 0;
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= 60 * 1000 || force)
    {
        previousMillis = currentMillis;

        struct tm timeinfo;
        if (!getLocalTime(&timeinfo))
        {
            if (log)
            {
                Serial.println("Failed to obtain time");
            }
            return;
        }

        if (log)
        {
            Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");
        }

        wordclock_time.year = timeinfo.tm_year;
        wordclock_time.month = timeinfo.tm_mon;
        wordclock_time.day = timeinfo.tm_mday;
        wordclock_time.hours = timeinfo.tm_hour;
        wordclock_time.minutes = timeinfo.tm_min;
        wordclock_time.seconds = timeinfo.tm_sec;
    }
}

void updateMatrix()
{
    static unsigned long previousMillis = 0;
    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= 1000)
    {
        previousMillis = currentMillis;

        LED_Matrix_Clear(0, 0, 0);
        // if day == 0 , there is no valid timestamp from ntp
        if (wordclock_time.day != 0)
        {
            Word_Clock_Draw(wordclock_time.hours, wordclock_time.minutes, wordclock_config.brightness);
            WS2812_Update();
        }
    }
}