#include "zf_common_headfile.h"


static float_data fdata[CH_COUNT + 1];
static uint8 Send_En = 0;
static uint8 flag = 1;


void Frame_init(void)
{
    unsigned int x = 1;
    unsigned char *endian_check = (unsigned char*)&x;

    if(endian_check[0] != 1)
    {
        flag = 0;
    }
    unsigned char tail[4] = {0x00, 0x00, 0x80, 0x7f};

    memcpy(fdata[CH_COUNT].send, tail, sizeof(tail));
}




static inline void Chage_BS(unsigned char*data)
{
    if(flag)
    {
        return;
    }

    for(int i = 0; i < 2; i++)
    {
        unsigned char temp = data[i];
        data[i] = data[3 - i];
        data[3 - i] = temp;
    }
}




void Data_Init(int CH, float data)
{
    fdata[CH].data = data;
    Chage_BS(fdata[CH].send);
}



void Send_Data(void)
{
    unsigned char *p = fdata[0].send;
    if(Send_En)
    {
        JF_Send(p, 4 * (CH_COUNT + 1));
    }
}



void Send_Data_Num(int num)
{
    unsigned char tail[4] = {0x00, 0x00, 0x80, 0x7f};

    memcpy(fdata[num].send, tail, sizeof(tail));

    unsigned char *p = fdata[0].send;

    if(Send_En)
    {
        JF_Send(p, 4 * (num + 1));
    }
}





void Data_Init_All(const int num,...)
{
    va_list Valist;
    int i = 0;
    va_start(Valist, num);

    for(i = 0; i < num; ++i)
    {
        fdata[i].data = va_arg(Valist, MY_Float);
        Chage_BS(fdata[i].send);
    }

    va_end(Valist);
}





void MyPrintf(const char *arg,...)
{
   uint8 send[100] = {0};

   va_list Valist;
   va_start(Valist, arg);

   vsprintf((char*)send, arg, Valist);

   va_end(Valist);

   if(Send_En)
   {
       JF_Send(send, strlen((char*)send));
   }
}





void Send_Enable(void)
{
    Send_En = 1;
}




void Send_Disable(void)
{
    Send_En = 0;
}
