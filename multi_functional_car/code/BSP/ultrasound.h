#ifndef ULTRASOUND_H
#define ULTRASOUND_H

#include"main.h" 

void TRIG_START(void);	//开启信号
void ultrasound_time_state(void);	//超声波定时器
void distance_measure(void );	//避障后退
extern  uint8_t back;	//0:不后退，1：后退
extern float distance;	//测得的距离

#endif	