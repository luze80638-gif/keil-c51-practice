#include <STC8A8K64D4.H>

// ========== TB6612 控制引脚定义（STBY 已直接接 5V） ==========
sbit MOTOR_AIN1 = P2^4;   // 方向控制 1
sbit MOTOR_AIN2 = P2^5;   // 方向控制 2
sbit MOTOR_PWMA = P2^6;   // 使能/全速控制端

// 自带毫秒延时函数（@24.000MHz，STC-Y6 指令集）
void Motor_DelayMs(unsigned int ms)
{
	unsigned char i, j;
	while(ms--)
	{
		i = 32;
		j = 40;
		do
		{
			while (--j);
		} while (--i);
	}
}

// 电机引脚初始化
void Motor_Init(void)
{
	// 配置 P2.4 ~ P2.6 为标准准双向口（STC8A 必配，避免默认高阻输入）
	P2M0 &= ~0x70;
	P2M1 &= ~0x70;

	MOTOR_AIN1 = 0;
	MOTOR_AIN2 = 0;
	MOTOR_PWMA = 0;
}

// 正转（全速）
void Motor_Forward(void)
{
	MOTOR_AIN1 = 1;
	MOTOR_AIN2 = 0;
	MOTOR_PWMA = 1;
}

// 反转（全速）
void Motor_Reverse(void)
{
	MOTOR_AIN1 = 0;
	MOTOR_AIN2 = 1;
	MOTOR_PWMA = 1;
}

// 停止
void Motor_Stop(void)
{
	MOTOR_AIN1 = 0;
	MOTOR_AIN2 = 0;
	MOTOR_PWMA = 0;
}

void main(void)
{
	Motor_Init();

	while(1)
	{
		Motor_Forward();       // 正转 2 秒
		Motor_DelayMs(2000);

		Motor_Stop();          // 停止 1 秒（正反转切换前必须缓冲，防止反向电动势冲击）
		Motor_DelayMs(1000);

		Motor_Reverse();       // 反转 2 秒
		Motor_DelayMs(2000);

		Motor_Stop();          // 停止 1 秒
		Motor_DelayMs(1000);
	}
}