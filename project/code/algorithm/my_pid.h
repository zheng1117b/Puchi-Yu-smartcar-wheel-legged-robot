#ifndef _MY_PID_H_
#define _MY_PID_H_
#include "zf_common_headfile.h"

typedef struct
{
    float kp;               // 比例系数
    float ki;               // 积分系数
    float kd;               // 微分系数
    float integral;         // 积分值
    float last_error;       // 上次误差值
    float last_last_error;  // 上上次误差值（用于增量式PID）
    float last_output;      // 上次输出值（用于增量式PID）
    float output_max;       // 输出最大值
    float output_min;       // 输出最小值
} PID_TypeDef;

/**
 * @brief 初始化PID控制器参数
 * @param pid PID结构体指针
 * @param kp 比例系数
 * @param ki 积分系数
 * @param kd 微分系数
 * @param output_min 输出最小值
 * @param output_max 输出最大值
 */
void PID_Init(PID_TypeDef* pid, float kp, float ki, float kd, float output_min, float output_max);

/**
 * @brief 计算位置式PD控制输出
 * @param pid PID结构体指针
 * @param setpoint 设定值
 * @param measured_value 测量值
 * @return 控制输出值
 */
float Positional_PD_Compute(PID_TypeDef* pid, float setpoint, float measured_value);

/**
 * @brief 计算增量式PI控制输出
 * @param pid PID结构体指针
 * @param setpoint 设定值
 * @param measured_value 测量值
 * @return 控制输出值
 */
float Incremental_PI_Compute(PID_TypeDef* pid, float setpoint, float measured_value);
// 电机角速度环 - 位置式PD控制
extern PID_TypeDef motor_angular_velocity_pid;
extern float motor_angular_velocity_output;

// 电机角度环 - 位置式PD控制
extern PID_TypeDef motor_angle_pid;
extern float motor_angle_output;

// 电机速度环 - 增量式PI控制
extern PID_TypeDef motor_speed_pid;
extern float motor_speed_output;

// 舵机角度环 - 增量式PI控制
extern PID_TypeDef steering_angle_pid;
extern float steering_angle_output;

// 航向角环 - 位置式PD控制（输出即 zhuan_su）
extern PID_TypeDef heading_pid;

/**
 * @brief 初始化所有PID环的参数
 */
void PID_All_Init(void);

#endif