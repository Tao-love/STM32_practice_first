#include "stm32f10x.h"                  // Device header
extern uint16_t Num;
void Timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIOInitStructure;
	GPIOInitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIOInitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIOInitStructure.GPIO_Speed = GPIO_Speed_10MHz;
	GPIO_Init(GPIOA,&GPIOInitStructure);
	
	TIM_ETRClockMode2Config(TIM2,TIM_ExtTRGPSC_OFF,TIM_ExtTRGPolarity_NonInverted,0x00);
	TIM_TimeBaseInitTypeDef TimeBaseInitStructure;
	TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;//时钟分频（内部时钟/1）可决定滤波器采样频率，和时基单元关系不大
	TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TimeBaseInitStructure.TIM_Period = 10 - 1;//ARR
	TimeBaseInitStructure.TIM_Prescaler = 1 - 1;//PSC
	TimeBaseInitStructure.TIM_RepetitionCounter = 0;//高级计数器才有的重装计数器
	TIM_TimeBaseInit(TIM2,&TimeBaseInitStructure);	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);//因为初始化时基单元会立马进行一次更新中断所以要清除中断标志位
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NvicInitStructure;
	NvicInitStructure.NVIC_IRQChannel=TIM2_IRQn;
	NvicInitStructure.NVIC_IRQChannelCmd =ENABLE;
	NvicInitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NvicInitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NvicInitStructure);
	TIM_Cmd(TIM2,ENABLE);
	
}
uint16_t Timer_GetCounter(void)
{
	return TIM_GetCounter(TIM2);
}
//接下来写中断函数
void TIM2_IRQHandler (void)
{
	if(TIM_GetFlagStatus(TIM2,TIM_FLAG_Update)==SET)
	{
		Num++;
		TIM_ClearITPendingBit(TIM2,TIM_FLAG_Update);
	}
}



