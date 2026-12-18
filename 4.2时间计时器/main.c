#include <STC8A8K64D4.H>
#include <intrins.h>

void Delay1ms(unsigned int ti)	//@24.000MHz
{
	unsigned char data i, j;

	while(ti--)
	{
		_nop_();
		i = 32;
		j = 40;
		do
		{
			while (--j);
		} while (--i);
	}
}


sbit A0 = P4^0;
sbit A1 = P5^5;
sbit A2 = P4^4;
sbit SCK = P3^2;  
sbit SI  = P3^4;  
sbit RCK = P3^5;  
unsigned char num(unsigned char b);
void chose(unsigned char a, unsigned char b);
void ent_num(unsigned char date);
int main()
{
	unsigned char i,j;
	unsigned char arr[8] = {0,0,0,0,0,0,0,0};
	  P0M0 = 0x00; P0M1 = 0x00; 
    P1M0 = 0x00; P1M1 = 0x00; 
    P2M0 = 0x00; P2M1 = 0x00; 
    P3M0 = 0xff; P3M1 = 0x00; 
    P4M0 = 0xff; P4M1 = 0x00; 
    P5M0 = 0xff; P5M1 = 0x00; 
    P6M0 = 0x00; P6M1 = 0x00; 
    P7M0 = 0x00; P7M1 = 0x00; 
	

	
	while(1)
	{
		for(j = 0;j<125;j++)
		{
			for(i = 0;i<8;i++)
			{
				chose(i,arr[i]);
				Delay1ms(1);
			}	
		}
		
		for(i = 0;i<8;i++)
		{
			if(arr[i]!=9)
			{
				arr[i]++;
				break;
			}
			else if(arr[i]==9)
			{
				arr[i]=0;
				continue;
			}
		}
	}
}
void chose(unsigned char a, unsigned char b)
{
	
	ent_num(0x00);
	
	switch(a)
	{
		case 0:A0 = 0;A1 = 0;A2 = 0;break;
		case 1:A0 = 1;A1 = 0;A2 = 0;break;
		case 2:A0 = 0;A1 = 1;A2 = 0;break;
		case 3:A0 = 1;A1 = 1;A2 = 0;break;
		case 4:A0 = 0;A1 = 0;A2 = 1;break;
		case 5:A0 = 1;A1 = 0;A2 = 1;break;
		case 6:A0 = 0;A1 = 1;A2 = 1;break;
		case 7:A0 = 1;A1 = 1;A2 = 1;break;
	}
	ent_num(num(b));
}
unsigned char num(unsigned char b)
{
	
    switch(b)
    {
        case 0: return 0x3F;
        case 1: return 0x06;
        case 2: return 0x5B;
        case 3: return 0x4F;
			  case 4: return 0x66;
				case 5: return 0x6D;
				case 6: return 0x7D;
				case 7: return 0x07;
				case 8: return 0x7F;
				case 9: return 0x6F;
        default: return 0x00; 
    }
		
}
void ent_num(unsigned char date)
{
	unsigned char i;
	RCK = 0;
	SCK = 0;
		for(i=0;i<8;i++)
	{
		if((date & 0x80)!=0)
		{
			SI=1;
		}
		else
		{
			SI=0;
		}
		SCK = 1;
		_nop_();
		_nop_();
		SCK = 0;
		date = date << 1;
	}
	RCK = 1;
	_nop_();
	_nop_();
	RCK = 0;
	
}