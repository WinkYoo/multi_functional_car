#ifndef MOTOR_H
#define MOTOR_H

typedef enum
{
	motor_left,
	motor_right
}motor_type;

void Motor_Init(void);	//电机初始化
void motor_setting(motor_type name,int speed);	//电机设置

#endif