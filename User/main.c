#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "AD.h"
#include "Key.h"

//用于存储测量值的数组
uint16_t Data[128]={0};

//初始化数组，使所有值为中间值63
void Map()
{
	int i=0;
	for(i=0;i<128;i++)
	{
		Data[i]=63;
	}
}

//修改数据移动方向：新数据从右侧加入，旧数据向左移动
void Move(uint16_t record)
{	
	int i=0;
	//数据向左移动一位（为新数据腾出最右侧位置）
	for(i=0;i<127;i++)
	{
		Data[i] = Data[i+1];  //左侧数据等于右侧相邻数据
	}
	
	//处理新数据（保持原有的y轴转换逻辑）
	record=(float)record/1000*63;
	record = (63-record+20);
	record=(uint16_t)record;
	if(record > 63)
	{
		record = 0;
	}
	
	//新数据存入最右侧位置（127是最右索引）
	Data[127] = record;
}

//绘制波形：从右向左绘制（最右侧是最新数据）
void Display()
{
	int lastx=0;										//上一个点的x坐标
	int lasty=0;										//上一个点的y坐标
	int x=0;											//当前点x坐标
	int y=Data[0];										//当前点y坐标
	
	for(int i=0;i<128;i++)
	{
		lastx = x;
		lasty = y;
		x = i;                  //x坐标从0到127（左到右）
		y = Data[i];            //数据已调整为从左到右是旧到新
		
		//连接相邻点形成连续波形
		OLED_DrawLine(lastx, lasty, x, y);
	}
}

int main(void)
{
	Map();
	OLED_Init();
	ADC1_Init();
	Key_Init();
	
	while(1)
	{
		OLED_Clear();											//清屏
		Move(Read_PB1()+100);										//数据更新（新数据从右侧加入）
		Display();												//图样渲染
		OLED_Update();											//将波形显示在屏幕上
	}
}
