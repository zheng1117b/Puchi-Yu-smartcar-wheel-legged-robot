#ifndef _MY_WIFISPI_H_
#define _MY_WIFISPI_H_

#include "zf_common_headfile.h"

#define INCLUDE_BOUNDARY_TYPE   0

#define WIFI_SSID_TEST          "zheng"
#define WIFI_PASSWORD_TEST      "zhengboyu"                  // 如果需要连接的WIFI 没有密码则需要将 这里 替换为 NULL
#define TCP_TARGET_IP           "192.168.36.252"             // 连接目标的 IP
#define TCP_TARGET_PORT         "8086"                      // 连接目标的端口
#define WIFI_LOCAL_PORT         "6666"                      // 本机的端口 0：随机  可设置范围2048-65535  默认 6666

void my_wifi_spi_init(void);
void my_wifi_spi_set(void);

#endif