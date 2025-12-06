/******************************************************************************
 *
 * Copyright (C) 2022-2023 Maxim Integrated Products, Inc. (now owned by 
 * Analog Devices, Inc.),
 * Copyright (C) 2023-2024 Analog Devices, Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 ******************************************************************************/

/**
 * @file    main.c
 * @brief   Timer example
 * @details PWM Timer        - Outputs a PWM signal (2Hz, 30% duty cycle) on TMR2
 *          Continuous Timer - Outputs a continuous 1s timer on LED0 (GPIO toggles every 500s)
 */

/***** Includes *****/
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "tmr_function.h"
#include "breath_led.h"
#include "lv_port_disp.h"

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

/********************* tim1 ************************/

void ContinuousTimer(void)
{
    // Declare variables
    mxc_tmr_cfg_t tmr;
    uint32_t periodTicks = MXC_TMR_GetPeriod(CONT_TIMER, CONT_CLOCK_SOURCE, 1, CONT_FREQ);

    /*
    Steps for configuring a timer for PWM mode:
    1. Disable the timer
    2. Set the prescale value
    3  Configure the timer for continuous mode
    4. Set polarity, timer parameters
    5. Enable Timer
    */

    MXC_TMR_Shutdown(CONT_TIMER);

    tmr.pres = MXC_TMR_PRES_1;
    tmr.mode = TMR_MODE_CONTINUOUS;
    tmr.bitMode = TMR_BIT_MODE_32;
    tmr.clock = CONT_CLOCK_SOURCE;
    tmr.cmp_cnt = periodTicks; //SystemCoreClock*(1/interval_time);
    tmr.pol = 0;

    if (MXC_TMR_Init(CONT_TIMER, &tmr, true) != E_NO_ERROR) {
        printf("Failed Continuous timer Initialization.\n\n");
        return;
    }
    MXC_TMR_Start(CONT_TIMER);
    MXC_TMR_EnableInt(CONT_TIMER);
}

void TMR1_Init(void)
{
    MXC_TMR_ClearFlags(CONT_TIMER);
    MXC_NVIC_SetVector(TMR1_IRQn, ContinuousTimerHandler);
    NVIC_EnableIRQ(TMR1_IRQn);
    ContinuousTimer();
    printf("timer1 init finish.\n\n");
}



/********************* tim3 ************************/

void tmr3_timer_config(void)
{
    // Declare variables
    mxc_tmr_cfg_t tmr;
    uint32_t periodTicks = MXC_TMR_GetPeriod(PRECISION_TMR, PRE_CLOCK_SOURCE, 2, PRE_FREQ);
    /*
    Steps for configuring a timer for PWM mode:
    1. Disable the timer
    2. Set the prescale value
    3  Configure the timer for continuous mode
    4. Set polarity, timer parameters
    5. Enable Timer
    */

    MXC_TMR_Shutdown(PRECISION_TMR);

    tmr.pres = MXC_TMR_PRES_2;
    tmr.mode = TMR_MODE_CONTINUOUS;
    tmr.bitMode = TMR_BIT_MODE_32;
    tmr.clock = PRE_CLOCK_SOURCE;
    tmr.cmp_cnt = periodTicks; //SystemCoreClock*(1/interval_time);
    tmr.pol = 0;

    if (MXC_TMR_Init(PRECISION_TMR, &tmr, true) != E_NO_ERROR) {
        printf("Failed Continuous timer Initialization.\n");
        return;
    }
    MXC_TMR_Start(PRECISION_TMR);
    MXC_TMR_EnableInt(PRECISION_TMR);
}

void TMR3_Int(void)
{
    MXC_TMR_ClearFlags(PRECISION_TMR);
    MXC_NVIC_SetVector(TMR3_IRQn, PrecisionPeriodHandler);
    NVIC_EnableIRQ(TMR3_IRQn);
    tmr3_timer_config();
    printf("timer3 INIT finish.\n\n");
}

/********************* other ************************/



// 最简单的测试 - 先确保背光能亮
void Test_Backlight(void)
{
    // 初始化背光控制引脚
    mxc_gpio_cfg_t bl_pin = {
        .port = MXC_GPIO0,
        .mask = MXC_GPIO_PIN_25,  // 假设BL接在P0.3
        .func = MXC_GPIO_FUNC_OUT,
        .pad = MXC_GPIO_PAD_NONE,
        .vssel = MXC_GPIO_VSSEL_VDDIO
    };
    MXC_GPIO_Config(&bl_pin);
    
    // 开启背光
    MXC_GPIO_OutSet(bl_pin.port, bl_pin.mask);
    printf("Backlight should be ON now\r\n");
}


void Test_Reset(void)
{
    // 初始化复位引脚
    mxc_gpio_cfg_t rst_pin = {
        .port = MXC_GPIO1,
        .mask = MXC_GPIO_PIN_7,  // 假设RESET接在P0.2
        .func = MXC_GPIO_FUNC_OUT,
        .pad = MXC_GPIO_PAD_NONE,
        .vssel = MXC_GPIO_VSSEL_VDDIO
    };
    MXC_GPIO_Config(&rst_pin);
    
    // 执行硬件复位
    printf("Performing LCD reset...\r\n");
    MXC_GPIO_OutClr(rst_pin.port, rst_pin.mask);  // 拉低复位
    MXC_Delay(100000);  // 延迟100ms
    MXC_GPIO_OutSet(rst_pin.port, rst_pin.mask);  // 释放复位
    MXC_Delay(120000);  // 等待120ms
    
    printf("LCD reset completed\r\n");
}

void Test_draw(void)
{
    //MXC_TFT_WritePixel(20, 20, 100, 100, OLIVE);
    uint16_t x, y;
    for(y = 20; y <= 50; y++) {
        for(x = 20; x <= 50; x++) {
            /*Put a pixel to the display. For example:*/
            /*put_px(x, y, *color_p)*/
            //MXC_TFT_WritePixel(x,y,0,0,OLIVE);
        }
    }
}

void LCD_Init(void)
{
    // 初始化背光控制引脚
    mxc_gpio_cfg_t bl_pin = {
        .port = MXC_GPIO0,
        .mask = MXC_GPIO_PIN_25,  // 假设BL接在P0.3
        .func = MXC_GPIO_FUNC_OUT,
        .pad = MXC_GPIO_PAD_NONE,
        .vssel = MXC_GPIO_VSSEL_VDDIO
    };
    MXC_GPIO_Config(&bl_pin);
    
    // 初始化复位引脚
    mxc_gpio_cfg_t rst_pin = {
        .port = MXC_GPIO1,
        .mask = MXC_GPIO_PIN_7,  // 假设RESET接在P0.2
        .func = MXC_GPIO_FUNC_OUT,
        .pad = MXC_GPIO_PAD_NONE,
        .vssel = MXC_GPIO_VSSEL_VDDIO
    };
    MXC_GPIO_Config(&rst_pin);

    MXC_TFT_Init(MXC_SPI1, 0, &rst_pin, &bl_pin);
}


void PRINT_ISR(const char * str)
{
    if(strlen(str) < sizeof(print_buffer.buffer))
    {
        memcpy(print_buffer.buffer, str, strlen(str));
        print_buffer.print_flag = 1;
    }
    else{
        printf("ISR PRINT ERR\n");
    }
}




/********************* interrupt ************************/
void ContinuousTimerHandler(void)
{
    // Clear interrupt
    MXC_TMR_ClearFlags(CONT_TIMER);
    Breath_step(); 
}

void PrecisionPeriodHandler(void)
{
    lv_tick_inc(1);
    MXC_TMR_ClearFlags(PRECISION_TMR);
}


