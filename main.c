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
#include "tmr_function.h"
#include "mxc_delay.h"
#include "breath_led.h"
#include "tft_ili9341.h"
#include "lv_app.h"

// *****************************************************************************

PRINT_BUFFER print_buffer = {0};


int main(void)


{
    //Exact timer operations can be found in tmr_utils.c

    printf("Timer 1 is configured as 16-bit timer used in continuous mode\n");
    BreathLED_Init();


    lv_init();
    lv_port_disp_init();
    

    // lv_obj_t * label = lv_label_create(lv_scr_act());
    // lv_label_set_text(label, "Hello LVGL!");
    // lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
    create_adc_labels();
    
    TMR1_Init();
    TMR3_Int();
    
    // LCD_Init();
    // Test_draw();

    while (1) {

        lv_task_handler();
        if (print_buffer.print_flag == 1)
        {
            print_buffer.print_flag = 0;
            printf("isr:%s\n",print_buffer.buffer);
        }
    }
    
}

