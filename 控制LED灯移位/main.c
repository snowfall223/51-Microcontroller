#include <REGX52.H>

void Delay(unsigned int xms)		//@11.0592MHz
{
	while(xms--)
	{
		unsigned char i, j;
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	}
}

unsigned char n;

void main()
{
	P2=~0x01;
	while(1)
	{
		if(P3_1==0)
		{
			Delay(20);
			while(P3_1==0);
			Delay(20);
			
			n++;
			if(n>=8)
				n=0;
			P2=~(0x01<<n);
		}
		if(P3_0==0)
		{
			Delay(100);
			while(P3_1==0);
			Delay(100);
			 if(n==0)
				 n=7;
			 else
				 n--;
			 P2=~(0x01<<n);
		}
	}
}