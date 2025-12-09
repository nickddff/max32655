#include <stdio.h>
#include <stdint.h>
#include "tmr_function.h"
#include "breath_led.h"


#define HIGH_LEVEL 0
#define LOW_LEVEL  1

// 呼吸灯控制结构体
typedef struct {
    uint32_t pwm_period;     // PWM周期
    uint32_t pwm_duty;       // 当前占空比
    int32_t step;           // 亮度变化步长
    uint8_t direction;      // 方向：0-渐亮，1-渐暗
    uint32_t update_rate;   // 亮度更新频率 周期为单位
    uint32_t counter;       // 计数器
} breath_led_t;

static breath_led_t breath_led;

void BreathLED_Init(void)
{
    // 初始化呼吸灯参数
    breath_led.pwm_period = 500;    // PWM周期为1000个定时器计数 即每秒 100个周期
    breath_led.pwm_duty = 0;         // 初始占空比为0
    breath_led.step = 10;             // 每次变化5个步长  500/5=100种亮度
    breath_led.direction = 0;        // 从暗开始
    breath_led.update_rate = 5;     // 每种亮度维持5个周期
    breath_led.counter = 0;
    
}

void UpdateBreathLED(void)
{
    if (breath_led.direction == 0) {
        // 渐亮模式
        breath_led.pwm_duty += breath_led.step;
        if (breath_led.pwm_duty >= breath_led.pwm_period) {
            breath_led.pwm_duty = breath_led.pwm_period;
            breath_led.direction = 1;  // 切换为渐暗
        }
    } else {
        // 渐暗模式
        breath_led.pwm_duty -= breath_led.step;
        if (breath_led.pwm_duty <= 0) {
            breath_led.pwm_duty = 0;
            breath_led.direction = 0;  // 切换为渐亮
        }
    }
}

uint8_t pwm_mode = HIGH_LEVEL;
uint8_t old_pwm_mode = HIGH_LEVEL;

void Breath_step(void)
{
    static uint32_t pwm_counter = 0;


    if (pwm_counter < breath_led.pwm_duty) {
       pwm_mode = HIGH_LEVEL;
    } else {
        pwm_mode = LOW_LEVEL;
    }
    if (old_pwm_mode != pwm_mode)
    {
        old_pwm_mode = pwm_mode;
        if(pwm_mode == HIGH_LEVEL)
        {
            MXC_GPIO_OutClr(led_pin[0].port, led_pin[0].mask); // 在占空比时间内点亮LED     
        }
        else{
            MXC_GPIO_OutSet(led_pin[0].port, led_pin[0].mask);// 在占空比时间外熄灭LED
        }
    }
       
    pwm_counter++;
    if (pwm_counter >= breath_led.pwm_period) {
        pwm_counter = 0;  // 重置PWM计数器
           
        breath_led.counter++;   // 更新亮度（降低更新频率，使呼吸效果平滑）
        if (breath_led.counter >= breath_led.update_rate) {
            breath_led.counter = 0;
            UpdateBreathLED();
        }
    }
    

}



