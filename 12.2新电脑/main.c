#include <STC8A8K64D4.H>

sbit LED_R = P2^1;   // 三色 LED 红灯（高电平 1 点亮）

// 1. 串口 1 初始化函数（9600bps @ 24.000MHz，使用定时器 1 作波特率发生器）
void Uart1_Init(void)
{
	SCON = 0x50;		// 8位数据，可变波特率，允许接收（REN = 1）
	AUXR |= 0x40;		// 定时器时钟 1T 模式
	AUXR &= 0xFE;		// 串口 1 选择定时器 1 为波特率发生器
	TMOD &= 0x0F;		// 设置定时器 1 为 16 位自动重载模式
	TL1 = 0x8F;			// 设置定时初始值（24MHz 下 9600 波特率）
	TH1 = 0xFD;			// 设置定时初始值
	ET1 = 0;			// 禁止定时器 1 中断（它只负责产生波特率，不进中断）
	TR1 = 1;			// 定时器 1 开始计时

	ES = 1;				// 打开串口 1 中断允许开关
	EA = 1;				// 打开单片机总中断开关
}

// 2. 向电脑发送 1 个字节
void Uart1_SendByte(unsigned char dat)
{
	SBUF = dat;			// 把数据放进发送缓冲器，硬件自动往外发
	while(TI == 0);		// 等待发送完成（发完硬件会自动把 TI 置 1）
	TI = 0;				// 软件手动清零发送标志位
}

// 3. 向电脑发送一串字符串（复习 C 语言指针遍历字符串！）
void Uart1_SendString(char *str)
{
	while(*str != '\0')
	{
		Uart1_SendByte(*str);
		str++;
	}
}

void main(void)
{
	P2M0 = 0x02; P2M1 = 0x00;   // P2.1 推挽输出
	P3M0 = 0x00; P3M1 = 0x00;   // P3.0(RXD)、P3.1(TXD) 保持准双向口
	LED_R = 0;

	Uart1_Init();
	Uart1_SendString("STC8 Ready!\r\n");   // 开机向电脑报到

	while(1)
	{
		// 主循环空着，接收电脑指令全部交给串口中断自动处理
	}
}

// 4. 串口 1 中断服务函数（固定编号 interrupt 4）
void Uart1_Isr(void) interrupt 4
{
	unsigned char rev;

	if(RI == 1)                 // 判断是不是“收到电脑数据”触发的中断
	{
		RI = 0;                 // 必须手动清零接收标志位！
		rev = SBUF;             // 从接收缓冲器取出电脑发来的 1 个字节

		if(rev == '1')
		{
			LED_R = 1;          // 收到字符 '1'，点亮红灯
		}
		else if(rev == '0')
		{
			LED_R = 0;          // 收到字符 '0'，熄灭红灯
		}

		Uart1_SendByte(rev);    // 把收到的字符原样回传给电脑，方便确认
	}
}