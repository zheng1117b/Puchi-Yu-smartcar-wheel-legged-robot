#include "my_pid.h"

// 定义PID结构体实例
PID_TypeDef motor_angular_velocity_pid;
PID_TypeDef motor_angle_pid;
PID_TypeDef motor_speed_pid;
PID_TypeDef steering_angle_pid;
PID_TypeDef heading_pid;

// 定义输出值（浮点）
float motor_angular_velocity_output = 0.0f;
float motor_angle_output = 0.0f;
float motor_speed_output = 0.0f;
float steering_angle_output = 0.0f;

/**
 * @brief 初始化PID控制器参数
 * @param pid PID结构体指针，指向需要初始化的PID控制器
 * @param kp 比例系数，用于调整控制器的比例响应
 * @param ki 积分系数，用于调整控制器的积分响应
 * @param kd 微分系数，用于调整控制器的微分响应
 * @param output_min 输出最小值，用于限制控制输出下限
 * @param output_max 输出最大值，用于限制控制输出上限
 */
void PID_Init(PID_TypeDef* pid, float kp, float ki, float kd, float output_min, float output_max)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0.0f;
    pid->last_error = 0.0f;
    pid->last_last_error = 0.0f;
    pid->last_output = 0.0f;
    pid->output_max = output_max;
    pid->output_min = output_min;
}

/**
 * @brief 计算位置式PD控制输出
 * @param pid PID结构体指针，指向使用的PID控制器
 * @param setpoint 设定值，即期望的控制目标
 * @param measured_value 测量值，即当前系统的实际值
 * @return 控制输出值，经过限幅处理的PD控制结果
 * 示例:
 * int16 output = Positional_PD_Compute(&motor_angle_pid, desired_angle, current_angle);
 */
float Positional_PD_Compute(PID_TypeDef* pid, float setpoint, float measured_value)
{
    float error = setpoint - measured_value;
    float derivative = error - pid->last_error;
    float output = pid->kp * error + pid->kd * derivative;

    // 限幅输出
    if (output > pid->output_max)
        output = pid->output_max;
    else if (output < pid->output_min)
        output = pid->output_min;

    pid->last_error = error;
    return output;
}

/**
 * @brief 计算增量式PI控制输出
 * @param pid PID结构体指针，指向使用的PID控制器
 * @param setpoint 设定值，即期望的控制目标
 * @param measured_value 测量值，即当前系统的实际值
 * @return 控制输出值，经过限幅处理的增量PI控制结果
 */
float Incremental_PI_Compute(PID_TypeDef* pid, float setpoint, float measured_value)
{
    float error = setpoint - measured_value;
    float delta_output = pid->kp * (error - pid->last_error) + pid->ki * error;
    float output = pid->last_output + delta_output;
    // 限幅输出
    if (output > pid->output_max)
        output = pid->output_max;
    else if (output < pid->output_min)
        output = pid->output_min;

    pid->last_last_error = pid->last_error;
    pid->last_error = error;
    pid->last_output = output;
    return output;
}

/**
 * @brief 初始化所有PID环的参数
 * 此函数用于一次性初始化电机角速度环、电机角度环、电机速度环和舵机角度环的PID参数
 */
void PID_All_Init(void)
{
    // 电机角速度环 - 位置式PD控制参数
    PID_Init(&motor_angular_velocity_pid, 1.0f, 0.0f, 0.4f, -10000.0f, 10000.0f); // 输出范围-10000到10000

    // 电机角度环 - 位置式PD控制参数（一阶互补滤波参数相差四元数大概为22倍）
    PID_Init(&motor_angle_pid, 655.0f, 0.0f, 0.0f, -10000.0f, 10000.0f); // 输出范围-10000到10000

    // 电机速度环 - 位置式PD控制参数
    PID_Init(&motor_speed_pid, 2.5f, 0.0f, 0.0f, -10000.0f, 10000.0f);

    // 舵机角度环 - 增量式PI控制参数
    PID_Init(&steering_angle_pid, 0.0f, 0.4f, 0.0f, -800.0f, 800.0f);

    // 航向角环 - 位置式PD控制参数（输出即 zhuan_su，限幅 ±800）
    PID_Init(&heading_pid, 75.0f, 0.0f, 0.0f, -800.0f, 800.0f);
}
