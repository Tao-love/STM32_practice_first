#include "stm32f10x.h"  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
uint16_t Num;//跨文件在中断函数使用变量2种方法，1-extern 这个变量，2-中断函数放主函数下面
int main(void)
{
	OLED_Init();
	Timer_Init();
	OLED_ShowString(1,1,"Num = ");
	OLED_ShowString(2,1,"CNT = ");
	while(1)
	{
	
	OLED_ShowNum(1,7,Num,5);
	OLED_ShowNum(2,7,Timer_GetCounter(),5);
	}
	
	
}
