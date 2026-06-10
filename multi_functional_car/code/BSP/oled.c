#include"main.h"
#include"i2c.h" 
#include"oled.h" 
#include"tim.h" 
#include"ultrasound.h" 
#include"battery.h" 
#include"bluetooth.h" 
#include"oledfont.h" 
#include"key.h" 
#include<stdio.h> 

#define oled_addr 0x78

/*写命令*/
void oled_writecmd(uint8_t cmd)
{
	uint8_t buf[2]={0x00,cmd};
	HAL_I2C_Master_Transmit (&hi2c1 ,oled_addr ,buf,2,100);
}


/*写数据*/
void oled_writedata(uint8_t data)
{
	uint8_t buf[2]={0x40,data };
	HAL_I2C_Master_Transmit (&hi2c1 ,oled_addr ,buf,2,100);
}


/*清屏*/
void oled_clear(void )
{
	for(uint8_t page=0;page<8;page++)
	{
		oled_writecmd (0xB0+page);
		oled_writecmd (0x00);
		oled_writecmd (0x10);
		for(uint8_t col=0;col<128;col++)
			oled_writedata(0x00);
	}
}


/*oled初始化*/
void OLED_Init(void)
{
    HAL_Delay(100);                     // 上电延时，等待屏幕稳定
    oled_writecmd(0xAE);               // 关闭显示
    oled_writecmd(0xD5);               // 设置显示时钟分频
    oled_writecmd(0x80);
    oled_writecmd(0xA8);               // 设置多路复用率
    oled_writecmd(0x3F);
		oled_writecmd(0xD3);               // ***设置显示偏移，整体上下移
    oled_writecmd(0x10);
    oled_writecmd(0x40);               // 设置起始行
    oled_writecmd(0x8D);               // 开启电荷泵 (必须)
    oled_writecmd(0x14);
    oled_writecmd(0x20);               // 设置内存寻址模式
    oled_writecmd(0x00);               // 页寻址模式
    oled_writecmd(0xA1);               // ***段重映射 (正常)，水平翻转
    oled_writecmd(0xC0);               // ***COM扫描方向 (正常)，垂直翻转
    oled_writecmd(0xDA);               // COM引脚硬件配置
    oled_writecmd(0x12);
    oled_writecmd(0x81);               // 设置对比度
    oled_writecmd(0xFF);
    oled_writecmd(0xD9);               // 设置预充电周期
    oled_writecmd(0xF1);
    oled_writecmd(0xDB);               // 设置VCOMH电压倍率
    oled_writecmd(0x40);
    oled_writecmd(0xA4);               // 恢复RAM内容显示 (正常)
    oled_writecmd(0xA6);               // 正常显示 (非反色)
    oled_writecmd(0xAF); 		// 开启显示
		oled_clear() ;
}


/*光标位置*/
void oled_location(uint8_t x,uint8_t page)
{
	oled_writecmd(0xB0+page);
	oled_writecmd(0x00+(x&0x0F));
	oled_writecmd(0x10+((x>>4)&0x0F));
}


/*显示单个字符*/
void oled_showch(uint8_t x,uint8_t page,char ch)
{
	oled_location(x,page);
	for(uint8_t i=0;i<6;i++)
		oled_writedata(oled_asc2_1206[ch-' '][2*i+1]);
	oled_location (x,page+1);
	for(uint8_t i=0;i<6;i++)
		oled_writedata(oled_asc2_1206[ch-' '][2*i]);
	
}


/*显示字符串*/
void oled_showstr(uint8_t x,uint8_t page,char *str)
{
	while(*str )
	{
		oled_showch(x,page,*str++);
		x+=6;
		if(x>128)
		{
			x=0;
			page+=2;
		}
	}
}

/*--------------------------------------------------------------*/
/*oled显示内容*/
void oled_show(void)
{
		char buf[40];
		/*整车状态*/
		oled_showstr (0,0,"State:ON");
		if(back==0)
		{
			/*超声波测距*/
			sprintf(buf ,"distance:%3dcm",(int)distance );
			oled_showstr(0,2,buf );
			
			/*电池电量*/
			sprintf(buf,"battery:%4.2fv",battery );
			oled_showstr(0,4,buf);
			
			/*轮速*/
			sprintf (buf ,"speed:%2d",motor_lspeed);
			oled_showstr(0,6,buf);
		}
		else 
		{
			oled_clear();
			oled_showstr (0,0,"Stata:ON");
			oled_showstr (0,6,"BCAKING");	//后退显示
		}	
}
