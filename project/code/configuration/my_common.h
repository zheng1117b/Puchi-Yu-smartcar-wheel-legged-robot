#ifndef _MY_COMMON_H_
#define _MY_COMMON_H_
#include "zf_common_headfile.h"
extern uint32 system_count;

/* ---- WASD 遥控 + 航向角闭环 对外接口 ---- */
extern int32 cmd_x;         // 左轮目标速度（进速度环 → 腿部舵机，负责平移）
extern int32 cmd_y;         // 右轮目标速度
extern int32 zhuan_su;      // 转向差速输出（由航向环产生）
extern float yaw_target;    // 航向角目标（度）
extern uint8 heading_lock;  // 1 = 航向闭环使能

float wrap180(float a);     // 角度规整到 [-180, 180]

void all_init(void);
void pit0_callback(void);

#endif
