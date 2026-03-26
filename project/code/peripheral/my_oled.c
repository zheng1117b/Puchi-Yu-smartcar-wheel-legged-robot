#include "zf_common_headfile.h"

void my_oled_display(void)
{
    ips114_show_uint(   0, 16*1, gnss.time.hour, 2);
    ips114_show_uint(  80, 16*1, gnss.time.minute, 2);
    ips114_show_uint( 160, 16*1, gnss.time.second, 2);

    ips114_show_uint(   0, 16*2, gnss.state, 5);
    ips114_show_float(120, 16*2, gnss.latitude, 4, 6);
    ips114_show_float(  0, 16*3, gnss.longitude, 4, 6);
    ips114_show_float(120, 16*3, gnss.speed, 4, 6);
    ips114_show_float(  0, 16*4, gnss.direction, 4, 6);
    ips114_show_uint( 120, 16*4, gnss.satellite_used, 5);
    ips114_show_float(  0, 16*5, gnss.height, 4, 6);
    
    // ekf_update();           // IMU ??????
    // printf("%.2f,%.2f,%d,%.2f\r\n", roll,pitch,imu660ra_acc_z,Servo_height);

}
