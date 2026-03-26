#ifndef _MY_DRIVER_H_
#define _MY_DRIVER_H_
 
extern float angle_left_speed;
extern float angle_right_speed;
extern float left_speed;
extern float right_speed;
extern float Reality_speed;
extern float target_left_outspeed;
extern float target_right_outspeed;
extern float Servo_height;
extern uint32 system_count;

void driver_motor_servo(float left_speed_xing, float right_speed_xing);
void motor_software_enable(void);

#endif