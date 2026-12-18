
#include "delay.h"	

void delay_ms(uint16 x)
{
	uint8 i, j;
	while(x--) 
	{
		i = 24;
		j = 85;
		do
		{
			while (--j);
		} while (--i);
	}
}


void Delay10us(void)		
{
	uint8 i;
	_nop_();
	i = 77;
	while (--i);
}

/*********************************END FILE********************************************/	

