#include <REGX52.H>
#include <INTRINS.H>
#include "Delay.h"
#include "Nixie.h"

//蜂鸣器端口
sbit Buzzer=P2^5;

//蜂鸣器延时函数，延时500微秒
void Buzzer_Delay500us()		//@11.0592MHz
{
	unsigned char i;

	_nop_();
	i = 227;
	while (--i);
}


//蜂鸣器发声
 void Buzzer_Time(unsigned int xms,i)
 {
	 for(i=0;i<xms*2;i++)
			 {
				 Buzzer=!Buzzer;
				 Buzzer_Delay500us();
			 }
 }
 