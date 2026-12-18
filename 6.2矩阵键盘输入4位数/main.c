#include <STC8A8K64D4.H>
#include "Delay.h"
#include <intrins.h>
sbit A0 = P4^0;
sbit A1 = P5^5;
sbit A2 = P4^4;
sbit SI = P3^4;
sbit SCK = P3^2;
sbit RCK = P3^5;
sbit R1 = P2^7;
sbit R2 = P0^0;
sbit R3 = P2^6;
sbit R4 = P0^3;
sbit L1 = P0^1;
sbit L2 = P0^2;
sbit L3 = P1^7;
sbit L4 = P1^6;
sbit key1 = P3^7;
void chose1(unsigned char num);
void print(unsigned char num1,unsigned char num2);
unsigned char number(unsigned char num2);
unsigned char jz();
int main()
{
	unsigned char key,i,temp;
	unsigned char arr[4] = {1,2,3,4};
	unsigned char arr1[4] = {0,0,0,0};
	P0M0 = 0x00; P0M1 = 0x00;
	P1M0 = 0x00; P1M1 = 0x00; 
	P2M0 = 0x00; P2M1 = 0x00; 
	P3M0 = 0x34; P3M1 = 0x00; 
	P4M0 = 0xff; P4M1 = 0x00; 
	P5M0 = 0xff; P5M1 = 0x00; 
	P6M0 = 0x00; P6M1 = 0x00; 
	P7M0 = 0x00; P7M1 = 0x00; 
	i = 1;
	key = 0;
	while(1)
	{
		
		print(arr[0],arr1[0]);
		_nop_();Delay(1);
		print(arr[1],arr1[1]);
		_nop_();Delay(1);
		print(arr[2],arr1[2]);
		_nop_();Delay(1);
		print(arr[3],arr1[3]);
		_nop_();Delay(1);
		temp = jz();
		if(temp!=16)
		{
			arr1[key]=temp;
			key++;
		}
		if(key>3)
		{
			key = 0;
		}
		if(key1 == 0)
		{
			Delay(20);
			while(key1 == 0);
			Delay(20);
			if(arr1[0]==1&&arr1[1]==2&&arr1[2]==3&&arr1[3]==4)
			{
				while(1)
				{
					print(1,1);
				}
					
			}
			else
			{
				while(1)
				{
					print(1,0);
				}
			}
		}
		
			
	}
	
}
void chose1(unsigned char num)
{
	switch(num)
	{
		case 1:A0 = 0; A1 = 0;A2 = 0;break;
		case 2:A0 = 1; A1 = 0;A2 = 0;break;
		case 3:A0 = 0; A1 = 1;A2 = 0;break;
		case 4:A0 = 1; A1 = 1;A2 = 0;break;
		case 5:A0 = 0; A1 = 0;A2 = 1;break;
		case 6:A0 = 1; A1 = 0;A2 = 1;break;
		case 7:A0 = 0; A1 = 1;A2 = 1;break;
		case 8:A0 = 1; A1 = 1;A2 = 1;break;
	}
}
void print(unsigned char num1,unsigned char num2)
{
	
	unsigned char i;
	unsigned char date = number(num2);
	RCK = 0;
	SCK = 0;
	chose1(num1);
	for(i = 0;i<8;i++)
	{
		if((date & 0x80)!=0)
		{
			SI = 1;
		}
		else
		{
			SI = 0;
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
unsigned char number(unsigned char num2)
{
	switch(num2)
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
		case 10: return 0x77; // ?? A
		case 11: return 0x7C; // ?? b
		case 12: return 0x39; // ?? C
		case 13: return 0x5E; // ?? d
		case 14: return 0x79; // ?? E
		case 15: return 0x71; // ?? F
		default: return 0x00;

	}
}
unsigned char jz()
{
	unsigned char l=16;
	R1=1;R2=1;R3=1;R4=1;
	L1=1;L2=1;L3=1;L4=1;
	R4 = 1;
	R1 = 0;
	_nop_(); _nop_();
	if(L1==0){Delay(20);while(L1==0);Delay(20);l=1;}
	if(L2==0){Delay(20);while(L2==0);Delay(20);l=2;}
	if(L3==0){Delay(20);while(L3==0);Delay(20);l=3;}
	if(L4==0){Delay(20);while(L4==0);Delay(20);l=4;}
	R1 = 1;
	R2 = 0;
	_nop_(); _nop_();
	if(L1==0){Delay(20);while(L1==0);Delay(20);l=5;}
	if(L2==0){Delay(20);while(L2==0);Delay(20);l=6;}
	if(L3==0){Delay(20);while(L3==0);Delay(20);l=7;}
	if(L4==0){Delay(20);while(L4==0);Delay(20);l=8;}
	R2 = 1;
	R3 = 0;
	_nop_(); _nop_();
	if(L1==0){Delay(20);while(L1==0);Delay(20);l=9;}
	if(L2==0){Delay(20);while(L2==0);Delay(20);l=0;}
	if(L3==0){Delay(20);while(L3==0);Delay(20);l=10;}
	if(L4==0){Delay(20);while(L4==0);Delay(20);l=11;}
	R3 = 1;
	R4 = 0;
	_nop_(); _nop_();
	if(L1==0){Delay(20);while(L1==0);Delay(20);l=12;}
	if(L2==0){Delay(20);while(L2==0);Delay(20);l=13;}
	if(L3==0){Delay(20);while(L3==0);Delay(20);l=14;}
	if(L4==0){Delay(20);while(L4==0);Delay(20);l=15;}
	_nop_(); _nop_();
	return l;
	
	
}