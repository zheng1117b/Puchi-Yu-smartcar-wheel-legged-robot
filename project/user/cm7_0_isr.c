/*********************************************************************************************************************
* CYT4BB Opensourec Library （CYT4BB 开源库）是一个基于官方 SDK 接口的单片机开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 CYT4BB 开源库的一部分
*
* CYT4BB 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License）GNU通用公共许可证条款
* 或 GPL 的第3版（即 GPL3.0），或（您选择的）任何后来版本，对本库重新发布和/或修改
*
* 我们对开源库的分发希望能发挥作用，但未对其作任何保证
* 甚至没有关于适销性或特定用途的适用性的暗示保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参见 <https://www.gnu.org/licenses/ >
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可协议 因此禁止用于商业用途
* 用于商业用途请使用 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中的许可
* 或者使用 libraries 文件夹下 本文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时请保留逐飞科技的版权信息并注明修改内容
*
* 文件名称          cm7_0_isr
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹中 version 文件 版本说明
* 适用环境          IAR 9.40.1
* 适用平台          CYT4BB
* 店铺链接          https://seekfree.taobao.com/ 
*
* 修改记录
* 日期              作者                备注
* 2024-1-9      pudding            first version
* 2024-5-14     pudding            新增12号pit定时中断 仅用于注释说明
********************************************************************************************************************/

#include "zf_common_headfile.h"
#include "my_common.h"


// **************************** PIT中断函数 ****************************
void pit0_ch0_isr()                     // 定时器通道 0 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH0);
    
    system_count++;
    
    pit0_callback();            // PIT0 通道0 中断回调函数


}

void pit0_ch1_isr()                     // 定时器通道 1 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH1);
    
}

void pit0_ch2_isr()                     // 定时器通道 2 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH2);
    
}

void pit0_ch10_isr()                    // 定时器通道 10 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH10);
    
}

void pit0_ch11_isr()                    // 定时器通道 11 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH11);
    
}

void pit0_ch12_isr()                    // 定时器通道 12 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH12);
    
}

void pit0_ch13_isr()                    // 定时器通道 13 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH13);
    
}

void pit0_ch14_isr()                    // 定时器通道 14 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH14);
    
}

void pit0_ch15_isr()                    // 定时器通道 15 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH15);
    
}

void pit0_ch16_isr()                    // 定时器通道 16 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH16);
    
}

void pit0_ch17_isr()                    // 定时器通道 17 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH17);
    
}

void pit0_ch18_isr()                    // 定时器通道 18 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH18);
    
}

void pit0_ch19_isr()                    // 定时器通道 19 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH19);
    
}

void pit0_ch20_isr()                    // 定时器通道 20 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH20);
    
}

void pit0_ch21_isr()                    // 定时器通道 21 中断处理函数      
{
    pit_isr_flag_clear(PIT_CH21);
    tsl1401_collect_pit_handler();
}
// **************************** PIT中断函数 ****************************


// **************************** 外部中断函数 ****************************
void gpio_0_exti_isr()                  // 外部 GPIO_0 中断处理函数     
{
    
  
  
}

void gpio_1_exti_isr()                  // 外部 GPIO_1 中断处理函数     
{
    if(exti_flag_get(P01_0))		// 示例P1_0端口外部中断中断
    {

      
      
            
    }
    if(exti_flag_get(P01_1))
    {

            
            
    }
}

void gpio_2_exti_isr()                  // 外部 GPIO_2 中断处理函数     
{
    if(exti_flag_get(P02_0))
    {
            
            
    }
    if(exti_flag_get(P02_4))
    {
            
            
    }

}

void gpio_3_exti_isr()                  // 外部 GPIO_3 中断处理函数     
{



}

void gpio_4_exti_isr()                  // 外部 GPIO_4 中断处理函数     
{



}

void gpio_5_exti_isr()                  // 外部 GPIO_5 中断处理函数     
{



}


void gpio_6_exti_isr()                  // 外部 GPIO_6 中断处理函数     
{



}

void gpio_7_exti_isr()                  // 外部 GPIO_7 中断处理函数     
{



}

void gpio_8_exti_isr()                  // 外部 GPIO_8 中断处理函数     
{



}

void gpio_9_exti_isr()                  // 外部 GPIO_9 中断处理函数     
{



}

void gpio_10_exti_isr()                  // 外部 GPIO_10 中断处理函数     
{



}

void gpio_11_exti_isr()                  // 外部 GPIO_11 中断处理函数     
{



}

void gpio_12_exti_isr()                  // 外部 GPIO_12 中断处理函数     
{



}

void gpio_13_exti_isr()                  // 外部 GPIO_13 中断处理函数     
{



}

void gpio_14_exti_isr()                  // 外部 GPIO_14 中断处理函数     
{



}

void gpio_15_exti_isr()                  // 外部 GPIO_15 中断处理函数     
{



}

void gpio_16_exti_isr()                  // 外部 GPIO_16 中断处理函数     
{



}

void gpio_17_exti_isr()                  // 外部 GPIO_17 中断处理函数     
{



}

void gpio_18_exti_isr()                  // 外部 GPIO_18 中断处理函数     
{



}

void gpio_19_exti_isr()                  // 外部 GPIO_19 中断处理函数     
{



}

