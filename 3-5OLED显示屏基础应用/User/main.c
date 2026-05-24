#include "stm32f10x.h"  // Device header
#include "Delay.h"
#include "OLED.h"
int main(void)
{
	OLED_Init();
	OLED_Clear();
	OLED_ShowNum(3,1,12345,5); 
	OLED_ShowString(2,1,"meng lao shi nb");
	OLED_ShowSignedNum(3,6,1111,4);
	OLED_ShowHexNum(4,1,0xAA55,4);
	OLED_ShowBinNum(1,1,0xAA55,16);
	while(1)
	{
	
	
	}
	
	
}
