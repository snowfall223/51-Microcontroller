#include <REGX52.H>
#include "Timer0.h"

void Timer0Init(void)		//1毫秒@11.0592MHz
{
	TMOD&=0xF0; //把TMOD的低四位清零，高四位保持不变
	TMOD|=0x01; //把TMOD的最低位置1，高四位保持不变
	TL0 = 0x66;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;		//定时器0开始计时
	ET0=1;
	EA=1;
	PT0=0;
}

void main()
{
	Timer0Init();
	while(1)
	{
		
	}
}

void Timer0_Rountine() interrupt 1
{
  static unsigned int T0Count;
	TL0 = 0x66;		
	TH0 = 0xFC;	
	T0Count++;
	if(T0Count>=1000)
	{
		T0Count=0;
		P2_0=~P2_0;
	}
}