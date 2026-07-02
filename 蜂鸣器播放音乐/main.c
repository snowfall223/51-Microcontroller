#include <REGX52.H>
#include "Timer0.h"
#include "Delay.h"

sbit Buzzer=P2^5;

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
	Buzzer=!Buzzer;
		
	}
}