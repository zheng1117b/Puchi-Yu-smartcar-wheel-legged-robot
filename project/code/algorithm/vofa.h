#include "zf_common_headfile.h"
#ifndef CODE_VOFA_H_
#define CODE_VOFA_H_


/*********************************************************************参数*********************************************************************/
typedef union
{
    unsigned char send[4];
    float data;
}float_data;

#define IS_Double (0)

#ifndef IS_Double
#error "IS_Double Not Define"
#endif
#if 0!=IS_Double&&1!=IS_Double
#error "IS_Double Error"
#endif

#if IS_Double
#define MY_Float double
#else
#define MY_Float float
#endif

#define CH_COUNT (20)
#ifndef CH_COUNT
#error "CH_COUNT Not Define"
#endif
#if CH_COUNT<0
#error "CH_COUNT Error"
#endif

#define JF_Send(p,len)  wireless_uart_send_buffer((p),(len))
/*********************************************************************参数*********************************************************************/


/*********************************************************************函数*********************************************************************/
void Frame_init(void);

void Data_Init(int CH, float data);

void Send_Data(void);

void Send_Data_Num(int num);

void Data_Init_All(const int num, ...);

void MyPrintf(const char *arg, ...);

void Send_Enable(void);

void Send_Disable(void);
/*********************************************************************函数*********************************************************************/


#endif /* CODE_VOFA_H_ */
