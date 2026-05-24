#include "stm32f10x.h"  // Device header
#include "Delay.h"
int main(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIOA_InitStructure;
	GPIOA_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIOA_InitStructure.GPIO_Pin =GPIO_Pin_12;
	GPIOA_InitStructure.GPIO_Speed =GPIO_Speed_50MHz;
		
	GPIO_Init(GPIOA,&GPIOA_InitStructure);
	
	while(1)
	{
	GPIO_WriteBit(GPIOA,GPIO_Pin_12,Bit_RESET);
	Delay_ms(50);
	GPIO_WriteBit(GPIOA,GPIO_Pin_12,Bit_SET);
	Delay_ms(50);
	}
	
}
