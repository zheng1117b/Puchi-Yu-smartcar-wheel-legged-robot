#ifndef _FILTER_ALGORITHM_H_
#define _FILTER_ALGORITHM_H_
#include "zf_common_headfile.h"

int16 amplitude_limiting_filter(int16 data, int16 max, int16 min);

typedef struct {
	float output_value;
	float acc_temp;
	float gyro_temp;
	float angle_temp;
} complementary_filter_state_t;
float first_order_complementary_filtering(float gyro_raw_data,float acc_raw_data,float gyro_ration,float acc_ration,float call_cycle);
float first_order_complementary_filtering_state(complementary_filter_state_t *state, float gyro_raw_data, float acc_raw_data, float gyro_ration, float acc_ration, float call_cycle);

// 简单一阶低通滤波
// input: 当前输入值
// state: 指向上一次滤波输出的指针（首次可传入 NULL 或指向 0 来表示未初始化）
// alpha: 低通系数（0~1，越大响应越快）
float low_pass_filter(float input, float *state, float alpha);

// 以固定步进值向目标移动（不越界）
// current: 当前值
// target: 目标值
// step:  每次允许的最大小幅度（正数）
int16 step_towards_int16(int16 current, int16 target, int16 step);

#endif