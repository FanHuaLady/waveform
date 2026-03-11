#include "stm32f10x.h"                  // Device header

//声明该变量存在，这样可以跨文件使用变量
//extern uint16_t Num;
void Timer_Init(void)
{
	//注意：用TIM2定时器 用PA0 PA1 PA2 PA3 对应 CH1 CH2 CH3 CH4
	//		用TIM3定时器 用PA6 PA7 PB0 PB1 对应 CH1 CH2 CH3 CH4
	
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);//对
	//作用：打开时钟
	
	
	
	
	
    //函数选择：		//时基单元的时钟选择部分
	//TIM_InternalClockConfig(参数1) 						//内部时钟
	//TIM_ITRxExternalClockConfig(参数1,参数2) 				//ITRx其他定时器的时钟
	//TIM_TIxExternalClockConfig(参数1, 参数2,参数3, 参数4);//TIx捕获通道的时钟
	//TIM_ETRClockMode1Config(参数1, 参数2, 参数3,参数4);	//ETR通过外部时钟模式1输入的时钟
	//TIM_ETRClockMode2Config(参数1, 参数2, 参数3, 参数4);	//ETR通过外部时钟模式2输入的时钟
	
    TIM_InternalClockConfig(TIM1);		//可省略
    //作用：选择内部时钟
	//参数1：TIMx
	
	
	
	
	
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	//作用：设置结构体
	
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	//作用：指定时钟分频
	//选则：TIM_CKD_DIV1	TIM_CKD_DIV2	TIM_CKD_DIV4
	//翻译：不分频	2分频	4分频
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	//作用：计数器模式
	//选择：TIM_CounterMode_Up	TIM_CounterMode_Down	TIM_CounterMode_CenterAligned1	TIM_CounterMode_CenterAligned2	TIM_CounterMode_CenterAligned3  
	//翻译：向上计数	向下计数	中央对称
    TIM_TimeBaseInitStructure.TIM_Period = 10000 - 1;
	//作用：输入ARR自动重装器的值
    TIM_TimeBaseInitStructure.TIM_Prescaler = 720 - 1;				//公式
	//作用：输入PSC预分频器的值										//定时频率=72M/(PSC+1)/(ARR+1)
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;			//=CK_CNT/(ARR+1)
	//作用：输入重复计数器的值
	//注意：这个只有高级计数器才有，给0即可
    TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStructure);
	//作用：初始化时基单元
	//参数1：TIMx
	//参数2：准备好的结构体地址
    
	
	
	
	
    TIM_ClearFlag(TIM1, TIM_FLAG_Update);
	//作用：手动清除更新中断标志位，避免刚初始化完进入中断
	//参数1：TIMx
	//参数2：TIM_IT_Update	TIM_IT_CC1	TIM_IT_CC2	TIM_IT_CC3	TIM_IT_CC4	TIM_IT_COM	TIM_IT_Trigger	TIM_IT_Break
	//翻译：更新中断
	
	
	
	
	
    TIM_ITConfig(TIM1,TIM_IT_Update,ENABLE);
    //作用：使能中断输出信号										//对应图中“中断输出控制”
	//参数1：TIMx
	//参数2：选择中断模式
	//选择：TIM_IT_Update	TIM_IT_CC1	TIM_IT_CC2	TIM_IT_CC3	TIM_IT_CC4	TIM_IT_COM	TIM_IT_Trigger	TIM_IT_Break       
	//翻译：更新中断
	//参数3：新的状态 选择 ENABLE DISABLE
	
	
	
	
	
	
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    //作用：NVIC优先级分组
	//选择：NVIC_PriorityGroup_0	NVIC_PriorityGroup_1	NVIC_PriorityGroup_2	NVIC_PriorityGroup_3	NVIC_PriorityGroup_4
	//翻译：0组	1组	2组	3组	4组
	
    NVIC_InitTypeDef NVIC_InitStruct;
	//作用：设置结构体
	
    NVIC_InitStruct.NVIC_IRQChannel = TIM1_UP_IRQn;
	//作用：指定中断通道
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	//指定中断通道是使能还是失能
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 2;
	//指定所选通道的抢占优先级
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
	//指定所选通道的和响应优先级
    NVIC_Init(&NVIC_InitStruct);
	//作用：初始化NVIC
    
    TIM_Cmd(TIM1,ENABLE);
	//作用：使能计数器												//对应图中“运行控制”
	//参数1：TIMx
	//参数2：新的状态 选择 ENABLE
}

/*//模板
void TIM2_IRQHandle(void)
{
    if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
    {
        TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
    }
    
}
*/

//笔记
//TIM_PrescalerConfig(TIM_TypeDef* TIMx, uint16_t Prescaler, uint16_t TIM_PSCReloadMode);
//作用：单独改预分频器值
//参数1：TIMx
//参数2：输入预分频器值
//参数3：选择模式
//选择：TIM_PSCReloadMode_Update	TIM_PSCReloadMode_Immediate
//翻译：在更新事件生效 立即生效

//TIM_CounterModeConfig(TIM_TypeDef* TIMx, uint16_t TIM_CounterMode);
//作用：改变计数器的计数模式
//参数1：TIMx
//参数2：选择新的计数模式










