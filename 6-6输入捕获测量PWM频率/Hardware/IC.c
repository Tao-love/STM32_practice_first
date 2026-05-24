#include "stm32f10x.h"                  // Device header

uint32_t IC_Freq = 0;
volatile uint16_t DebugCount = 0;  // 调试中断触发次数

void IC_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	

	GPIO_InitTypeDef GPIOAInitStructure;
	GPIOAInitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIOAInitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIOAInitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIOAInitStructure);
	
	TIM_InternalClockConfig(TIM3);
	TIM_TimeBaseInitTypeDef TimeBaseInitStructure;
	TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TimeBaseInitStructure.TIM_Period = 65536 - 1;
	TimeBaseInitStructure.TIM_Prescaler = 71;
	TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3,&TimeBaseInitStructure);	
	TIM_ClearFlag(TIM3,TIM_FLAG_Update);

	TIM_ICInitTypeDef TIM_ICInitStructure;
	TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
	TIM_ICInitStructure.TIM_ICFilter = 0xF;
	TIM_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;
	TIM_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;
	TIM_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI;
	TIM_ICInit(TIM3,&TIM_ICInitStructure);
	
	TIM_SelectInputTrigger(TIM3, TIM_TS_TI1FP1);
	TIM_SelectSlaveMode(TIM3, TIM_SlaveMode_Reset);
	
	TIM_ITConfig(TIM3, TIM_IT_CC1, ENABLE);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM3,ENABLE);
}

uint32_t IC_GetFreq(void)
{
	return IC_Freq;
}

uint16_t IC_GetDebugCount(void)
{
	return DebugCount;
}

void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3, TIM_IT_CC1) == SET)
	{
		TIM_ClearITPendingBit(TIM3, TIM_IT_CC1);
		DebugCount++;
		
		uint16_t CycleValue = TIM_GetCapture1(TIM3);
		
		if(CycleValue > 0)
		{
			IC_Freq = 1000000 / CycleValue;
		}
	}
}











