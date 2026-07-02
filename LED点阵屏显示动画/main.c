#include <REGX52.H>

sbit RCK=P3^5;     //RCLK
sbit SCK=P3^6;     //SRCLK
sbit SER=P3^4;     //SER


#define MATRIX_LED_PORT   P0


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


void _74HC595_WriteByte(unsigned char Byte)
{
	unsigned char i;
	for(i=0;i<8;i++)
	{
		SER=Byte&(0x80>>i);
	  SCK=1;
	  SCK=0;
	}
	RCK=1;
	RCK=0;
}

void MatrixLED_ShowColumn(unsigned char Column,Data)
{
	_74HC595_WriteByte(Data);
	MATRIX_LED_PORT=~(0x80>>Column);
	Delay(1);
	MATRIX_LED_PORT=0xFF;
}

unsigned char Animation[]={
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0xFF,0x08,0x08,0xFF,0x00,0x0E,0x15,0x15,
	0x06,0x00,0x7E,0x01,0x02,0x00,0x7E,0x01,
	0x02,0x00,0x0E,0x11,0x11,0x0E,0x00,0x7D,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

void main()
{ 
	unsigned char i,Offset=3,Count=0;   //offset移位符
	SCK=0;
	RCK=0;

	while(1)
	{
		for(i=0;i<8;i++)
    {
			MatrixLED_ShowColumn(i,Animation[i+Offset]);
		}
		Count++;
		if(Count>10)
		{
			Count=0;
			Offset++;
			if(Offset>32)
			{
				Offset=0;
			}
		}
	}
}  