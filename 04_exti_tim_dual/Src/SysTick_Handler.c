/**
 * @file    SysTick_Handler.c
 * @brief   SysTick 1ms 中断：UIF 门控计数，测量 TIM2 ISR 空转期间未清标志的时长
 * @board   Blue Pill, STM32F103C8T6, 8MHz HSI
 * @note    1. UIF 为 rc_w0 型，TIM2 ISR 空转结束前一直为 1，此间 SysTick 每进一次 cnt 加 1（≈ms 数）；
 *          2. 只有 B 组（SysTick 优先级 0 > TIM2 优先级 15）下 SysTick 才能抢占 TIM2 空转计时；
 *          3. 向量表明确函数名为 SysTick_Handler 不可更改；读 CSR 自动清 COUNTFLAG。
 */
 #include "all.h"

volatile unsigned int cnt = 0;

 void SysTick_Handler(void)
 {
	(void)(SysTick->CSR & SysTick_CSR_COUNTFLAG);//读 CSR 清除 COUNTFLAG（位16），防止返回后重复进中断
 	if(TIM2->SR & 1)//TIM2 的 UIF 仍为 1：说明 TIM2 ISR 还没清标志（仍在空转中），按位与比 ==1 稳健
 	{
 		cnt++;//门控计数 +1：1ms 节拍累计，数值近似空转持续毫秒数
 	}

 }
