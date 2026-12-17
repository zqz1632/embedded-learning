/**
 * @file    EXTI0_IRQHandler.c
 * @brief   EXTI0 中断服务程序：PA0 上升沿计数
 * @board   Blue Pill, STM32F103C8T6, 8MHz HSI
 * @note    1. EXTI 的挂起标志在 EXTI->PR，必须写 1 清零，否则返回即重入；
 *          2. 向量表明确函数名为 EXTI0_IRQHandler，不可更改；
 *          3. ISR 要短，只清标志和计数，禁止延时等阻塞操作。
 */

#include "all.h"
#include <stdint.h>

/**
 * @brief    EXTI0 中断服务函数：PA0 每来一个上升沿，g_EXTI_Count 加一
 * @param    void
 * @return   void
 * @note     EXTI 挂起标志是"写 1 清零"，PR = 1 只清线 0，其余线不受影响。
 */
void EXTI0_IRQHandler(void)
{
	*NVIC_ICPR0 |= 1u<<6;//清除 NVIC 内 IRQ6 的挂起位，双保险防重复进入
	EXTI->PR = 1;//EXTI 挂起寄存器位 0 写 1 清零：不清的话 CPU 返回后立即再次进入本函数
	g_EXTI_Count++;//上升沿计数 +1，volatile 保证主循环/调试器能读到最新值
}
