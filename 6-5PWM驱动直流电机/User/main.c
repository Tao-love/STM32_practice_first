#include "stm32f10x.h"  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Motor.h"
#include "Key.h"
uint8_t Key_num;
int8_t Speed;
int main(void)
{
	Key_Init();
	OLED_Init();
	Motor_Init();
	OLED_ShowString(1,1,"Speed:");
	

	while(1)
	{
		Key_num = Key_GetNum();
		if(Key_num == 1)
		{
			if(Speed>=-100&&Speed<100)
			{
				Speed+=10;
			}
			else
			{
				Speed=-100;
			}
			Motor_SetSpeed(Speed);
			OLED_ShowSignedNum(1,7,Speed,3);
		}
			
	
	
	}
}
