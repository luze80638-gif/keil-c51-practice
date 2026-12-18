#include <STC8A8K64D4.H>
#include <Delay.h>
sbit BEEP = P2^0;
int main()
{
	 P2M0 = 0xff; P2M1 = 0x00; 

	while(1)
	{
		BEEP = 1;
		Delay(500);
		BEEP = 0;
		
		Delay(500);
	}
}