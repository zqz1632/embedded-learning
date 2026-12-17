/**
 * @file    main.c
 * @brief   主程序：初始化 EXTI0（PA0 上升沿中断）与 TIM2（1s 更新中断），验证双中断并存
 * @board   Blue Pill, STM32F103C8T6, 8MHz HSI
 * @note    1. EXTI0 和 TIM2 更新中断同时在 NVIC 使能，各自计数到全局变量；
 *          2. TIM2 时基：8MHz / (PSC+1)=160 分频 = 50kHz，ARR=49999 即 50000 拍，更新周期 1.000s；
 *          3. 主循环为空，全部工作在 ISR 内完成，调试验证时观察 g_EXTI_Count / g_TIM_Count。
 */
#include "all.h"
#include <stdint.h>

volatile unsigned int g_EXTI_Count = 0;
volatile unsigned int g_TIM_Count = 0;

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

/**
 * @brief    EXTI0 与 TIM2 双中断初始化
 * @param    void
 * @return   void
 * @note     时钟使能 → GPIO/AFIO/EXTI 触发配置 → TIM2 时基配置 → NVIC 使能 → 启动计数。
 */
int main(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;//APB2 开 GPIOA（PA0 输入）和 AFIO（EXTI 线分配必需）时钟
	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;//APB1 开 TIM2 时钟，时钟不开定时器不计数
	GPIOA->CRL &= GPIOA_CRL_P0_INIT;//PA0 配置位 CRL[3:0] 清零，避免复位残留配置干扰
	GPIOA->CRL |= GPIOA_CRL_P0_CONFIG;//CNF0=10、MODE0=00：上拉/下拉输入模式，配合 ODR0=0（复位默认值）即下拉输入
	AFIO->EXTICR[0>>3] |= AFIO_EXTICR1_PA0;//EXTICR[0>>3]=EXTICR1，低 4 位写 0：把 EXTI0 中断线分配到端口 A（公式 EXTI->EXTICR[Pin>>3]）
	EXTI->IMR |= EXTI_IMR_P0;//IMR 位 0 置 1：放行线 0 的中断请求到 NVIC（不置位触发也不进中断）
	EXTI->RTSR |= EXTI_RTSR_P0;//RTSR 位 0 置 1：PA0 上升沿触发（按钮松开的跳变沿）
	EXTI->PR = 1;//PR 写 1 清零：清除线 0 可能残留的挂起标志，防使能瞬间误进中断
	TIM2->DIER |= TIM2_DIER_UIE;//DIER 位 0(UIE) 置 1：允许更新（溢出）中断
	TIM2->CNT = 0;//写 0 清零计数器（CNT 为可读写寄存器，直接赋值即可）
	TIM2->PSC = 159;//预分频 160：8MHz / 160 = 50kHz 计数频率
	TIM2->ARR = 49999;//自动重装载 49999：计 50000 拍产生一次更新事件，50kHz / 50000 = 1Hz，即 1s 周期
	*NVIC_ISER0 |= 1u<<6 | 1u<<28;//NVIC 使能 IRQ6(EXTI0) 和 IRQ28(TIM2)，两个中断同时放行
	TIM2->CR1 |= TIM2_CR1_CEN;//CR1 位 0(CEN) 置 1：启动 TIM2 计数，时基开始跑
	for(;;);//主循环空转，中断在后台累计计数
}
