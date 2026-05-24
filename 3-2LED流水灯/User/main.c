#include "stm32f10x.h"  // Device header
#include "Delay.h"
int main(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIOA_InitStructure;
	GPIOA_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIOA_InitStructure.GPIO_Pin =GPIO_Pin_0 |GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_12;
	GPIOA_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIOA_InitStructure);
	while(1)
	{
	for(int i =0;i<8;i++)
		{
		GPIO_Write(GPIOA,~(0x0001<<i));
		Delay_ms(50); 
		GPIO_ResetBits(GPIOA,GPIO_Pin_12);
		Delay_ms(50); 
		GPIO_SetBits(GPIOA,GPIO_Pin_12);
		Delay_ms(50);
	}
	
}
}
