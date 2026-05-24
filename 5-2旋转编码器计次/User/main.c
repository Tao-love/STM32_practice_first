#include "stm32f10x.h"  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Encoder.h"
int16_t num;
int main(void)
{
	OLED_Init();
	
	Encode_Init();
	OLED_ShowString(1,1,"Num:");
	while(1)
	{
	num += Encoder_get();
	OLED_ShowSignedNum(1,5,num,5);
	}
	
	
}
