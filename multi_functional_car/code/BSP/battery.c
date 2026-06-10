#include"adc.h" 
#include"main.h"


float battery=0;	//电池电量
uint16_t battery_value=0;	//读取的值

/*开启并校验ADC*/
void battery_start(void )
{
	HAL_ADCEx_Calibration_Start (&hadc1 );
	HAL_ADC_Start (&hadc1);
	HAL_ADC_PollForConversion (&hadc1 ,100);
}

/*电池测量*/
void battery_measure(void )
{
	static uint32_t  last_bat_time=0;
	if((HAL_GetTick ()-last_bat_time)>1000)
	{
		last_bat_time =HAL_GetTick ();
		battery_value = HAL_ADC_GetValue (&hadc1 );
		battery =(float )battery_value*3.3/4096 ;
	}
	
}