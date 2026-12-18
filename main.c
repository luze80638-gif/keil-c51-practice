#include <STC8A8K64D4.H>

sbit D4 = P7^1;
sbit D3 = P7^2;
void Delay500ms(void)	//@24.000MHz
{
	unsigned char data i, j, k;

	_nop_();
	_nop_();
	i = 61;
	j = 225;
	k = 62;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

int main(void)
{
	P7M0 |= 0x06; P7M1 &= ~0x06; 
	while(1)
	{
		D4 = 0;
		D3 = 0;
		Delay500ms();
		D4 = 1;
		D3 = 1;
		Delay500ms();
	}
}