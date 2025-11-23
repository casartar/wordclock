/*
 * led_matrix.h
 *
 *  Created on: 07.06.2016
 *      Author: ElektronB
 */

#ifndef LED_MATRIX_H_
#define LED_MATRIX_H_

#include "ws2812.h"

typedef struct
{

    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb_t;

void LED_Matrix_GFX_Init(void (*func_ptr_w)(uint16_t, uint8_t, uint8_t, uint8_t), uint8_t h, uint8_t w);

void LED_Matrix_Draw_Pix(uint8_t x_pos, uint8_t y_pos, uint8_t r, uint8_t g, uint8_t b);
void LED_Matrix_Clear(uint8_t r, uint8_t g, uint8_t b);

void LED_Matrix_Draw_H_line(uint8_t x_pos, uint8_t y_pos, uint8_t length, uint8_t r, uint8_t g, uint8_t b);

void LED_Matrix_Demo_1(void);
#endif /* LED_MATRIX_H_ */