void gpio_20_exti_isr()                  // 外部 GPIO_20 中断处理函数     
{



}

void gpio_21_exti_isr()                  // 外部 GPIO_21 中断处理函数     
{



}

void gpio_22_exti_isr()                  // 外部 GPIO_22 中断处理函数     
{



}

void gpio_23_exti_isr()                  // 外部 GPIO_23 中断处理函数     
{



}
// **************************** 外部中断函数 ****************************

//// **************************** DMA中断函数 ****************************
//void dma_event_callback(void* callback_arg, cyhal_dma_event_t event)
//{
//    CY_UNUSED_PARAMETER(event);
//	
//
//	
//	
//}
// **************************** DMA中断函数 ****************************

// **************************** 串口中断函数 ****************************
// 串口0默认为调试串口
void uart0_isr (void)
{
    if(Cy_SCB_GetRxInterruptMask(get_scb_module(UART_0)) & CY_SCB_UART_RX_NOT_EMPTY)            // 串口0接收中断
    {
        Cy_SCB_ClearRxInterrupt(get_scb_module(UART_0), CY_SCB_UART_RX_NOT_EMPTY);              // 清除接收中断标志位
        
#if DEBUG_UART_USE_INTERRUPT                        				                // 开启使用 debug 串口中断
        debug_interrupr_handler();                  				                // 调用 debug 串口接收处理函数 数据会被 debug 模块缓冲区保存
#endif                                              				                // 如需修改请 DEBUG_UART_INDEX 宏定义未定义请放到对应的中断里去
      
        
        
    }
    else if(Cy_SCB_GetTxInterruptMask(get_scb_module(UART_0)) & CY_SCB_UART_TX_DONE)            // 串口0发送中断
    {           
        Cy_SCB_ClearTxInterrupt(get_scb_module(UART_0), CY_SCB_UART_TX_DONE);                   // 清除发送中断标志位
        
        
        
    }
}

void uart1_isr (void)
{
    if(Cy_SCB_GetRxInterruptMask(get_scb_module(UART_1)) & CY_SCB_UART_RX_NOT_EMPTY)            // 串口1接收中断
    {
        Cy_SCB_ClearRxInterrupt(get_scb_module(UART_1), CY_SCB_UART_RX_NOT_EMPTY);              // 清除接收中断标志位

        wireless_module_uart_handler();
        
        
    }
    else if(Cy_SCB_GetTxInterruptMask(get_scb_module(UART_1)) & CY_SCB_UART_TX_DONE)            // 串口1发送中断
    {
        Cy_SCB_ClearTxInterrupt(get_scb_module(UART_1), CY_SCB_UART_TX_DONE);                   // 清除发送中断标志位
        
        
        
    }
}

void uart2_isr (void)
{
    if(Cy_SCB_GetRxInterruptMask(get_scb_module(UART_2)) & CY_SCB_UART_RX_NOT_EMPTY)            // 串口2接收中断
    {
        Cy_SCB_ClearRxInterrupt(get_scb_module(UART_2), CY_SCB_UART_RX_NOT_EMPTY);              // 清除接收中断标志位

        gnss_uart_callback();

        
    }
    else if(Cy_SCB_GetTxInterruptMask(get_scb_module(UART_2)) & CY_SCB_UART_TX_DONE)            // 串口2发送中断
    {
        Cy_SCB_ClearTxInterrupt(get_scb_module(UART_2), CY_SCB_UART_TX_DONE);                   // 清除发送中断标志位
        
        
        
    }
}

void uart3_isr (void)
{
    if(Cy_SCB_GetRxInterruptMask(get_scb_module(UART_3)) & CY_SCB_UART_RX_NOT_EMPTY)            // 串口3接收中断
    {
        Cy_SCB_ClearRxInterrupt(get_scb_module(UART_3), CY_SCB_UART_RX_NOT_EMPTY);              // 清除接收中断标志位

        
        
        
    }
    else if(Cy_SCB_GetTxInterruptMask(get_scb_module(UART_3)) & CY_SCB_UART_TX_DONE)            // 串口3发送中断
    {
        Cy_SCB_ClearTxInterrupt(get_scb_module(UART_3), CY_SCB_UART_TX_DONE);                   // 清除发送中断标志位
        
        
        
    }
}

void uart4_isr (void)
{
    
    if(Cy_SCB_GetRxInterruptMask(get_scb_module(UART_4)) & CY_SCB_UART_RX_NOT_EMPTY)            // 串口4接收中断
    {
        Cy_SCB_ClearRxInterrupt(get_scb_module(UART_4), CY_SCB_UART_RX_NOT_EMPTY);              // 清除接收中断标志位

        
//        uart_receiver_handler();                                                                // 串口接收回调函数
        uart_control_callback();
        
    }
    else if(Cy_SCB_GetTxInterruptMask(get_scb_module(UART_4)) & CY_SCB_UART_TX_DONE)            // 串口4发送中断
    {
        Cy_SCB_ClearTxInterrupt(get_scb_module(UART_4), CY_SCB_UART_TX_DONE);                   // 清除发送中断标志位
        
        
        
    }
}
// **************************** 串口中断函数 ****************************