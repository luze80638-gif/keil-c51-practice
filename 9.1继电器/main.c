#include <STC8A8K64D4.H>
#include "Delay.h"
#include "LCD.h"
void Delay(unsigned int ti);
#define RELAY_ON 0
#define RELAY_OFF (!RELAY_ON)
sbit RELAY = P2^3;
void Relay_Init(void)
{
	// 将 P2.3 设为标准准双向口（使用位运算避免影响 P2.0~P2.2 的三色 LED）
	P2M0 &= ~0x08;
	P2M1 &= ~0x08;

	RELAY = RELAY_OFF;  // 上电默认断开，防止误动作
}
int main()
{
	P4M0 = 0x00; P4M1 = 0x00;
	P6M0 = 0x00; P6M1 = 0x00;
	P7M0 = 0x00; P7M1 = 0x00;
	Relay_Init();
	lcdinit();
	lcd_pose(0, 0);
	lcdwds("Relay Module");
	Delay(2000);
	while(1)
	{
		RELAY = RELAY_ON;
		lcd_pose(1, 0);
		lcdwds("state : on");
		Delay(3000);
		RELAY = RELAY_OFF;
		lcd_pose(3, 0);
		lcdwds("state : OFF");
		Delay(3000);
	}
}