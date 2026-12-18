#include <STC8A8K64D4.H>
#include <lcd.H>
int main()
{
	lcdinit();
	lcd_pose(1,1);
	lcdwds("³ÂË¼Óê");
	while(1);
}
