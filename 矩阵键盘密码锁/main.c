#include <REGX52.H>
#include "LCD1602.h"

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


unsigned char MatrixKey()
{
	unsigned char KeyNumber=0;
	P1=0xFF;
	P1_3=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);KeyNumber=1;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);KeyNumber=5;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);KeyNumber=9;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);KeyNumber=13;}
	
	P1=0xFF;
	P1_2=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);KeyNumber=2;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);KeyNumber=6;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);KeyNumber=10;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);KeyNumber=14;}
	
	P1=0xFF;
	P1_1=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);KeyNumber=3;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);KeyNumber=7;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);KeyNumber=11;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);KeyNumber=15;}
	
	P1=0xFF;
	P1_0=0;
	if(P1_7==0){Delay(20);while(P1_7==0);Delay(20);KeyNumber=4;}
	if(P1_6==0){Delay(20);while(P1_6==0);Delay(20);KeyNumber=8;}
	if(P1_5==0){Delay(20);while(P1_5==0);Delay(20);KeyNumber=12;}
	if(P1_4==0){Delay(20);while(P1_4==0);Delay(20);KeyNumber=16;}
	
	return KeyNumber;
	
}

unsigned char KeyNum;
unsigned int PassWord;
unsigned int Count;

void main()
{
	LCD_Init();
	LCD_ShowString(1,1,"password:");
	while(1)
	{
		KeyNum=MatrixKey();
		if(KeyNum!=0)
		{
			if(KeyNum<=10)				//如果S1-S10按键按下，输入密码
			{
				if(Count<4)
				{
					PassWord*=10;         //密码左移
				  PassWord+=KeyNum%10;	//获取密码
					Count++;
					LCD_ShowNum(2,1,PassWord,4);
				}
			}
			else if(KeyNum==13)  //退格
			{
				if(Count>0)
				{
				 PassWord/=10;         //密码左移
				 Count--;
				 LCD_ShowNum(2,1,PassWord,4);
				}
			}
			if(KeyNum==11)   //S11确认键
			{
				if(PassWord==2345)
				{
					LCD_ShowString(1,14,"OK ");
					PassWord=0;
					Count=0;
					LCD_ShowNum(2,1,PassWord,4);
				}
				else
				{
					LCD_ShowString(1,14,"ERR");
					PassWord=0;
					Count=0;
					LCD_ShowNum(2,1,PassWord,4);
				}
			}
			if(KeyNum==12)   //取消键
			{
				PassWord=0;
				Count=0;
				LCD_ShowNum(2,1,PassWord,4);
			}
		}
	}
}
