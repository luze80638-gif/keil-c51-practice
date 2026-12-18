#include <STC8A8K64D4.H>
sbit key1 = P3^7;
sbit D1 = P2^6;
void Delay1ms(int t)	//@24.000MHz
{
	unsigned char data i, j;

	while(t)
	{
			_nop_();
		i = 32;
		j = 40;
		do
		{
			while (--j);
		} while (--i);
		t--;
	
	}
}

int main()
{
	 P3M0 &= ~0x80; P3M1 &= ~0x80; 
   P2M0 &= ~0xc0; P2M1 &= ~0xc0; 

	while(1)
	{
		
		if(key1 == 0)
		{
			
			Delay1ms(20);
			while(key1 == 0);
			Delay1ms(20);
			D1 = ~D1;
			
		}
		 
	}
	
}