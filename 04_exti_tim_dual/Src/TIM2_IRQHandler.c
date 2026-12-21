/**
 * @file    TIM2_IRQHandler.c
 * @brief   TIM2 更新中断服务程序：1s 周期计数
 * @board   Blue Pill, STM32F103C8T6, 8MHz HSI
 * @note    1. TIM2 状态寄存器 UIF 是 rc_w0 类型：读清零无效，必须写 0 清零；
 *          2. 向量表明确函数名为 TIM2_IRQHandler，不可更改；
 *          3. ISR 要短，只清标志和计数，禁止延时等阻塞操作。
 */

#include "all.h"
#include <stdint.h>
volatile unsigned int spin;//空转循环变量：声明为 volatile 防编译器优化掉循环
volatile unsigned int SPIN_COUNT;//空转圈数：经 B 组 cnt 标定为 1200000，实测约 3.0s
/**
 * @brief    TIM2 中断服务函数：每 1s 产生一次更新中断，g_TIM_Count 加一
 * @param    void
 * @return   void
 * @note     UIF 为 rc_w0 类型（写 0 清零），故直接给 SR 整体赋 0；
 *           只用于更新中断时 SR 里无其他有效标志，整体清 0 是安全的。
 */
void TIM2_IRQHandler(void)
{
	SPIN_COUNT = 1200000u;
	for (spin = 0; spin < SPIN_COUNT; spin++) {
	    ;    /* 故意什么都不做 */
	}
	*NVIC_ICPR0 |= 1u<<28;//清除 NVIC 内 IRQ28 的挂起位，双保险防重复进入
	TIM2->SR = TIM2_SR_UIF_CLR;//SR 位 0(UIF) 写 0 清零：不清的话更新中断会持续挂起反复进入
	g_TIM_Count++;//1s 周期计数 +1，volatile 保证主循环/调试器能读到最新值
}
