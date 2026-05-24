#include "stm32f10x.h"  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Servo.h"
#include "Key.h"
uint8_t KeyNum;
float angle;
int main(void)
{
	OLED_Init();
	Servo_Init();
	Key_Init();
	while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum==1)
		{
			angle+=30;
			if(angle>180){angle=0;}
			Servo_SetAngle(angle);
		}
		
		
	}
	
	
	
}
