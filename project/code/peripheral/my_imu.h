#ifndef _MY_IMU_H_
#define _MY_IMU_H_

#define pi (3.14f)

typedef struct
{
    float Xdata;
    float Ydata;
    float Zdata;
} acc_zero_paramTypedef; // 零飘参数；

typedef struct
{
    float acc_x;
    float acc_y;
    float acc_z;
} acc_paramTypedef; // 加速度计

extern volatile float imu660ra_x, imu660ra_y, imu660ra_z;
extern volatile float gyro_x, gyro_y, gyro_z; // 角速度原始数据
extern volatile float acc_x, acc_y, acc_z;    // 加速度原始数据
extern volatile float pitch, roll, yaw;
extern volatile float acc_y_speed;

void my_imu_update(void);
void imu_filter_reset(void);
void ekf_update(void);

#endif