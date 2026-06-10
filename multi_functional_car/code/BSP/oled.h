#ifndef OLED_H
#define OLED_H

#include"main.h" 

void oled_writecmd(uint8_t cmd);	//写命令
void oled_writedata(uint8_t data);//写数据
void OLED_Init(void);							//oled初始化
void oled_clear(void );						//清屏
void oled_location(uint8_t x,uint8_t page);//光标位置
void oled_showch(uint8_t x,uint8_t page,char ch);//显示单个字符
void oled_showstr(uint8_t x,uint8_t page,char *str);//显示字符串
void oled_show(void);							//oled显示内容

#endif