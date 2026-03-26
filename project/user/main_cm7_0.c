/*********************************************************************************************************************
* CYT4BB Opensourec Library 即（ CYT4BB 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 CYT4BB 开源库的一部分
*
* CYT4BB 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          main_cm7_0
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          IAR 9.40.1
* 适用平台          CYT4BB
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2024-1-4       pudding            first version
********************************************************************************************************************/

#include "zf_common_headfile.h"
// 打开新的工程或者工程移动了位置务必执行以下操作
// 第一步 关闭上面所有打开的文件
// 第二步 project->clean  等待下方进度条走完

// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设

// **************************** 代码区域 ****************************

float left_cm_ticks=0;
int32_t left_cm=0;

int main(void)
{
   clock_init(SYSTEM_CLOCK_250M); 	    // 时钟配置及系统初始化<务必保留>
   debug_init();                       // 调试串口信息初始化
   // 此处编写用户代码 例如外设初始化代码等
   all_init();
   // 此处编写用户代码 例如外设初始化代码等
   while(true)
   {
      // 此处编写需要循环执行的代码
      // 获取本次循环前进的厘米数
      left_cm = left_cm+Update_Wheel_Pulses(&wheel_left, motor_value.receive_left_speed_data);
//      int32_t right_cm_ticks = Update_Wheel_Pulses(&wheel_right, -motor_value.receive_right_speed_data);
      left_cm_ticks = 0.008*left_cm;
      //*惯导主函数代码
      // --- 路径记忆 ---
      if (road_memery_finish_Plus_flag == 0 && road_memery_start_Plus_flag == 1)
      {
         if (left_cm_ticks > 1.0) // 如果左轮前进了至少1cm
         {
            for (int i = 0; i < left_cm_ticks; ++i)
            {
               // 为每一厘米调用一次路径记录函数
               // Distance_Get_Plus 内部会处理 NUM_L_Plus++, X/Y 更新和存储
               Distance_Get_Plus();
               // 检查记录函数是否因为数组满了而设置了完成标志
               if (road_memery_finish_Plus_flag == 1)
               {
                  printf("Path recording finished (array full).\n");
                  break; // 如果满了，停止处理本次剩余的ticks
               }
            }
         }
      }
      // --- 存储与加载 ---
      if (flash_flag_Plus == 1)
      {
        flash_road_memery_store_Plus(); // 存储路径数据
      }
      if (flash_flag_Plus == 2)
      {
        flash_road_memery_get_Plus(); // 取出路径数据
      }
      // --- 路径复现 ---
      if (road_recurrent_Plus_flag == 1)
      {
        if (left_cm_ticks > 1.0) // 如果左轮前进了至少1cm
        {
            // 1. 更新全局位置 X, Y (基于左轮前进的总距离)
            // 注意: pure_pursuit_control 内部已不再更新 X, Y
            float total_distance_this_cycle = (float)left_cm_ticks * 1.0f; // distance 通常是 1.0f
            X += total_distance_this_cycle * (-sinf(yaw));
            Y += total_distance_this_cycle * cosf(yaw);

            // 2. 更新总距离计数器 (如果需要的话)
            NUM_L_Plus += left_cm_ticks;

            // 3. 调用一次纯跟踪控制，计算转向误差
            // 它会使用更新后的 X, Y 来查找预瞄点并计算误差
            err_guandao_plus = -pure_pursuit_control();
        }
         // 暂时不用
         // 如果 left_cm_ticks == 0 (即小车本周期未前进)，是否仍需计算转向误差？
         // 如果需要即使静止也要调整方向，可以在这里加一个 else 分支调用 pure_pursuit_control()
         // else {
         //    err_guandao_plus = -pure_pursuit_control();
         // }
      }
   printf("%.2f,%.2f,%d,%d\r\n", left_cm_ticks,acc_y_speed,imu660ra_acc_y,motor_value.receive_left_speed_data);
   my_oled_display();
   system_delay_ms(10);
   // 此处编写需要循环执行的代码
   }
}

// **************************** 代码区域 ****************************
