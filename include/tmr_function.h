#ifndef _TMR_FUNCTION_H_
#define _TMR_FUNCTION_H_

/***** Includes *****/
#include "mxc_device.h"
#include "mxc_sys.h"
#include "nvic_table.h"
#include "gpio.h"
#include "board.h"
#include "tmr.h"
#include "led.h"
#include "pb.h"
#include "lp.h"
#include "lpgcr_regs.h"
#include "gcr_regs.h"
#include "pwrseq_regs.h"
#include "mxc_delay.h"
#include "tft_ili9341.h"

typedef struct print_buffer
{
    char buffer[256];
    uint8_t print_flag;
}PRINT_BUFFER;

extern PRINT_BUFFER print_buffer;

void TMR1_Init(void);
void read_current_tmr1_count(void);
void TMR3_Int(void);

void ContinuousTimerHandler(void);
void PrecisionPeriodHandler(void);
void Test_Backlight(void);
void Test_Reset(void);
void LCD_Init(void);
void Test_draw(void);
#endif