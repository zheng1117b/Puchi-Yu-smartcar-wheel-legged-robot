#include "zf_common_headfile.h"
int32 cmd_x = 0;
int32 cmd_y = 0;
int32 zhuan_su = 0;

/* ---------------- 航向角闭环 ---------------- */
float yaw_target   = 0.0f;      // 航向角目标（度）
uint8 heading_lock = 0;         // 1 = 航向闭环使能

#define YAW_TURN_SIGN   (-1.0f)     // 输出极性：zhuan_su 负=左转、正=右转（反了改成 +1.0f）
#define YAW_DEADBAND    (1.0f)      // 航向到位死区（度）：停车后误差小于它才退出闭环

/* 角度规整到 [-180, 180]，避免 atan2 的 ±180 跳变造成猛打方向 */
float wrap180(float a)
{
    while(a >  180.0f) a -= 360.0f;
    while(a < -180.0f) a += 360.0f;
    return a;
}

void all_init(void)
{
    /* 初始化 GNSS */
//    gnss_init(TAU1201);                         // 初始化 GNSS 模块
    /* 初始化屏幕 */
//    ips114_init();                              // 初始化 IPS114 屏幕
    /* 初始化无线模块 */
    my_wifi_spi_init();
    /* 初始化无刷驱动串口通讯 */
    small_driver_uart_init();		          // 初始化驱动通讯,获取速度功能
    /* 初始化 IMU */
    imu660ra_init();
    EKF_Init();
    Frame_init();
    Send_Enable();                            // 初始化 IMU

    flash_init();
    /* 初始化 PIT */
    pit_ms_init(PIT_CH0,1);                   // PIT0 通道0 初始化 1ms周期中断
    /* 初始化 PID 控制器 */
    PID_All_Init();                           // PID 控制器初始化
    /* 初始化舵机 */
    servo_motor_init();
}

uint32 system_count = 0;    // 系统计数值
float angle_left_speed = 0.0f;
float angle_right_speed = 0.0f;
// **************************** PIT中断回调函数 ****************************
void pit0_callback(void)       // 定时器通道 0 中断回调函数      
{
//        // WIFI SPI 配置函数
//    my_wifi_spi_set();
//    // IMU 数据更新函数
//    my_imu_update();
//----------------------一阶互补滤波----------------------    
    // if(system_count%20==0)
    // {
    //     Reality_speed = (motor_value.receive_left_speed_data-motor_value.receive_right_speed_data)/2;
        
    //     target_left_outspeed = Positional_PD_Compute(&motor_speed_pid, 0, Reality_speed);
    //     target_right_outspeed = Positional_PD_Compute(&motor_speed_pid, 0, Reality_speed);
    // }
    // // IMU滤波 每5系统一次
    // if(system_count%5==0)
    // {
    //   imu_filter_reset();           // IMU 滤波初始化函数
    //   angle_left_speed = Positional_PD_Compute(&motor_angle_pid, 0, -(int16)imu660ra_x); // 角度环串PID计算函数
    //   angle_right_speed = Positional_PD_Compute(&motor_angle_pid, 0, -(int16)imu660ra_x);
    //   Servo_height = Incremental_PI_Compute(&steering_angle_pid, 0, -(int16)imu660ra_y);

    // }
    // // 左右轮速环串PID计算函数
    // left_speed = Positional_PD_Compute(&motor_angular_velocity_pid, angle_left_speed, (int16)gyro_x);
    // right_speed = Positional_PD_Compute(&motor_angular_velocity_pid, angle_right_speed, (int16)gyro_x);

//----------------------EKF滤波----------------------    
    // IMU 数据更新函数
    my_imu_update();
    EKF_UpData();
    ekf_update();           // IMU 滤波初始化函数
 if(system_count<4000)
 {
    driver_motor_servo(0, 0);   // 电机占空比输出
 }     
 else
 {
    if(system_count%20==0)
    {
        Reality_speed = (motor_value.receive_left_speed_data - motor_value.receive_right_speed_data) / 2.0f;

        target_left_outspeed = Positional_PD_Compute(&motor_speed_pid, cmd_x,Reality_speed);
        target_right_outspeed = Positional_PD_Compute(&motor_speed_pid, cmd_y,Reality_speed);
    }
    // IMU滤波 每5系统一次
    if(system_count%5==0)
    {
    angle_left_speed = Positional_PD_Compute(&motor_angle_pid, 7.0f, pitch); // 角度环串PID计算函数
    angle_right_speed = Positional_PD_Compute(&motor_angle_pid, 7.0f, pitch);
    Servo_height = Incremental_PI_Compute(&steering_angle_pid, 5, roll);
    motor_software_enable(); // 软件使能，允许电机运行

    /* ---- 航向角闭环：产生转向差速 zhuan_su ---- */
    if(heading_lock)
    {
        // 误差先规整到 ±180 再送 PD（setpoint 取 yaw+规整误差，等价于用规整后的误差做 PD）
        float err = wrap180(yaw_target - yaw);

        zhuan_su = (int32)(YAW_TURN_SIGN * Positional_PD_Compute(&heading_pid, yaw + err, yaw));

        // 已停车(cmd 全 0)且转到目标附近 → 退出闭环，避免停车时跟扰动较劲
        if(cmd_x == 0 && cmd_y == 0 && fabsf(err) < YAW_DEADBAND)
        {
            heading_lock = 0;
            zhuan_su = 0;
        }
    }
    else
    {
        zhuan_su = 0;
    }
    }
    // 左右轮速环串PID计算函数
    left_speed = Positional_PD_Compute(&motor_angular_velocity_pid, angle_left_speed, gyro_x);
    right_speed = Positional_PD_Compute(&motor_angular_velocity_pid, angle_right_speed, gyro_x);
    
    // 驱动舵机与电机
    driver_motor_servo(left_speed+zhuan_su,right_speed-zhuan_su);

 }

}