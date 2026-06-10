#ifndef KEY_H
#define KEY_H

#include"main.h" 

void KEY_Init(void);	//初始化
void LED_Init(void);
void main_switch(void);	//整车开关

extern volatile uint8_t car_state;	//整车状态，开启为1，关闭为0

#endif