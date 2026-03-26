#include "my_servo_driver.h"
#include "../../project/code/algorithm/filter_algorithm.h"

/* 舵机初始化 
*  初始化四个舵机对应的 PWM 通道，设置频率为 SERVO_MOTOR_FREQ
*  初始占空比为 4650（对应腿部水平状态）
*  参数：无
*  返回值：无
*/
void servo_motor_init(void)
{
    // 初始化舵机对应的 PWM 通道
    pwm_init(SERVO_MOTOR_PWM1, SERVO_MOTOR_FREQ, 4650);
    pwm_init(SERVO_MOTOR_PWM2, SERVO_MOTOR_FREQ, 4650);
    pwm_init(SERVO_MOTOR_PWM3, SERVO_MOTOR_FREQ, 4650);
    pwm_init(SERVO_MOTOR_PWM4, SERVO_MOTOR_FREQ, 4650);
}
/*
*  设置舵机角度
*  参数：servo_num - 舵机编号（1~4），duty - 占空比
*  返回值：无
*  注意：占空比范围应在 3000 到 6000 之间,占空比越小底盘越低
*/
void servo_motor_set_angle(uint8 servo_num, int16 duty)
{
    // 静态状态：每个舵机的滤波状态与当前应用的占空比（步进值）
    static float servo_filtered[4] = {4650.0f, 4650.0f, 4650.0f, 4650.0f};
    static int16 servo_applied[4] = {4650, 4650, 4650, 4650};
    static uint8 inited = 0;

    if (!inited)
    {
        // 第一次调用时，可根据需要初始化（目前使用默认值 4650）
        inited = 1;
    }

    if (servo_num < 1 || servo_num > 4)
        return; // 无效编号

    uint8 idx = servo_num - 1;

    // 占空比限幅
    duty = amplitude_limiting_filter(duty, 6000, 3200);

    // 先对 duty 做低通滤波，alpha 可根据需要调整
    float filtered = low_pass_filter((float)duty, &servo_filtered[idx], 0.10f);

    // 将滤波结果转为目标占空比（四舍五入）
    int16 target = (int16)(filtered + 0.5f);

    // 以步进值 10 向目标移动，保证占空比只做步进式变化
    servo_applied[idx] = step_towards_int16(servo_applied[idx], target, 10);

    // 设置对应舵机的占空比
    switch (servo_num)
    {
        case 1:
            pwm_set_duty(SERVO_MOTOR_PWM1, servo_applied[idx]);
            break;
        case 2:
            pwm_set_duty(SERVO_MOTOR_PWM2, servo_applied[idx]);
            break;
        case 3:
            pwm_set_duty(SERVO_MOTOR_PWM3, servo_applied[idx]);
            break;
        case 4:
            pwm_set_duty(SERVO_MOTOR_PWM4, servo_applied[idx]);
            break;
        default:
            // 无效的舵机编号
            break;
    }
}
