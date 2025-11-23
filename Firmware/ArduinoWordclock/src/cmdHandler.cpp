/*
 * =============================== Includes ===================================
 */
#include "cmdHandler.h"
#include "config.h"
#include "timer.h"
#include "word_clock_draw.h"
#include <Arduino.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
 * =============================== Defines ====================================
 */
#define REC_BUF_MAX 100
/*
 * ========================= Function Prototypes ==============================
 */

/*
 * =========================== Global Functions ===============================
 */
void cmdHandler(void)
{
    uint8_t response = 0;
    uint8_t saveConfig = 0;
    char outputBuffer[100];
    char *ptr = NULL;
    char tmp = 0;
    uint8_t tmpTimeH = 0;
    uint8_t tmpTimeM = 0;
    uint8_t tmpTimeS = 0;
    int8_t tmpOffset = 0;
    uint32_t tmpBrightness = 0;
    uint32_t tmpColorRed = 0;
    uint32_t tmpColorGreen = 0;
    uint32_t tmpColorBlue = 0;
    uint32_t tmpWordNumber = 0;

    static char receiveBuffer[REC_BUF_MAX];
    static uint32_t receiveBufferIndex = 0;

    if (Serial.available())
    {
        char c = Serial.read();
        if (c == '\r')
        {
            receiveBuffer[receiveBufferIndex] = '\0';
            receiveBufferIndex = 0;
        }
        else
        {
            receiveBuffer[receiveBufferIndex] = c;
            receiveBufferIndex++;
            return;
        }
    }
    else
    {
        return;
    }

    switch (receiveBuffer[0])
    {
    case '\0':
        response = 1;
        break;

    case '?':
        if (receiveBuffer[1] == '\0')
        {

            Serial.print("###############################################################\r\n");
            Serial.print("                       WordClock Config: \r\n");
            Serial.print("---------------------------------------------------------------\r\n");

            sprintf(outputBuffer, "WLAN-SSID:        %s\r\n", wordclock_config.ssid);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "WLAN-Password:    %s\r\n", wordclock_config.pw);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "UTC Offset:       %d\r\n", wordclock_config.gmtOffset_sec);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "Brightness:       %u\r\n", wordclock_config.brightness);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "Background Color: %u,%u,%u\r\n", wordclock_config.colorRed,
                    wordclock_config.colorGreen, wordclock_config.colorBlue);
            Serial.print(outputBuffer);

            Serial.print("---------------------------------------------------------------\r\n\r\n");
            Serial.print("         Word Colors: (CMD: w=Number,red,green,blue) \r\n\r\n");

            sprintf(outputBuffer, " 0 <Es>          %03u,%03u,%03u  |  1 <ist>     %03u,%03u,%03u \r\n",
                    wordclock_config.wordColor[0].r, wordclock_config.wordColor[0].g, wordclock_config.wordColor[0].b,
                    wordclock_config.wordColor[1].r, wordclock_config.wordColor[1].g, wordclock_config.wordColor[1].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, " 2 <vor>         %03u,%03u,%03u  |  3 <nach>    %03u,%03u,%03u \r\n",
                    wordclock_config.wordColor[2].r, wordclock_config.wordColor[2].g, wordclock_config.wordColor[2].b,
                    wordclock_config.wordColor[3].r, wordclock_config.wordColor[3].g, wordclock_config.wordColor[3].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, " 4 <Uhr>         %03u,%03u,%03u  |  5 <fuenf>   %03u,%03u,%03u \r\n",
                    wordclock_config.wordColor[4].r, wordclock_config.wordColor[4].g, wordclock_config.wordColor[4].b,
                    wordclock_config.wordColor[5].r, wordclock_config.wordColor[5].g, wordclock_config.wordColor[5].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, " 6 <zehn>        %03u,%03u,%03u  |  7 <viertel> %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[6].r, wordclock_config.wordColor[6].g, wordclock_config.wordColor[6].b,
                    wordclock_config.wordColor[7].r, wordclock_config.wordColor[7].g, wordclock_config.wordColor[7].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, " 8 <zwanzig>     %03u,%03u,%03u  |  9 <halb>    %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[8].r, wordclock_config.wordColor[8].g, wordclock_config.wordColor[8].b,
                    wordclock_config.wordColor[9].r, wordclock_config.wordColor[9].g, wordclock_config.wordColor[9].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "10 <dreiviertel> %03u,%03u,%03u  | 11 <ein>     %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[10].r, wordclock_config.wordColor[10].g,
                    wordclock_config.wordColor[10].b, wordclock_config.wordColor[11].r,
                    wordclock_config.wordColor[11].g, wordclock_config.wordColor[11].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "12 <eins>        %03u,%03u,%03u  | 13 <zwei>    %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[12].r, wordclock_config.wordColor[12].g,
                    wordclock_config.wordColor[12].b, wordclock_config.wordColor[13].r,
                    wordclock_config.wordColor[13].g, wordclock_config.wordColor[13].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "14 <drei>        %03u,%03u,%03u  | 15 <vier>    %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[14].r, wordclock_config.wordColor[14].g,
                    wordclock_config.wordColor[14].b, wordclock_config.wordColor[15].r,
                    wordclock_config.wordColor[15].g, wordclock_config.wordColor[15].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "16 <fuenf>       %03u,%03u,%03u  | 17 <sechs>   %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[16].r, wordclock_config.wordColor[16].g,
                    wordclock_config.wordColor[16].b, wordclock_config.wordColor[17].r,
                    wordclock_config.wordColor[17].g, wordclock_config.wordColor[17].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "18 <sieben>      %03u,%03u,%03u  | 19 <acht>    %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[18].r, wordclock_config.wordColor[18].g,
                    wordclock_config.wordColor[18].b, wordclock_config.wordColor[19].r,
                    wordclock_config.wordColor[19].g, wordclock_config.wordColor[19].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "20 <neun>        %03u,%03u,%03u  | 21 <zehn>    %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[20].r, wordclock_config.wordColor[20].g,
                    wordclock_config.wordColor[20].b, wordclock_config.wordColor[21].r,
                    wordclock_config.wordColor[21].g, wordclock_config.wordColor[21].b);
            Serial.print(outputBuffer);

            sprintf(outputBuffer, "22 <elf>         %03u,%03u,%03u  | 23 <zwoelf>  %03u,%03u,%03u\r\n",
                    wordclock_config.wordColor[22].r, wordclock_config.wordColor[22].g,
                    wordclock_config.wordColor[22].b, wordclock_config.wordColor[23].r,
                    wordclock_config.wordColor[23].g, wordclock_config.wordColor[23].b);
            Serial.print(outputBuffer);
            Serial.print("_______________________________________________________________\r\n");
            response = 1;
        }
        break;

    case 'S':
    case 's':
        if ((receiveBuffer[1] == 'S' || receiveBuffer[1] == 's') &&
            (receiveBuffer[2] == 'I' || receiveBuffer[2] == 'i') &&
            (receiveBuffer[3] == 'D' || receiveBuffer[3] == 'd') && receiveBuffer[4] == '=')
        {
            if (strlen(&receiveBuffer[5]) > 32)
            {
                // SSID is too long
                response = 0;
                break;
            }
            strcpy(wordclock_config.ssid, &receiveBuffer[5]);
            response = 1;
            saveConfig = 1;
        }
        break;
    case 'P':
    case 'p':
        if ((receiveBuffer[1] == 'W' || receiveBuffer[1] == 'w') && receiveBuffer[2] == '=')
        {
            if (strlen(&receiveBuffer[3]) > 63)
            {
                // Password is too long
                response = 0;
                break;
            }
            strcpy(wordclock_config.pw, &receiveBuffer[3]);
            response = 1;
            saveConfig = 1;
        }
        break;
        /*
    case 'T':
    case 't':
        if (receiveBuffer[1] != '='){
            // Invalid command
            break;
        }
        if (sscanf(&receiveBuffer[2],"%hhu:%hhu:%hhu",
            (unsigned char*)&tmpTimeH, (unsigned char*)&tmpTimeM, (unsigned char*)&tmpTimeS) != 3){
            // Parsing error
            break;
        }
        if (tmpTimeH < 24) ctime.hours = tmpTimeH;
        else break;
        if (tmpTimeM < 60) ctime.minutes = tmpTimeM;
        else break;
        if (tmpTimeS < 60) ctime.seconds = tmpTimeS;
        else break;
        response = 1;
        break;
        */
    case 'O':
    case 'o':
        if (receiveBuffer[1] != '=')
        {
            // Invalid command
            break;
        }
        tmpOffset = strtol(&receiveBuffer[2], &ptr, 10);
        if (tmpBrightness == 0 && receiveBuffer[2] != '0')
            break;
        if (tmpOffset < 13 && tmpOffset > -13)
            wordclock_config.gmtOffset_sec = tmpOffset;
        else
            break;
        response = 1;
        saveConfig = 1;
        break;
    case 'B':
    case 'b':
        if (receiveBuffer[1] != '=')
        {
            // Invalid command
            break;
        }
        tmpBrightness = strtoul(&receiveBuffer[2], &ptr, 10);
        if (tmpBrightness == 0 && receiveBuffer[2] != '0')
            break;
        if (tmpBrightness > 255)
            break;
        wordclock_config.brightness = (uint8_t)tmpBrightness;
        response = 1;
        saveConfig = 1;
        break;
    case 'C':
    case 'c':
        if (receiveBuffer[1] != '=')
        {
            // Invalid command
            break;
        }
        tmpColorRed = strtoul(&receiveBuffer[2], &ptr, 10);
        if (tmpColorRed == 0 && receiveBuffer[2] != '0')
            break;
        ptr++;
        tmp = *ptr;
        tmpColorGreen = strtoul(ptr, &ptr, 10);
        if (tmpColorGreen == 0 && tmp != '0')
            break;
        ptr++;
        tmp = *ptr;
        tmpColorBlue = strtoul(ptr, &ptr, 10);
        if (tmpColorBlue == 0 && tmp != '0')
            break;

        if (tmpColorRed > 255)
            break;
        if (tmpColorGreen > 255)
            break;
        if (tmpColorBlue > 255)
            break;
        wordclock_config.colorRed = tmpColorRed;
        wordclock_config.colorGreen = tmpColorGreen;
        wordclock_config.colorBlue = tmpColorBlue;
        for (uint8_t index = 0; index < sizeof(wordclock_config.wordColor); index++)
        {
            wordclock_config.wordColor[index].r = wordclock_config.colorRed;
            wordclock_config.wordColor[index].g = wordclock_config.colorGreen;
            wordclock_config.wordColor[index].b = wordclock_config.colorBlue;
        }
        Word_Clock_Init(wordclock_config.colorRed, wordclock_config.colorGreen, wordclock_config.colorBlue);
        response = 1;
        saveConfig = 1;
        break;
    case 'W':
    case 'w':
        if (receiveBuffer[1] != '=')
        {
            // Invalid command
            break;
        }
        tmpWordNumber = strtoul(&receiveBuffer[2], &ptr, 10);
        if (tmpWordNumber == 0 && receiveBuffer[2] != '0')
            break;
        ptr++;
        tmp = *ptr;
        tmpColorRed = strtoul(ptr, &ptr, 10);
        if (tmpColorRed == 0 && tmp != '0')
            break;
        ptr++;
        tmp = *ptr;
        tmpColorGreen = strtoul(ptr, &ptr, 10);
        if (tmpColorGreen == 0 && tmp != '0')
            break;
        ptr++;
        tmp = *ptr;
        tmpColorBlue = strtoul(ptr, &ptr, 10);
        if (tmpColorBlue == 0 && tmp != '0')
            break;

        if (tmpWordNumber > 23)
            break;
        if (tmpColorRed > 255)
            break;
        if (tmpColorGreen > 255)
            break;
        if (tmpColorBlue > 255)
            break;

        wordclock_config.wordColor[tmpWordNumber].r = tmpColorRed;
        wordclock_config.wordColor[tmpWordNumber].g = tmpColorGreen;
        wordclock_config.wordColor[tmpWordNumber].b = tmpColorBlue;

        switch (tmpWordNumber)
        {
        case 0:
            Word_Clock_Set_Color(&clock_word_dict.it, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 1:
            Word_Clock_Set_Color(&clock_word_dict.is, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 2:
            Word_Clock_Set_Color(&clock_word_dict.before, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 3:
            Word_Clock_Set_Color(&clock_word_dict.after, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 4:
            Word_Clock_Set_Color(&clock_word_dict.min_0, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 5:
            Word_Clock_Set_Color(&clock_word_dict.min_5, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 6:
            Word_Clock_Set_Color(&clock_word_dict.min_10, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 7:
            Word_Clock_Set_Color(&clock_word_dict.min_15, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 8:
            Word_Clock_Set_Color(&clock_word_dict.min_20, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 9:
            Word_Clock_Set_Color(&clock_word_dict.min_30, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 10:
            Word_Clock_Set_Color(&clock_word_dict.min_45, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 11:
            Word_Clock_Set_Color(&clock_word_dict.h_1, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 12:
            Word_Clock_Set_Color(&clock_word_dict.h_1s, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 13:
            Word_Clock_Set_Color(&clock_word_dict.h_2, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 14:
            Word_Clock_Set_Color(&clock_word_dict.h_3, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 15:
            Word_Clock_Set_Color(&clock_word_dict.h_4, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 16:
            Word_Clock_Set_Color(&clock_word_dict.h_5, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 17:
            Word_Clock_Set_Color(&clock_word_dict.h_6, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 18:
            Word_Clock_Set_Color(&clock_word_dict.h_7, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 19:
            Word_Clock_Set_Color(&clock_word_dict.h_8, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 20:
            Word_Clock_Set_Color(&clock_word_dict.h_9, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 21:
            Word_Clock_Set_Color(&clock_word_dict.h_10, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 22:
            Word_Clock_Set_Color(&clock_word_dict.h_11, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        case 23:
            Word_Clock_Set_Color(&clock_word_dict.h_12, tmpColorRed, tmpColorGreen, tmpColorBlue);
            break;
        }
        response = 1;
        saveConfig = 1;
        break;

    } // switch
    if (response == 1)
    {
        Serial.print("OK\r\n");
    }
    else
    {
        Serial.print("ERROR\r\n");
    }
    if (saveConfig)
    {
        config_write();
    }
}
/*
 * ============================ Local Functions ===============================
 */
