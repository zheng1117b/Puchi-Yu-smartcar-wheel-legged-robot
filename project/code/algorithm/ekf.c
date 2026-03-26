#include "zf_common_headfile.h"



matrix_t exf_x;
matrix_t error;
EulerAngles euler_angle;
imu_t imu_data = {0, 0, 0, 0, 0, 0};
matrix_type r_yz = 0.001f;

const matrix_type q[4][4] = {{0.005, 0, 0, 0}, {0, 0.005, 0, 0}, {0, 0, 0.005, 0}, {0, 0, 0, 0.005}};
// 减小加速度观测噪声，使加速度观测对姿态修正有更明显影响（尤其是roll/pitch）
const matrix_type r[3][3] = {{10000, 0, 0}, {0, 10000, 0}, {0, 0, 10000}};
const matrix_type p[4][4] = {{1000000, 0, 0, 0}, {0, 1000000, 0, 0}, {0, 0, 1000000, 0}, {0, 0, 0, 1000000}};
const matrix_type ekf[4] = {1, 0, 0, 0};

static matrix_t Q;
static matrix_t R;
static matrix_t P;

// 在线陀螺偏置估计（简单静止检测与低通更新）
static float gyro_bias_x = 0.0f;
static float gyro_bias_y = 0.0f;
static float gyro_bias_z = 0.0f;
static const float bias_alpha = 0.02f; // 静止时偏置更新速率（可调整）


void EKF_Init(void)
{
	Matrix_From_Array(&exf_x, (const matrix_type*)ekf, 4, 1);
	Matrix_From_Array(&Q, (const matrix_type*)q, 4, 4);
	Matrix_From_Array(&R, (const matrix_type*)r, 3, 3);
	Matrix_From_Array(&P, (const matrix_type*)p, 4, 4);
}




static inline void quaternion_to_euler(void)
{
    float q0 = (exf_x.data[0][0]);
    float q1 = (exf_x.data[1][0]);
    float q2 = (exf_x.data[2][0]);
    float q3 = (exf_x.data[3][0]);

    euler_angle.pitch = asin(-2 * q1 * q3 + 2 * q0 * q2) * DEG_TO_RAD;                                  // pitch
    euler_angle.roll = atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2 * q2 + 1) * DEG_TO_RAD;   // roll
    euler_angle.yaw = atan2(2 * q1 * q2 + 2 * q0 * q3, -2 * q2 * q2 - 2 * q3 * q3 + 1) * DEG_TO_RAD;    // yaw

}




static int16 imu660ra_acc_x_l = 0;
static int16 imu660ra_acc_y_l = 0;
static int16 imu660ra_acc_z_l = 0;

void imu_get_values(void)
{
    imu660ra_get_gyro();
    imu660ra_get_acc();

    //一阶低通滤波，单位g/s
    imu_data.acc_x = K * imu660ra_acc_x + (1 - K) * imu660ra_acc_x_l;
    imu_data.acc_y = K * imu660ra_acc_y + (1 - K) * imu660ra_acc_y_l;
    imu_data.acc_z = K * imu660ra_acc_z + (1 - K) * imu660ra_acc_z_l;
    imu660ra_acc_x_l = (int16)imu_data.acc_x;
    imu660ra_acc_y_l = (int16)imu_data.acc_y;
    imu660ra_acc_z_l = (int16)imu_data.acc_z;

    // 死区处理
    if(imu660ra_gyro_x > -5 && imu660ra_gyro_x < 5) imu660ra_gyro_x = 0.0f;
    if(imu660ra_gyro_y > -5 && imu660ra_gyro_y < 5) imu660ra_gyro_y = 0.0f;
    if(imu660ra_gyro_z > -5 && imu660ra_gyro_z < 5) imu660ra_gyro_z = 0.0f;
    
    //陀螺仪角度转弧度
    imu_data.gyro_x = imu660ra_gyro_x * PI / 180 / 16.384f;
    imu_data.gyro_y  = (imu660ra_gyro_y-5) * PI / 180 / 16.384f;
    imu_data.gyro_z = imu660ra_gyro_z * PI / 180 / 16.384f;   
}





