#include <STC8A8K64D4.H>
sbit D1 = P2^6;
sbit D2 = P2^7;
sbit D3 = P7^2;
sbit D4 = P7^1;
void Delay100ms(void)	//@24.000MHz
{
	unsigned char data i, j, k;

	_nop_();
	_nop_();
	i = 13;
	j = 45;
	k = 214;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}



int main()
{
	P2M0 &= ~0xc0; P2M1 &= ~0xc0; 
	P7M0 |= 0x06; P7M1 &= ~0x06; 
	while(1)
	{
		D1 = 0;
		D4 = 1;
		Delay100ms();
		D2 = 0;
		D1 = 1;
		Delay100ms();
		D3 = 0;
		D2 = 1;
		Delay100ms();
		D4 = 0;
		D3 = 1;
		Delay100ms();
	}

}