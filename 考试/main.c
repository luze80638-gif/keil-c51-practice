#include <STC8A8K64D4.H>
#include <lcd.h>
#include <Matrixkey.h>
#include <Delay.h>
sbit D1 = P2^6;
sbit D2 = P2^7;
sbit D3 = P7^2;
sbit D4 = P7^1;
sbit BEEP = P2^0;
sbit read = P2^1;
sbit bull = P2^2;
sbit gree = P2^3;
sbit A0 = P4^0;
sbit A1 = P5^5;
sbit A2 = P4^4;
sbit SI = P3^4;
sbit SCK = P3^2;
sbit RCK = P3^5;

int main()
{
	unsigned char i; 
	unsigned char j;
	unsigned char* p;
	unsigned char l,k,o,h;
	lcdinit();
	lcd_pose(1,0);
	lcdwds("鲁泽");
	lcd_pose(2,4);
	lcdwds("XXXXXXXX");
	delayms(1000);
	for(i=1;i<8;i++)
	{
		if(i<=6)
		{
			clear(1);
			lcd_pose(1,i);
			lcdwds("鲁泽");
		}
		if(i==7)
		{
			clear(1);
			lcd_pose(1,i);
			lcdwds("鲁");
		}
		if(i==8)
		{
			clear(1);

		}
		
		if(i <= 5)
		{
			clear(0);
			clear(2);
			lcd_pose(2,4-i);
			lcdwds("XXXXXXXX");
		}
		if(i==6)
		{
			clear(0);
			clear(2);
			lcd_pose(2,4-i);
			lcdwds("XXXXXX");
		}
		if(i==7)
		{
			clear(0);
			clear(2);
			lcd_pose(2,4-i);
			lcdwds("XXXX");
		}
		if(i==8)
		{
			clear(0);
			clear(2);
			lcd_pose(2,4-i);
			lcdwds("XX");
		}
		if(i==7)
		{
			clear(0);
			clear(2);
			
		}
		delayms(1000);
	}
	clear(0);
	clear(1);
	clear(2);
	
	P2M0 &= ~0xc0; P2M1 &= ~0xc0; 
	P7M0 |= 0x06; P7M1 &= ~0x06; 
	D1 = 0;
	D4 = 1;
	delayms(1000);
	D2 = 0;
	D1 = 1;
	delayms(1000);
	D3 = 0;
	D2 = 1;
	delayms(1000);
	D4 = 0;
	D3 = 1;
	delayms(1000);
	D3 = 0;
	D4 = 1;
	delayms(1000);
	D2 = 0;
	D3 = 1;
	delayms(1000);
	D1 = 0;
	D2 = 1;
	delayms(1000);
	D1 = 1;
	P2M0 = 0xff; P2M1 = 0x00;
	BEEP = 1;

	lcd_pose(0,0);
	lcdwds("工业搅拌机");
	lcd_pose(1,0);
	lcdwds("系统自检中");
	delayms(2000);
	BEEP = 0;
	read = 0;
	delayms(8000);
	read = 1;
	gree = 0;
	delayms(8000);
	gree = 1;
	bull = 0;
  delayms(8000); 
	bull = 1;
	delayms(1000);
	clear(0);
	clear(1);
	clear(2);
	lcd_pose(0,0);
	lcdwds("请输入密码");
	lcd_pose(3,0);
	lcdwds("输满自动确认");
	l=1;
	k=1;
	o=1;
	h=1;
	lcd_shownum(1,0,1);
	lcd_shownum(1,1,1);
	lcd_shownum(1,2,1);
	lcd_shownum(1,3,1);
	
	clear(0);
	clear(1);
	clear(2);
	lcd_pose(0,0);
	lcdwds("密码正确");
	BEEP = 1;
	delayms(2000);
	BEEP = 0;
	gree = 0;
	delayms(1000);
	clear(0);
	clear(1);
	clear(2);
	lcd_pose(0,0);
	lcdwds("密码错误");
	BEEP = 1;
	delayms(2000);
	BEEP = 0;
	gree = 1;
	read = 0;
	BEEP = 1;
	delayms(200);
	BEEP = 0;
	delayms(2000);
	
	
	while(1)
	{
		
	}
}
