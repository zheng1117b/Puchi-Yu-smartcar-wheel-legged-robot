#include "filter_algorithm.h"

/* 幅度限制滤波 */
int16 amplitude_limiting_filter(int16 data, int16 max, int16 min)
{
    if (data > max)
    {
        data = max;
    }
    else if (data < min)
    {
        data = min;
    }
    return data;
}
/*
* 函数功能: 一阶互补滤波
* 输入参数: gyro_raw_data:陀螺仪原始数据
*           acc_raw_data:加速度原始数据
*           gyro_ration:角速度置信度（一般给4）
*           acc_ration:加速度置信度（一般给4）
*           call_cycle:调用周期
* 返回参数: 滤波后数据
* 使用示例: float angle = first_order_complementary_filtering(gyro_data, acc_data, 4, 4, 0.01);
*/
float first_order_complementary_filtering(float gyro_raw_data,float acc_raw_data,float gyro_ration,float acc_ration,float call_cycle)
{
    static float output_value = 0;//滤波后数据
    static float acc_temp;        //加速度临时变化量
    static float gyro_temp;       //陀螺仪临时变化量
    static float angle_temp;      //角度临时变化量

    //计算加速度临时变化量
    acc_temp = (acc_raw_data-angle_temp) * acc_ration;
    //计算陀螺仪临时变化量
    gyro_temp = gyro_raw_data * gyro_ration;
    //计算角度临时变化量
    angle_temp = angle_temp + (acc_temp + gyro_temp) * call_cycle;
    //计算滤波后数据
    output_value = angle_temp;

    return output_value;
}
/*
* 函数功能: 一阶互补滤波
* 输入参数: gyro_raw_data:陀螺仪原始数据
*           acc_raw_data:加速度原始数据
*           gyro_ration:角速度置信度（一般给4）
*           acc_ration:加速度置信度（一般给4）
*           call_cycle:调用周期
* 返回参数: 滤波后数据
* 使用示例: x = first_order_complementary_filtering_state(&imu_x_filter_state, -gyro_x, acc_y, 4, 4, 0.005);
*/
float first_order_complementary_filtering_state(complementary_filter_state_t *state, float gyro_raw_data, float acc_raw_data, float gyro_ration, float acc_ration, float call_cycle)
{
    if (state == NULL) {
        return first_order_complementary_filtering(gyro_raw_data, acc_raw_data, gyro_ration, acc_ration, call_cycle);
    }

    //计算加速度临时变化量
    state->acc_temp = (acc_raw_data - state->angle_temp) * acc_ration;
    //计算陀螺仪临时变化量
    state->gyro_temp = gyro_raw_data * gyro_ration;
    //计算角度临时变化量
    state->angle_temp = state->angle_temp + (state->acc_temp + state->gyro_temp) * call_cycle;
    //计算滤波后数据
    state->output_value = state->angle_temp;

    return state->output_value;
}

// 简单一阶低通滤波
// input: 当前输入值
// state: 指向上一次滤波输出的指针（首次可传入 NULL 或指向 0 来表示未初始化）
// alpha: 低通系数（0~1，越大响应越快）
float low_pass_filter(float input, float *state, float alpha)
{
    if (alpha <= 0.0f)
    {
        return input; // 无滤波
    }
    if (alpha >= 1.0f)
    {
        if (state)
            *state = input;
        return input;
    }

    if (state == NULL)
    {
        // 无状态，直接返回输入
        return input;
    }

    // 首次初始化
    if (*state == 0.0f)
    {
        *state = input;
        return *state;
    }

    // y[n] = (1-alpha)*y[n-1] + alpha*x[n]
    *state = (*state) * (1.0f - alpha) + input * alpha;
    return *state;
}

// 以固定步进值向目标移动（不越界）
// current: 当前值
// target: 目标值
// step:  每次允许的最大小幅度（正数）
int16 step_towards_int16(int16 current, int16 target, int16 step)
{
    if (current == target || step == 0)
        return current;

    if (current < target)
    {
        int16 next = current + step;
        if (next > target)
            return target;
        return next;
    }
    else
    {
        // current > target
        if (current > step)
        {
            int16 next = current - step;
            if (next < target)
                return target;
            return next;
        }
        else
        {
            return target;
        }
    }
}
