#include "zf_common_headfile.h"

uint32 servo1_duty = 4500;// 左前舵机中值，数值越小底盘越低，最低3500
uint32 servo2_duty = 4500;// 右后舵机中值，数值越小底盘越低，最低3500
uint32 servo3_duty = 4500;// 右前舵机中值，数值越大底盘越低，最低5700
uint32 servo4_duty = 4500;// 左后舵机中值，数值越大底盘越低，最低5700

// 运行标志位：0=电机锁定（安全），1=允许运行
// 默认锁定，待初始化并确认安全后由软件显式解锁
int16 run_falg = 0;

// 使用浮点类型提高精度
float left_speed = 0.0f;
float right_speed = 0.0f;
float Reality_speed = 0.0f;
float target_left_outspeed = 0.0f;
float target_right_outspeed = 0.0f;
float Servo_height = 0.0f;

// 软件使能
void motor_software_enable(void)
{
   run_falg = 1;
}

/*
*  设置电机占空比和舵机角度
*  参数：left_speed, right_speed：电机速度值
*/
void driver_motor_servo(float left_speed_xing, float right_speed_xing)
{
   
   if(run_falg) // run_falg == 1，运行状态
   {
      if(imu660ra_x > 2000||imu660ra_x < -2000)
      {
         run_falg = 0;
      }

       // 将浮点速度转换为驱动占空比（范围限制并取整）
       float dl = -left_speed_xing;
       float dr = right_speed_xing;
       // 增加启动阶段的输出限制
       static uint32_t start_time = 0;
       if (start_time == 0) 
       {
           start_time = system_count;
       }
       
       // 启动后2秒内限制最大输出
       if (system_count - start_time < 2000) 
       {
           float max_output = 500.0f; // 启动阶段最大输出
           if (dl > max_output) dl = max_output; 
           if (dl < -max_output) dl = -max_output;
           if (dr > max_output) dr = max_output; 
           if (dr < -max_output) dr = -max_output;
       } 
       else 
       {
           // 正常运行时的限制
           if (dl > 4000.0f) dl = 4000.0f; 
           if (dl < -4000.0f) dl = -4000.0f;
           if (dr > 4000.0f) dr = 4000.0f; 
           if (dr < -4000.0f) dr = -4000.0f;
       }
       
       int16 dutyL = (int16)dl;
       int16 dutyR = (int16)dr;

       small_driver_set_duty(dutyL, dutyR);   // 电机占空比输出

//       // 舵机占空比由 servo_motor_set_angle 内部再限幅，这里按整数传入
//      float tmp1 = target_left_outspeed + Servo_height;
//      float tmp2 = target_left_outspeed - Servo_height;
//      float tmp3 = target_right_outspeed + Servo_height;
//      float tmp4 = -target_right_outspeed + Servo_height;
//      int16 s1 = (int16)((int32)servo1_duty + (int32)(tmp1 >= 0.0f ? (tmp1 + 0.5f) : (tmp1 - 0.5f)));
//      int16 s2 = (int16)((int32)servo2_duty + (int32)(tmp2 >= 0.0f ? (tmp2 + 0.5f) : (tmp2 - 0.5f)));
//      int16 s3 = (int16)((int32)servo3_duty - (int32)(tmp3 >= 0.0f ? (tmp3 + 0.5f) : (tmp3 - 0.5f)));
//      int16 s4 = (int16)((int32)servo4_duty + (int32)(tmp4 >= 0.0f ? (tmp4 + 0.5f) : (tmp4 - 0.5f)));

       servo_motor_set_angle(1, (int16)(servo1_duty - 1.5*target_left_outspeed - Servo_height));
       servo_motor_set_angle(2, (int16)(servo2_duty + 1.5*target_left_outspeed + Servo_height));
       servo_motor_set_angle(3, (int16)(servo3_duty + 1.5*target_right_outspeed - Servo_height));
       servo_motor_set_angle(4, (int16)(servo4_duty - 1.5*target_right_outspeed + Servo_height));
//         pwm_set_duty(SERVO_MOTOR_PWM1,4300);
//      servo_motor_set_angle(1, servo1_duty);  
//      servo_motor_set_angle(2, servo2_duty);  
//      servo_motor_set_angle(3, servo3_duty);  
//      servo_motor_set_angle(4, servo4_duty); 
      
   }
    else        // run_falg == 0，停止状态         
    {
       small_driver_set_duty(0, 0);   // 电机占空比输出

       servo_motor_set_angle(1, servo1_duty); 
       servo_motor_set_angle(2, servo2_duty);  
       servo_motor_set_angle(3, servo3_duty);  
       servo_motor_set_angle(4, servo4_duty);  
    }

}
