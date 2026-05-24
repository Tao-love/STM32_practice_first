#include "stm32f10x.h"                  // Device header
extern uint16_t Num;
void Timer_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	TIM_InternalClockConfig(TIM2);//选择时钟源
	TIM_TimeBaseInitTypeDef TimeBaseInitStructure;
	TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;//时钟分频（内部时钟/1）可决定滤波器采样频率
	TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TimeBaseInitStructure.TIM_Period = 10000 - 1;
	TimeBaseInitStructure.TIM_Prescaler = 7200 - 1;
	TimeBaseInitStructure.TIM_RepetitionCounter = 0;//高级计数器才有的重装计数器
	TIM_TimeBaseInit(TIM2,&TimeBaseInitStructure);	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);//因为初始化时基单元会立马进行一次更新中断所以要清除中断标志位
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NvicInitStructure;
	NvicInitStructure.NVIC_IRQChannel=TIM2_IRQn;
	NvicInitStructure.NVIC_IRQChannelCmd =ENABLE;
	NvicInitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NvicInitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NvicInitStructure);
	TIM_Cmd(TIM2,ENABLE);
	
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



