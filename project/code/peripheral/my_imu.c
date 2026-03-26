#include "zf_common_headfile.h"

uint8_t gyro_zero_flag = 0, acc_zero_flag=0; // 零飘标定完成标志位初始化

volatile float acc_x, acc_y, acc_z;                  // 加速度原始数据
volatile float gyro_x, gyro_y, gyro_z;               // 角速度原始数据

volatile float imu660ra_x, imu660ra_y, imu660ra_z;   // 滤波输出数值

volatile float pitch, roll, yaw;                     // 欧拉角

volatile float acc_y_speed = 0;      // 实时小车实际速度初始化
volatile float acc_last = 0;         // 中值积分加速度前后状态初始化
volatile float acc_now = 0;          // 中值积分加速度前后状态初始化

acc_zero_paramTypedef acc_zero_param;      // 零飘参数

// 每个轴使用独立的互补滤波状态，避免内部静态状态互相干扰
complementary_filter_state_t imu_x_filter_state;
complementary_filter_state_t imu_y_filter_state;

volatile acc_paramTypedef acc_param = {
    .acc_x = 0,
    .acc_y = 0,
    .acc_z = 0}; // 加速度计

/* IMU 数据更新函数
 * 获取 IMU660RA 的加速度和角速度数据，并进行滤波处理
 */
void my_imu_update(void)
{
    imu660ra_get_acc();     // 获取 imu660ra 的加速度测量数值
    imu660ra_get_gyro();    // 获取 imu660ra 的角速度测量数值

    acc_x = imu660ra_acc_x;
    acc_y = imu660ra_acc_y;     //前后俯仰看的轴
    acc_z = imu660ra_acc_z;

    gyro_x = imu660ra_gyro_x;
    gyro_y = imu660ra_gyro_y - 4.0f; // 角速度 Y 轴有一个偏置
    gyro_z = imu660ra_gyro_z;

    // 死区处理
    if(gyro_x > -5 && gyro_x < 5) gyro_x = 0.0f;
    if(gyro_y > -5 && gyro_y < 5) gyro_y = 0.0f;
    if(gyro_z > -5 && gyro_z < 5) gyro_z = 0.0f;
    
    
//    printf("%.2f,%.2f,%d\r\n", gyro_x, gyro_y, imu660ra_gyro_x);

}

void imu_filter_reset(void)
{
//    my_imu_update();
  
    imu660ra_x = first_order_complementary_filtering_state(&imu_x_filter_state, -gyro_x, acc_y, 4, 4, 0.005) + 400; //零点
    imu660ra_y = first_order_complementary_filtering_state(&imu_y_filter_state,  gyro_y, acc_x, 4, 4, 0.005);
    
}

void ekf_update(void)
{
    if(euler_angle.roll<0)
    {
      pitch=euler_angle.roll+180;
    }
    else if(euler_angle.roll>0)
    {
      pitch=euler_angle.roll-180;
    }
    else
    {
      pitch=0;
    }

    roll = euler_angle.pitch + 3;
    yaw = euler_angle.yaw;
}

void acc_zero_param_init(void)
{

    acc_zero_param.Xdata = 0;
    acc_zero_param.Ydata = 0; // 零飘参数
    acc_zero_param.Zdata = 0;
    for (uint16_t i = 0; i < 100; i++)
    {
        imu660ra_get_acc();
        acc_zero_param.Xdata += imu660ra_acc_x;
        acc_zero_param.Ydata += imu660ra_acc_y;
        acc_zero_param.Zdata += imu660ra_acc_z;
        system_delay_ms(5);
    }
    acc_zero_param.Xdata /= 100;
    acc_zero_param.Ydata /= 100;
    acc_zero_param.Zdata /= 100;
    acc_zero_flag = 1; // 零飘标定完成,大概需要1s左右
}

// 单位转化为度数
void acc_transform_value(void)
{
    acc_param.acc_x = imu660ra_acc_transition((float)imu660ra_acc_x - acc_zero_param.Xdata);
    acc_param.acc_y = imu660ra_acc_transition((float)imu660ra_acc_y - acc_zero_param.Ydata);
    acc_param.acc_z = imu660ra_acc_transition((float)imu660ra_acc_z - acc_zero_param.Zdata);
    // 转为实际物理值，单位m^2/s
}

// 中值积分算速度
void acc_y_integral(void)
{

    if (fabsf(acc_param.acc_y) < 50.0f)
        acc_param.acc_y = 0;

    /* 低通滤波处理数据，系数0.32 */
    static float lpf_val = 0.0f;                       // 滤波状态
    lpf_val += (acc_param.acc_y - lpf_val) * 0.32f;
    acc_param.acc_y = lpf_val;

    acc_now = acc_param.acc_y;
    acc_y_speed += (acc_last + acc_now) / 2 * 0.005*0.01; // 中值积分法

    acc_last = acc_now;

  
}
