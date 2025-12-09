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


/***** Definitions *****/
#define SLEEP_MODE // Select between SLEEP_MODE and LP_MODE for LPTIMER

#define PB2 1

//#define CONT_CLOCK_SOURCE MXC_TMR_IBRO_CLK // \ref mxc_tmr_clock_t
#define CONT_CLOCK_SOURCE MXC_TMR_ISO_CLK
#define PRE_CLOCK_SOURCE MXC_TMR_ERTCO_CLK
//#define PRE_CLOCK_SOURCE MXC_TMR_EXT_CLK

#define FREQ 1000 // (Hz)
#define DUTY_CYCLE 50 // (%)
#define PWM_TIMER MXC_TMR3 // must change PWM_PORT and PWM_PIN if changed

// Parameters for Continuous timer
#define CONT_FREQ 50000 // (Hz)
#define PRE_FREQ 1000
#define CONT_TIMER MXC_TMR1 // Can be MXC_TMR0 through MXC_TMR5
#define PRECISION_TMR MXC_TMR3

// Board Selection
#if defined(BOARD_FTHR_APPS_P1) // Defined in board.h
#define LED1_Pin 18
#define LED2_Pin 19
#else // EvKit_V1
#define LED1_Pin 24
#define LED2_Pin 25
#endif

// Check Frequency bounds
#if (FREQ == 0)
#error "Frequency cannot be 0."
#elif (FREQ > 100000)
#error "Frequency cannot be over 100000."
#endif

// Check duty cycle bounds
#if (DUTY_CYCLE < 0) || (DUTY_CYCLE > 100)
#error "Duty Cycle must be between 0 and 100."
#endif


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