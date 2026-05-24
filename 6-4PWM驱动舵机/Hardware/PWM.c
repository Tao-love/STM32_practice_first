#include "stm32f10x.h"                  // Device header
extern uint16_t num;
void PWM_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);
	GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM2,ENABLE);
	GPIO_InitTypeDef GPIOAInitStructure;
	GPIOAInitStructure.GPIO_Mode =GPIO_Mode_AF_PP;//pwm输出用复用推挽输出
	GPIOAInitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIOAInitStructure.GPIO_Speed =GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIOAInitStructure);
	
	TIM_InternalClockConfig(TIM2);
	TIM_TimeBaseInitTypeDef TimeBaseInitStructure;
	TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;//时钟分频（内部时钟/1）可决定滤波器采样频率
	TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TimeBaseInitStructure.TIM_Period = 20000 - 1;
	TimeBaseInitStructure.TIM_Prescaler = 72 - 1;
	TimeBaseInitStructure.TIM_RepetitionCounter = 0;//高级计数器才有的重装计数器
	TIM_TimeBaseInit(TIM2,&TimeBaseInitStructure);	
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);//因为初始化时基单元会立马进行一次更新中断所以要清除中断标志位


	TIM_OCInitTypeDef TIMOCInitStructure;
	TIM_OCStructInit(&TIMOCInitStructure);
	TIMOCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;//输出比较模式
	TIMOCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;//极性,高电平有效还是低电平有效
	TIMOCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIMOCInitStructure.TIM_Pulse = 0;//设置CCR
	TIM_OC2Init(TIM2,&TIMOCInitStructure);
	
	TIM_Cmd(TIM2,ENABLE);
	
	
}
void PWM_SetCompare2(uint16_t compare)
{
	TIM_SetCompare2(TIM2,compare);
}
