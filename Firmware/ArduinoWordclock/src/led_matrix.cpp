/*
 * led_matrix.c
 *
 *  Created on: 07.06.2016
 *      Author: ElektronB
 */
#include "led_matrix.h"
#include <stdlib.h>

static void (*buffer_w)(uint16_t, uint8_t, uint8_t, uint8_t);
static uint8_t matrix_height = 0;
static uint8_t matrix_width = 0;

void LED_Matrix_GFX_Init(void (*func_ptr_w)(uint16_t, uint8_t, uint8_t, uint8_t), uint8_t h, uint8_t w)
{
    buffer_w = func_ptr_w;
    matrix_height = h;
    matrix_width = w;
}

void LED_Matrix_Draw_Pix(uint8_t x_pos, uint8_t y_pos, uint8_t r, uint8_t g, uint8_t b)
{
    uint16_t cal_pos = 0;
    uint8_t tmp_r, tmp_g, tmp_b;
    uint16_t inv_alpha;

    // ungerade Reihe
    if (y_pos & 1)
    {
        cal_pos = matrix_width * y_pos + (matrix_width - x_pos - 1);
    }
    // gerade Reihe
    else
    {
        cal_pos = matrix_width * y_pos + x_pos;
    }

    buffer_w(cal_pos, r, g, b);
}

void LED_Matrix_Clear(uint8_t r, uint8_t g, uint8_t b)
{
    uint16_t i = 0;
    for (i = 0; i < (matrix_width * matrix_height); ++i)
    {
        buffer_w(i, r, g, b);
    }
}

void LED_Matrix_Draw_H_line(uint8_t x_pos, uint8_t y_pos, uint8_t length, uint8_t r, uint8_t g, uint8_t b)
{
    uint8_t end, tmp_pos;
    end = x_pos + length;
    tmp_pos = x_pos;

    while (tmp_pos < end)
    {
        LED_Matrix_Draw_Pix(tmp_pos, y_pos, r, g, b);
        tmp_pos++;
    }
}