#include <STC8A8K64D4.H>
sbit red = P2^1;
void Timer0_Isr(void) interrupt 1
{
	static unsigned int count = 0;
	count++;
	if(count>1000)
	{
		red = !red;
		count = 0;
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
	P2M0 = 0x00; P2M1 = 0x00; 
	red = 0;
	Timer0_Init();
	while(1);

}
