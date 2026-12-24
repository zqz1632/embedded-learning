/**
 * @file    main.c
 * @brief   主程序：USART1（115200 8N1）轮询收发——上电发送横幅，主循环把收到的字节原样回显并翻转 PC13
 * @board   Blue Pill, STM32F103C8T6, 8MHz HSI（APB2 不分频，PCLK2 = 8MHz）
 * @note    1. 纯轮询实现，不用中断/HAL/CMSIS，PA9=TX、PA10=RX（默认引脚，不重映射）；
 *          2. 引脚接 USB 转 TTL（CH340）：PA9→RXD，PA10→TXD，共地；
 *          3. 写 DR 前必等 TXE=1（否则覆盖 TDR 里还没搬走的字节）；读 DR 自动清 RXNE。
 */
#include <stdint.h>
#include "all.h"
#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif
const char msg[] =  "USART1 OK\r\n";//上电横幅（含回车换行），末尾 '\0' 用作字符串结束标记

/**
 * @brief    USART1 + GPIO 初始化、发横幅、轮询回显主循环
 * @param    void
 * @return   void
 * @note     初始化顺序：开时钟 → 配引脚复用模式 → 配 BRR（UE=0 时配置）→ 最后写 CR1 开 UE/TE/RE。
 */
int main(void)
{

	unsigned char byte;//临时存一帧收到的字节（串口帧 8 位，用 unsigned char 正好一字节）
	RCC->APB2ENR |=RCC_APB2ENR_IOPCEN |RCC_APB2ENR_IOPAEN |RCC_APB2ENR_USART1EN;//APB2 同时开 GPIOC(LED)、GPIOA(串口引脚)、USART1 外设时钟
	GPIOA->CRH &= GPIOA_CRH_P9_INIT;//先清 PA9 配置位 CRH[7:4]，避免旧配置干扰
	GPIOA->CRH |= 0xBu<<4;//CNF9=10、MODE9=11：复用推挽输出 50MHz——把焊盘从 GPIO ODR 切给 USART1_TX 控制
	GPIOA->CRH &= GPIOA_CRH_P10_INIT;//先清 PA10 配置位 CRH[11:8]
	GPIOA->CRH |= 4u<<8;//CNF10=01、MODE10=00：浮空输入——关掉输出驱动器防对顶，电平交给 USART1 采样
	GPIOC->CRH &= GPIOC_CRH_P13_INIT;//先清 PC13 配置位 CRH[23:20]
	GPIOC->CRH |= 2u<<20;//CNF13=00、MODE13=10：通用推挽输出 2MHz
	GPIOC->BSRR = GPIOC_BSRR_P13_LED_OFF;//BSRR 直写（只写寄存器禁 |=）：初始 ODR13=1，板载 LED 熄灭
	USART1->BRR = 8000000/115200;//波特率分频：8000000/115200=69（0x45），实际 115942Hz，误差 +0.64%（远小于 2% 容忍线）
	USART1->CR1 |= USART1_CR1_UE |USART1_CR1_TE |USART1_CR1_RE;//参数配好后最后使能：UE 总开关 + TE 发送 + RE 接收
	for(int i=0;msg[i] != '\0';i++)//发送上电横幅：遇 '\0' 停止（"USART1 OK\r\n" 共 10 字节）
	{
		while(!(USART1->SR & USART1_SR_TXE));//阻塞等待 TDR 空（TXE=1 表示上一个字节已搬进移位寄存器），防止写新字节覆盖
		USART1->DR = msg[i];//写入 DR：硬件清 TXE，字节经移位寄存器从 PA9 按 8N1 帧格式串行推出
	};
	for(;;)
	{
		if(USART1->SR & USART1_SR_RXNE)//非阻塞查询接收缓冲非空（SR 位是 0x20，条件用非 0 判断即可，禁写 ==1）
			{
				if(GPIOC->ODR & 1u<<13)//读取 ODR 位13，判断 PC13 当前输出电平（每收到 1 字节翻转一次 LED）
				{
					GPIOC->BSRR = GPIOC_BSRR_P13_LED_ON;//当前为 1（灯灭）→ BSRR 高 16 位写 1 复位 ODR13，PC13 拉低，点亮 LED
				}
				else
				{
					GPIOC->BSRR =GPIOC_BSRR_P13_LED_OFF;//当前为 0（灯亮）→ BSRR 低 16 位写 1 置位 ODR13，PC13 拉高，熄灭 LED
				}
				byte = USART1->DR;//读 DR 取出接收字节：硬件同时自动清 RXNE（此时字节已存进局部变量，可安全等发送）
				while(!(USART1->SR & USART1_SR_TXE));//等 TDR 空再写回显字节（连续发几字节时上一字节可能还在 TDR 里）
				USART1->DR = byte;//写 DR 把刚收到的字节原样从 TX 发回电脑（读走再写回，收发互不影响）
			};

	}

}
