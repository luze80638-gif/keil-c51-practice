#include <STC8A8K64D4.H>
#include<LCD.h>
#include<Delay.h>
int main()
{
	unsigned char score = 100;
	LCD12864_Init();
	LCD12864_ShowString(1,1,"你好,STC8");
	LCD12864_ShowString(2,1,"当前分数:");
	LCD12864_ShowNum(2, 6, score, 3);
	while(1);
}