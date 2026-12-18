#include <STC8A8K64D4.H>
#include <Delay.h>
sbit read = P2^3;
sbit bull = P2^1;
sbit gree = P2^2;
int main ()
{
	P2M0 = 0x00; P2M1 = 0x00; 

	while(1)
	{
		read = 0;
		Delay(500);
		read = 1;
		bull = 0;
		Delay(500);
		bull = 1;
		gree = 0;
		Delay(500);
		gree = 1;
	}
}