void EKF_UpData(void)
{

    float gx, gy, gz;
    imu_get_values();
    // 读取原始角速度（弧度/s）
    float raw_gx = imu_data.gyro_x;
    float raw_gy = imu_data.gyro_y;
    float raw_gz = imu_data.gyro_z;

    // 简单静止检测：加速度模长接近1g且陀螺波动很小时认为静止
    float acc_mag = sqrtf(imu_data.acc_x * imu_data.acc_x + imu_data.acc_y * imu_data.acc_y + imu_data.acc_z * imu_data.acc_z);
    const float ACC_STATIC_TH = 0.08f; // g 单位阈值，可调
    const float GYRO_STATIC_TH = 0.02f; // rad/s 阈值，可调 (~1.15 deg/s)

    if (fabsf(acc_mag - 1.0f) < ACC_STATIC_TH && fabsf(raw_gx) < GYRO_STATIC_TH && fabsf(raw_gy) < GYRO_STATIC_TH && fabsf(raw_gz) < GYRO_STATIC_TH)
    {
        // 在静止时用一阶低通估计陀螺偏置
        gyro_bias_x = (1.0f - bias_alpha) * gyro_bias_x + bias_alpha * raw_gx;
        gyro_bias_y = (1.0f - bias_alpha) * gyro_bias_y + bias_alpha * raw_gy;
        gyro_bias_z = (1.0f - bias_alpha) * gyro_bias_z + bias_alpha * raw_gz;
    }

    // 从陀螺读数中减去偏置
    gx = raw_gx - gyro_bias_x;
    gy = raw_gy - gyro_bias_y;
    gz = raw_gz - gyro_bias_z;

    matrix_t Z;

    Matrix_Init(&Z, 3, 1);

    Z.data[0][0] = (matrix_type)imu_data.acc_x;
    Z.data[1][0] = (matrix_type)imu_data.acc_y;
    Z.data[2][0] = (matrix_type)imu_data.acc_z;

    normalize_vector(&Z);

    matrix_type f[4][4]= {{1, -0.5f * gx * dt, -0.5f * gy * dt, -0.5f * gz * dt},
                          {0.5f * gx * dt, 1, 0.5f * gz * dt, -0.5f * gy * dt},
                          {0.5f * gy * dt, -0.5f * gz * dt, 1, 0.5f * gx * dt},
                          {0.5f * gz * dt, 0.5f * gy * dt, -0.5f * gx * dt, 1}};

    matrix_t F,FT;
    Matrix_From_Array(&F, (const matrix_type*)f, 4, 4);
    FT = Matrix_Transpose(&F);

    exf_x = multiply_matrices(&F, &exf_x);  //X = F * X;
    normalize_vector(&exf_x);

    float q0 = (exf_x.data[0][0]);
    float q1 = (exf_x.data[1][0]);
    float q2 = (exf_x.data[2][0]);
    float q3 = (exf_x.data[3][0]);

    matrix_type h[3][4]={{-2 * q2, 2 * q3, -2 * q0, 2 * q1},
					     {2 * q1, 2 * q0, 2 * q3, 2 * q2},
					     {2 * q0, -2 * q1, -2 * q2, 2 * q3}};

    matrix_t H, HT;
    Matrix_From_Array(&H, (const matrix_type*)h, 3, 4);
    HT = Matrix_Transpose(&H);
    matrix_t PK_;

    //PK_ = F * P(K - 1) * FT + Q;
    PK_ = multiply_matrices(&F, &P);       //F * P;
    PK_ = multiply_matrices(&PK_, &FT);    //F * P * FT;
    P = add_matrices(&PK_, &Q);            //F * P * FT + Q;


    //DK_ = H * PK_ * HT + R;
    matrix_t DK, invDK;
    DK = multiply_matrices(&H, &P);
    DK = multiply_matrices(&DK, &HT);
    DK = add_matrices(&DK, &R);

    if(inverse_matrix(&DK, &invDK))
    {
    	quaternion_to_euler();
    	return;
    }

    //ek = Z - H * X;
    matrix_t EK, EKT;
    EK = multiply_matrices(&H, &exf_x);     //H * X;
    EK = subtract_matrices(&Z, &EK);        //Z - HX;
    EKT = Matrix_Transpose(&EK);

    //r = EKT * invDK * EK;
    error = multiply_matrices(&EKT, &invDK);
    error = multiply_matrices(&error, &EK);

    if(error.data[0][0] > r_yz)
    {
    	quaternion_to_euler();
    	return;
    }

    //Kk = M * P * HT * invDK;
    matrix_t Kk;
    Kk = multiply_matrices(&P, &HT);
    Kk = multiply_matrices(&Kk, &invDK);

    //X = X_ + Kk * Ek;
    matrix_t temp;
    temp = multiply_matrices(&Kk, &EK);
    exf_x = add_matrices(&exf_x, &temp);
    normalize_vector(&exf_x);

    //P = (I - Kk * H) * PK_;
    matrix_t I;
    Matrix_Identity(&I, 4);
    temp = multiply_matrices(&Kk, &H);
    temp = subtract_matrices(&I, &temp);
    P = multiply_matrices(&temp, &P);
	quaternion_to_euler();
	//printf("%f,%f,%f\n",dt,euler_angle.pitch,euler_angle.roll);
}
