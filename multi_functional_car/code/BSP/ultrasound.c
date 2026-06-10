#include"ultrasound.h"
#include"tim.h"
#include"main.h" 
#include"key.h" 
#include"motor.h" 


uint8_t echo_state=0;	//0：上升沿，1：下降沿
uint32_t echo_start_time=0;	//发射超声波的开始时间
uint32_t echo_end_time=0;	//发射超声波的结束时间
float distance=0;	//测得的距离
uint32_t echo_width;	//脉宽
uint8_t trig_state=0;	//0为等待下一次测距，1为拉高TRIG，2为拉低TRIG
uint32_t trig_last_time=0;	//上一次发送信号的时间
uint8_t echo_over=1;	//0为测距未完成，1为测距完成
uint8_t back=0;	//0:不后退，1：后退
uint32_t back_time=0;	//回退时间



/*超声波定时器*/
void ultrasound_time_state(void)
{
	HAL_TIM_IC_Start_IT (&htim2 ,TIM_CHANNEL_1 );
	HAL_TIM_Base_Start (&htim2 );
}


/*开启信号*/
void TRIG_START(void)
{
	uint32_t trig_now_time=HAL_GetTick ();
	switch(trig_state)
	{
		case 0:
			if(echo_over ==1 && (trig_now_time -trig_last_time )>100)	//100ms测一次距离
			{
				trig_last_time =trig_now_time ;
				echo_over =0;
				trig_state =1;
			}
			break ;
		
		case 1:
			HAL_GPIO_WritePin (GPIOA ,GPIO_PIN_5 ,GPIO_PIN_SET );
			trig_state =2;
			uint32_t trig_last_counter=__HAL_TIM_GET_COUNTER (&htim2);
			break ;
		
		case 2:
			while((__HAL_TIM_GET_COUNTER (&htim2)-trig_last_time )<12);
			HAL_GPIO_WritePin (GPIOA ,GPIO_PIN_5 ,GPIO_PIN_RESET );
			trig_state =0;
			break ;
	}
}


/*超声波测距*/
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
	if(htim ->Instance ==TIM2 )
	{
		if(echo_state ==0)
		{
			echo_start_time =HAL_TIM_ReadCapturedValue (&htim2,TIM_CHANNEL_1 );
			TIM2 ->CCER |=TIM_CCER_CC1P;	//改为下降沿触发
			echo_state =1;
		}
		else 
		{
			echo_end_time =HAL_TIM_ReadCapturedValue (&htim2,TIM_CHANNEL_1 );
			TIM2 ->CCER &=~TIM_CCER_CC1P;	//改为上升沿触发
			echo_state =0;
			if(echo_end_time >echo_start_time )
				echo_width =echo_end_time -echo_start_time ;
			else
				echo_width =0xFFFF-echo_start_time +echo_end_time +1;
			distance =echo_width /58.3; 
			echo_over =1;
		}
	}
}
	
/*避障后退*/
void distance_measure(void )
{
		if(distance <5 && back ==0)
		{
			back =1;
			motor_setting (motor_left ,-30);
			motor_setting (motor_right ,-51);
			back_time =HAL_GetTick ();
		}
		if(back==1&&(HAL_GetTick ()-back_time)>1800 )
		{
			back =0;
			motor_setting (motor_left ,0);
			motor_setting (motor_right ,0);
		}
}

