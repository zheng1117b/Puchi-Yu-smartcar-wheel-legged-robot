#ifndef _MY_SERVO_DRIVER_H_
#define _MY_SERVO_DRIVER_H_

#include "zf_common_headfile.h"

#define SERVO_MOTOR_PWM1   (TCPWM_CH24_P09_0)    // 定义主板上舵机对应引脚
#define SERVO_MOTOR_PWM2   (TCPWM_CH25_P09_1)    // 定义主板上舵机对应引脚
#define SERVO_MOTOR_PWM3   (TCPWM_CH30_P10_2)    // 定义主板上舵机对应引脚
#define SERVO_MOTOR_PWM4   (TCPWM_CH31_P10_3)    // 定义主板上舵机对应引脚

#define SERVO_MOTOR_FREQ            (300 )        // 定义主板上舵机频率  请务必注意范围 50-300


void servo_motor_init(void);
void servo_motor_set_angle(uint8 servo_num, int16 duty);

#endif