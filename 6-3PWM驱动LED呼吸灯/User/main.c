#include "stm32f10x.h"  // Device header
#include "Delay.h"
#include "OLED.h"
#include "PWM.h"
uint16_t num;
int main(void)
{
	OLED_Init();
	PWM_Init();

	while(1)
		
	{
		PWM_SetCompare1(50);
		//for(uint16_t i=0;i<=100;i++)
		//{
			//PWM_SetCompare1(i);  
			//Delay_ms(10);
		//}
		//for(uint16_t i=0;i<=100;i++)
		//{
			//PWM_SetCompare1(100-i);
			//Delay_ms(10);

		}
	
	
	
	
}
