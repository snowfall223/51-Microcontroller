#include <REGX52.H>
void Timer0_Init(void)		//1毫秒@11.0592MHz
{
	TMOD&=0xF0; //寄存器，把TMOD的低四位清零，高四位保持不变
	TMOD|=0x01; //把TMOD的最低位置1，高四位保持不变
	TL0 = 0x66;		//低电位，设置定时初值，计时低八位
	TH0 = 0xFC;		//高电位，设置定时初值，计时高八位
	TF0 = 0;		//溢出中断标志，清除TF0标志
	TR0 = 1;		//定时器T0的运行控制位，该位由软件置位和清零。定时器0开始计时
	ET0=1;
	EA=1;
	PT0=0;    //ET0,EA,PT0为电路通路开关，详情见手册
}

/*void Timer0_Rountine() interrupt 1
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
}*/