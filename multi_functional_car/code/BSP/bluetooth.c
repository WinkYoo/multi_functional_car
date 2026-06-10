#include"main.h" 
#include"bluetooth.h" 
#include"motor.h" 
#include"usart.h" 
#include"key.h" 

volatile uint8_t  rx_data;
volatile uint8_t motor_rspeed=0;
volatile uint8_t motor_lspeed=0;
uint8_t speed_base=3;	//基准速度,0~5档可调
uint8_t motor_state;	//0：前进，1：后退，2：停止，3：左转，4：右转

/*左右轮速度比*/
#define left_coeff 10
#define right_coeff 10


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(car_state  )
		if(huart ->Instance ==USART1 )
		{
			switch (rx_data )
			{
				/*前进*/
				case 'f':
					if(motor_lspeed ==0&&motor_rspeed ==0)
					{
						motor_lspeed =30;
						motor_rspeed =30;
					}
					motor_setting (motor_left ,motor_lspeed );
					motor_setting (motor_right ,motor_rspeed);
					motor_state =0;
					break ;
				
				/*后退*/
				case 'b':
					if(motor_lspeed ==0&&motor_rspeed ==0)
					{
						motor_lspeed =30;
						motor_rspeed =30;
					}
					motor_setting (motor_left ,-motor_lspeed );
					motor_setting (motor_right ,-motor_rspeed);
					motor_state =1;
					break ;
				
				/*停止*/
				case 's':
					motor_lspeed =0;
					motor_rspeed =0;
					motor_setting (motor_left ,motor_lspeed );
					motor_setting (motor_right ,motor_rspeed);
					motor_state =2;
					break ;
				
				/*左转*/
				case 'l':
					motor_lspeed =30;
					motor_rspeed =30;
					motor_setting (motor_left ,-motor_lspeed );
					motor_setting (motor_right ,motor_rspeed);
					motor_state =3;
					break ;
				
				/*右转*/
				case 'r':
					motor_lspeed =30;
					motor_rspeed =30;
					motor_setting (motor_left ,motor_lspeed );
					motor_setting (motor_right ,-motor_rspeed);
					motor_state =4;
					break ;
				
				/*加速*/
				case '+':
						if(speed_base <6&&(motor_state ==0||motor_state ==1))
							speed_base ++;
						motor_lspeed =speed_base *left_coeff ;
						motor_rspeed =speed_base *right_coeff ;
						if(motor_state ==0)	//前进加速
						{
							motor_setting (motor_left ,motor_lspeed );
							motor_setting (motor_right ,motor_rspeed);
						}
						else if(motor_state ==1)	//后退加速
						{
							motor_setting (motor_left ,-motor_lspeed );
							motor_setting (motor_right ,-motor_rspeed);
						}
						break ;
					
				
				/*减速*/
				case '-':
						if(speed_base >0&&(motor_state ==0||motor_state ==1))
							speed_base --;
						motor_lspeed =speed_base *left_coeff ;
						motor_rspeed =speed_base *right_coeff ;
						if(motor_state ==0)	//前进减速
						{
							motor_setting (motor_left ,motor_lspeed );
							motor_setting (motor_right ,motor_rspeed);
						}
						else if(motor_state ==1)	//后退减速
						{
							motor_setting (motor_left ,-motor_lspeed );
							motor_setting (motor_right ,-motor_rspeed);
						}
						break ;
			}
			HAL_UART_Receive_IT (&huart1 ,(uint8_t *)&rx_data ,1);
		}

}