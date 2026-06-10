#ifndef BATTERY
#define BATTERY

void battery_start(void );	//开启并校验ADC
void battery_measure(void );	//测量电池电量
extern float battery;	//电池电量

#endif