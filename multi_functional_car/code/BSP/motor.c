#include"motor.h" 
#include"main.h"
#include"tim.h" 
#include"key.h" 
#include<stdlib.h>  

/*电机初始化*/
void Motor_Init(void)
{
	HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_12 ,GPIO_PIN_RESET );
	HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_13 ,GPIO_PIN_RESET );
	HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_14 ,GPIO_PIN_RESET );
	HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_15 ,GPIO_PIN_RESET );
	
	HAL_TIM_PWM_Start (&htim3 ,TIM_CHANNEL_1 );
	HAL_TIM_PWM_Start (&htim3 ,TIM_CHANNEL_2 );
	
	__HAL_TIM_SET_COMPARE (&htim3 ,TIM_CHANNEL_1 ,0);
	__HAL_TIM_SET_COMPARE (&htim3 ,TIM_CHANNEL_2 ,0);
	
}

/*电机设置*/
void motor_setting(motor_type name,int speed)
{
	uint16_t arr=__HAL_TIM_GET_AUTORELOAD (&htim3);	//获得总计数值
	uint16_t pulse=((abs(speed ))*0.01*arr );				//占空比
	
	/*限制速度范围*/
	if(speed >100) speed =100;
	if(speed <-100) speed =-100;
	
	/*左轮的正转与反转*/
	if(name ==motor_left )
	{
		HAL_TIM_PWM_Stop (&htim3 ,TIM_CHANNEL_1 );
		if(speed >0)
		{
			/*正转*/
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_12 ,GPIO_PIN_SET );
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_13 ,GPIO_PIN_RESET );
		}
		else if(speed <0)
		{
			/*反转*/
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_12 ,GPIO_PIN_RESET );
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_13 ,GPIO_PIN_SET );
		}
		else 
		{
			/*停止*/
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_12 ,GPIO_PIN_RESET );
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_13 ,GPIO_PIN_RESET );
		}
		
		__HAL_TIM_SET_COMPARE (&htim3 ,TIM_CHANNEL_1 ,pulse );
		HAL_TIM_PWM_Start (&htim3 ,TIM_CHANNEL_1 );
	}
	
	/*右轮的正转与反转*/
	if(name ==motor_right )
	{
		HAL_TIM_PWM_Stop (&htim3 ,TIM_CHANNEL_2 );
		if(speed >0)
		{
			/*正转*/
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_14 ,GPIO_PIN_SET );
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_15 ,GPIO_PIN_RESET );
		}
		else if(speed <0)
		{
			/*反转*/
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_14 ,GPIO_PIN_RESET );
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_15 ,GPIO_PIN_SET );
		}
		else 
		{
			/*停止*/
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_14 ,GPIO_PIN_RESET );
			HAL_GPIO_WritePin (GPIOB ,GPIO_PIN_15 ,GPIO_PIN_RESET );
		}
		
		__HAL_TIM_SET_COMPARE (&htim3 ,TIM_CHANNEL_2 ,pulse );
		HAL_TIM_PWM_Start (&htim3 ,TIM_CHANNEL_2 );
	}
	
}