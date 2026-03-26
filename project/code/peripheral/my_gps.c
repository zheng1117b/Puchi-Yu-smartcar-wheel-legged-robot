#include "zf_common_headfile.h"

uint8 no_data_count = 0;

void my_gps_update(void)
{
    //gnss数据接收与解析都是通过串口中断调用gnss_uart_callback函数进行实现的
    //数据解析完毕之后gnss_flag标志位会置1
    if(gnss_flag)
    {
        gnss_flag = 0;

        gnss_data_parse();           //开始解析数据

    }
    else
    {
        no_data_count ++;
    }

    if(no_data_count > 3)
    {
        zf_log(0, "GPS data was not received");
    }
}
