#ifndef MY_GUANDAO_H_
#define MY_GUANDAO_H_
#include "zf_common_headfile.h"

extern uint8_t road_memery_finish_Plus_flag; // 路径记忆完成标志位
extern uint8_t road_memery_start_Plus_flag;  // 路径记忆开始标志位
extern uint8_t road_recurrent_Plus_flag;     // 路径复现标志位
extern uint16_t road_destination;            // 路径终点

typedef struct
{
    volatile int32_t total_pulses;       // 累计脉冲数（可能为负，表示反向转动）
    volatile int32_t last_total_pulses;  // 上一次的累计脉冲数，用于检测跨阈值
    volatile int16_t encoder_last;       // 上一次编码器值（用于Update_Wheel_Pulses）
    volatile int16_t encoder_prev_speed; // 速度计算基准值（用于Get_Wheel_Speed）
    const int32_t target_pulses;         // 虚拟清零阈值（常量，初始化后不可修改）
} WheelData;

extern volatile int16 err_guandao_plus;
extern volatile float e_lat;
extern uint16_t NUM_L_Plus, NUM_R_Plus;
extern volatile float X, Y;
extern float X_Memery_Plus[FLASH_PAGE_LENGTH * 6];
extern float Y_Memery_Plus[FLASH_PAGE_LENGTH * 6];
extern float X_Memery_Store_Plus[FLASH_PAGE_LENGTH * 6];
extern float Y_Memery_Store_Plus[FLASH_PAGE_LENGTH * 6];

int32_t Update_Wheel_Pulses(WheelData *wheel, int16_t current_encoder);

// 声明左右轮实例，以便其他文件使用
extern WheelData wheel_left;
extern WheelData wheel_right;

// 路径记忆与复现功能函数
void Distance_Get_Plus(void);
void flash_road_memery_store_Plus(void);
void flash_road_memery_get_Plus(void);

// 纯跟踪控制算法
int16_t pure_pursuit_control(void);

#endif /* MY_GUANDAO_H_ */
