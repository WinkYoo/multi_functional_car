#include"key.h"
#include"main.h" 
#include"usart.h" 
#include"oled.h" 

volatile uint8_t car_state=0;	//开启为1，关闭为0
uint8_t key_state=0;	//0为等待按下，1为消抖,2为等待释放
uint32_t last_time=0;	//记录消抖开始时间


/*整车控制开关*/
void main_switch(void)
{
	switch(key_state )
	{
		case 0:
			if(HAL_GPIO_ReadPin (GPIOC ,GPIO_PIN_5 )==GPIO_PIN_RESET )
			{
				key_state =1;
				last_time =HAL_GetTick ();
			}
			break;
			
		case 1:
			if(HAL_GPIO_ReadPin (GPIOC ,GPIO_PIN_5 )==GPIO_PIN_RESET )
			{
				if((HAL_GetTick ()-last_time )>10)
				{
					car_state =!car_state ;
					if(car_state )
						HAL_GPIO_WritePin (GPIOA ,GPIO_PIN_8 ,GPIO_PIN_RESET );
					else 
						HAL_GPIO_WritePin (GPIOA ,GPIO_PIN_8 ,GPIO_PIN_SET );
					key_state =2;
				}
			}
			else 	//抖动
					key_state =0;
			break;
			
		case 2:
			if(HAL_GPIO_ReadPin (GPIOC ,GPIO_PIN_5 )==GPIO_PIN_SET )
				key_state =0;
			break ;

	}
}

/*用定时器中断来扫描按键*/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance ==TIM6 )
		main_switch ();
}