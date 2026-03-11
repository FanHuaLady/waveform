#include "stm32f10x.h"

void ADC1_Init(void) 
{
    GPIO_InitTypeDef GPIO_InitStruct;
    ADC_InitTypeDef ADC_InitStruct;

    // 开启时钟（GPIOA, GPIOB, ADC1）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOB | RCC_APB2Periph_ADC1, ENABLE);

    // 配置PA0和PB1为模拟输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    // ADC1基本配置
    ADC_InitStruct.ADC_Mode = ADC_Mode_Independent;       // 独立模式
    ADC_InitStruct.ADC_ScanConvMode = DISABLE;            // 单通道模式
    ADC_InitStruct.ADC_ContinuousConvMode = DISABLE;      // 单次转换
    ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; // 软件触发
    ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;   // 数据右对齐
    ADC_InitStruct.ADC_NbrOfChannel = 1;                  // 转换通道数
    ADC_Init(ADC1, &ADC_InitStruct);

    // 使能ADC1
    ADC_Cmd(ADC1, ENABLE);

    // 校准ADC
    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1));          // 等待校准复位完成
    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1));               // 等待校准完成
}

// 读取指定ADC通道的值
uint16_t ADC_ReadChannel(uint8_t channel)
{
    ADC_RegularChannelConfig(ADC1, channel, 1, ADC_SampleTime_55Cycles5); // 配置通道
    ADC_SoftwareStartConvCmd(ADC1, ENABLE);               // 启动转换
    while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));       // 等待转换完成
    return ADC_GetConversionValue(ADC1);                  // 返回转换结果
}

// 读取PA0（ADC1通道0）
uint16_t Read_PA0(void) 
{
    return ADC_ReadChannel(ADC_Channel_0);
}

// 读取PB1（ADC1通道9）
uint16_t Read_PB1(void) 
{
    return ADC_ReadChannel(ADC_Channel_9);
}
