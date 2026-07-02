#include <REGX52.H>

void Timer0_Init(void)		//1毫秒@11.0592MHz   //计数器
{
	TMOD&=0xF0; //寄存器，把TMOD的低四位清零，高四位保持不变
	TMOD|=0x01; //把TMOD的最低位置1，高四位保持不变
	TL0 = 0;		//低电位，设置定时初值，计时低八位
	TH0 = 0;		//高电位，设置定时初值，计时高八位
	TF0 = 0;		//溢出中断标志，清除TF0标志
	TR0 = 0;		//定时器T0的运行控制位，该位由软件置位和清零。定时器0不开始计时
}

void Timer0_SetCounter(unsigned int Value)
{
	TH0=Value/256;
	TL0=Value%256;
}

unsigned int Timer0_GetCounter(void)
{
	return (TH0<<8)|TL0;
}

void Timer0_Run(unsigned char Flag)
{
	TR0=Flag;
}