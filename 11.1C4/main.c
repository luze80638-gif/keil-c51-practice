#include <STC8A8K64D4.H>
#include "lcd.h"
#include "Matrixkey.h"
#include "Delay.h"
unsigned char number1 = 16;
unsigned char number2 = 16;
sbit key1 = P3^7;
sbit qq = P2^0;
void Delay(unsigned int ti);
void Timer0_Isr(void) interrupt 1
{
	static unsigned int number = 0;
	if(number1>0)
	{
		number++;
		if(number>500)
		{
			qq = !qq;
			number=0;
		}
	}
	else
	{
		number++;
		if(number>100)
		{
			qq = !qq;
			number = 0;
		}
	}
}

void Timer0_Init(void)		//1毫秒@24.000MHz
{
	AUXR |= 0x80;			//定时器时钟1T模式
	TMOD &= 0xF0;			//设置定时器模式
	TL0 = 0x40;				//设置定时初始值
	TH0 = 0xA2;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	ET0 = 1;				//使能定时器0中断
	EA = 1;
}


int main()
{
	
	P3M0 = 0x00; P3M1 = 0x00;
	P0M0 = 0x00; P0M1 = 0x00;
	P1M0 = 0x00; P1M1 = 0x00;
	P2M0 = 0x01; P2M1 = 0x00;
	qq = 0;
	
	lcdinit();
	lcd_pose(0,0);
	lcdwds("倒计时:");
	while(number1 > 9)
	{
		number1 = Matrixkey();
	}
	Delay(1);
	lcd_pose(1,0);
	lcdwd('0'+ number1);
	while(number2 > 9)
	{
		number2 = Matrixkey();
	}
	Delay(1);
	lcdwd('0'+ number2);
	while(1)
	{
    if(key1 == 0)
    {
        Delay(20);
        while(key1 == 0);
        Delay(20);
        break;
    }
	}
	Timer0_Init();
	while(number1!=0 || number2 != 0)
	{
		if(number1==0&&number2==0)
		{
			break;
		}
		clear(1);
		lcd_pose(1,0);
		if(number2 == 0)
		{
			number1--;
			number2 = 9;
			
		}
		else if(number2>0)
		{
			number2--;
		}
		
		lcdwd('0'+ number1);
		lcdwd('0'+ number2);
		Delay(1000);
		
		}
		
	

	
	lcd_pose(2,0);
	lcdwds("BOOM");
	while(1);
	
}