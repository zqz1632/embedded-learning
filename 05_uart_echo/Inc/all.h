/**
 * @file    all.h
 * @brief   寄存器映射定义：RCC / GPIO / USART1（另含沿用自 04 的 SysTick / EXTI / TIM2 定义）
 * @board   Blue Pill, STM32F103C8T6, 8MHz HSI
 * @note    本工程不使用 HAL/CMSIS，直接按寄存器地址操作硬件；
 *          结构体成员顺序与硬件寄存器偏移一一对应（相邻成员相差 4 字节），
 *          通过"基地址强制转为结构体指针"的方式访问寄存器。
 */

#ifndef ALL_H
#define ALL_H


/*------------------------------ SysTick 寄存器 ------------------------------*/

/**
 * @brief   SysTick 寄存器组（Cortex-M3 内核私有外设，与芯片厂商无关）
 */
typedef struct
{
	volatile unsigned int CSR;//控制及状态寄存器，偏移 0x00
	volatile unsigned int RVR;//重装载数值寄存器，偏移 0x04
	volatile unsigned int CVR;//当前数值寄存器，偏移 0x08，写任意值清零
	volatile unsigned int CALIB;//校准数值寄存器，偏移 0x0C
}SysTick_t;
#define SysTick_CSR_COUNTFLAG (1u<<16)//计满标志位：计数到 0 时置 1，读 CSR 自动清零
#define SysTick_CSR_CLKSOURCE (1u<<2)//时钟源选择位：0 = 外部时钟(内核时钟/8)，1 = 内部时钟(内核时钟)
#define SysTick_CSR_TICKINT (1u<<1)//异常请求使能位：1 = 计数到 0 时产生 SysTick 异常
#define SysTick_CSR_ENABLE (1u<<0)//计数器使能位：1 = 启动 SysTick 计数
#define SysTick ((SysTick_t *)0xE000E010)//SysTick 基地址，Cortex-M3 内核外设固定地址
#define SYS_CLK_FREQ (8000000)//内核时钟频率 8MHz（HSI 直接作内核时钟，未经过 PLL 倍频）

/*------------------------------- RCC 寄存器 -------------------------------*/

/**
 * @brief   RCC 寄存器组（复位与时钟控制，偏移按参考手册排列）
 * @note    用到哪个外设，就必须先开它的时钟，否则外设不响应任何操作。
 */
typedef struct
{
	volatile unsigned int CR;//时钟控制寄存器，偏移 0x00
	volatile unsigned int CFGR;//时钟配置寄存器，偏移 0x04
	volatile unsigned int CIR;//时钟中断寄存器，偏移 0x08
	volatile unsigned int APB2RSTR;//APB2 外设复位寄存器，偏移 0x0C
	volatile unsigned int APB1RSTR;//APB1 外设复位寄存器，偏移 0x10
	volatile unsigned int AHBENR;//AHB外设时钟使能寄存器，偏移 0x14
	volatile unsigned int APB2ENR;//APB2 外设时钟使能寄存器，偏移 0x18
	volatile unsigned int APB1ENR;//APB1 外设时钟使能寄存器，偏移 0x1C
	volatile unsigned int BDCR;//备份域控制寄存器，偏移 0x20
	volatile unsigned int CSR;//控制/状态寄存器，偏移 0x24
}RCC_t;
#define RCC ((RCC_t *)0x40021000)//RCC 寄存器组基地址
#define RCC_APB2ENR_IOPCEN (1u<<4)//1使能0关闭：GPIOC 时钟
#define RCC_APB2ENR_IOPAEN (1u<<2)//1使能0关闭：GPIOA 时钟
#define RCC_APB2ENR_AFIOEN (1u<<0)//1使能0关闭：AFIO 时钟，使用 EXTI 必须先开它
#define RCC_APB2ENR_USART1EN (1u<<14)//1使能0关闭：USART1 时钟
#define RCC_APB1ENR_TIM2EN (1u<<0)//1使能0关闭：TIM2 时钟，TIM2 挂载在 APB1 总线上

/*------------------------------- GPIO 寄存器 -------------------------------*/

/**
 * @brief   GPIO 端口寄存器组（共 7 个 32 位寄存器，各占 4 字节）
 * @note    CRL/CRH 中每个管脚占 4 位：MODE[1:0] 配置输入/输出方向及输出速度，
 *          CNF[1:0] 配置具体的输入/输出模式。
 */
typedef struct
{
	volatile unsigned int CRL;//端口配置低寄存器：管脚 0~7，偏移 0x00
	volatile unsigned int CRH;//端口配置高寄存器：管脚 8~15，偏移 0x04
	volatile unsigned int IDR;//端口输入数据寄存器，偏移 0x08，只读
	volatile unsigned int ODR;//端口输出数据寄存器，偏移 0x0C
	volatile unsigned int BSRR;//端口位设置/清除寄存器，偏移 0x10，只写；低 16 位置 1 置位 ODR，高 16 位置 1 复位 ODR，原子操作
	volatile unsigned int BRR;//端口位清除寄存器，偏移 0x14，只写
	volatile unsigned int LCKR;//端口配置锁定寄存器，偏移 0x18
}GPIO_t;
#define GPIOA ((GPIO_t *)0x40010800)//GPIOA 基地址，挂载在 APB2 总线上，参考手册P115
#define GPIOA_CRH_P9_INIT (~(0xFu<<4))//PA9 配置位掩码：清空 CRH[7:4]（MODE0/CNF0），避免旧配置干扰
#define GPIOA_CRH_P10_INIT (~(0xFu<<8))//PA10 配置位掩码：清空 CRH[11:8]（MODE10/CNF10），避免旧配置干扰
#define GPIOC ((GPIO_t *)0x40011000)//GPIOC 基地址，挂载在 APB2 总线上，参考手册P115
#define GPIOC_CRH_P13_INIT (~(0xFu<<20))//PC13 配置位掩码：清空 CRH[23:20]（MODE13/CNF13）
#define GPIOC_BSRR_P13_LED_OFF (1u<<13)//BSRR 低 16 位写 1：置位 ODR13=1，PC13 输出高电平，熄灭 LED
#define GPIOC_BSRR_P13_LED_ON (1u<<29)//BSRR 高 16 位写 1（bit29 = 16+13）：复位 ODR13=0，PC13 输出低电平，点亮 LED
/*------------------------------- AFIO 寄存器 -------------------------------*/

/**
 * @brief   AFIO 寄存器组（复用功能 I/O，EXTI 中断线分配在这里配置）
 * @note    EXTI 线 0~15 与端口的对应关系由 EXTICR[4] 决定：EXTICR[n] 管 EXTI[4n+0..3]，
 *          即 EXTI->EXTICR[Pin>>3] 选中目标寄存器。
 */
typedef struct
{
	volatile unsigned int EVCR;//事件控制寄存器(AFIO_EVCR)，偏移 0x00
	volatile unsigned int MAPR;//复用重映射和调试I/O配置寄存器(AFIO_MAPR)，偏移 0x04
	volatile unsigned int EXTICR[4];//外部中断配置寄存器(AFIO_EXTICRn)共四个，偏移 0x08~0x14；EXTICR[n] 的低 4 位决定 EXTI[4n] 连到哪个端口
}AFIO_t;
#define AFIO ((AFIO_t *)0x40010000)//AFIO 基地址，挂载在 APB2 总线上
#define AFIO_EXTICR1_PA0 (0u<<0)//将0号中断线配给 PA：EXTICR1[3:0]=0000 表示 EXTI0 来源为端口 A

/*------------------------------- EXTI 寄存器 -------------------------------*/

/**
 * @brief   EXTI 寄存器组（外部中断/事件控制器）
 * @note    触发配置三件套：RTSR/FTSR 选边沿，IMR 放行到 NVIC，PR 是挂起标志（写 1 清零）。
 */
typedef struct
{
	volatile unsigned int IMR;//中断屏蔽寄存器(EXTI_IMR)，偏移 0x00：位 n=1 放行线 n 的中断请求到 NVIC
	volatile unsigned int EMR;//事件屏蔽寄存器(EXTI_EMR)，偏移 0x04：位 n=1 允许线 n 触发事件
	volatile unsigned int RTSR;//上升沿触发选择寄存器(EXTI_RTSR)，偏移 0x08：位 n=1 线 n 上升沿触发
	volatile unsigned int FTSR;//下降沿触发选择寄存器(EXTI_FTSR)，偏移 0x0C：位 n=1 线 n 下降沿触发
	volatile unsigned int SWIER;//软件中断事件寄存器(EXTI_SWIER)，偏移 0x10：写 1 可软件触发线 n
	volatile unsigned int PR;//挂起寄存器(EXTI_PR)，偏移 0x14：位 n=1 表示线 n 有挂起的请求，写 1 清零（写 0 无效）
}EXTI_t;
#define EXTI ((EXTI_t *)0x40010400)//EXTI 基地址
#define EXTI_IMR_P0 (1u<<0)//开放来自线0上的中断请求。PA0
#define EXTI_RTSR_P0 (1u<<0)//允许输入线0上的上升沿触发(中断和事件)

/*------------------------------- TIM2 寄存器 -------------------------------*/

/**
 * @brief   TIM2 寄存器组（通用定时器，16 位计数器，挂载在 APB1 总线）
 * @note    更新周期 = (PSC+1) × (ARR+1) / TIMxCLK；本工程 TIMxCLK=8MHz。
 */
typedef struct
{
	volatile unsigned int CR1;//控制寄存器 1(TIMx_CR1)，偏移 0x00：CEN 位启动计数
	volatile unsigned int CR2;//控制寄存器 2(TIMx_CR2)，偏移 0x04
	volatile unsigned int SMCR;//从模式控制寄存器(TIMx_SMCR)，偏移 0x08
	volatile unsigned int DIER;//DMA/中断使能寄存器(TIMx_DIER)，偏移 0x0C：UIE 位允许更新中断
	volatile unsigned int SR;//状态寄存器(TIMx_SR)，偏移 0x10：UIF 位是更新中断标志，rc_w0 类型（写 0 清零）
	volatile unsigned int EGR;//事件产生寄存器(TIMx_EGR)，偏移 0x14：UG 位软件产生更新事件
	volatile unsigned int CCMR1;//捕获/比较模式寄存器 1(TIMx_CCMR1)，偏移 0x18
	volatile unsigned int CCMR2;//捕获/比较模式寄存器 2(TIMx_CCMR2)，偏移 0x1C
	volatile unsigned int CCER;//捕获/比较使能寄存器(TIMx_CCER)，偏移 0x20
	volatile unsigned int CNT;//计数器(TIMx_CNT)，偏移 0x24：写 0 清零
	volatile unsigned int PSC;//预分频器(TIMx_PSC)，偏移 0x28：实际分频 = PSC+1
	volatile unsigned int ARR;//自动重装载寄存器(TIMx_ARR)，偏移 0x2C：计数 0 到 ARR 后产生更新事件
	volatile unsigned int CCR1;//捕获/比较寄存器 1(TIMx_CCR1)，偏移 0x30
	volatile unsigned int CCR2;//捕获/比较寄存器 2(TIMx_CCR2)，偏移 0x34
	volatile unsigned int CCR3;//捕获/比较寄存器 3(TIMx_CCR3)，偏移 0x38
	volatile unsigned int CCR4;//捕获/比较寄存器 4(TIMx_CCR4)，偏移 0x3C
	volatile unsigned int DCR;//DMA控制寄存器(TIMx_DCR)，偏移 0x48
	volatile unsigned int DMAR;//连续模式的DMA地址(TIMx_DMAR)，偏移 0x4C
}TIM_t;
#define TIM2 ((TIM_t *)0x40000000)//TIM2 基地址，挂载在 APB1 总线上
#define TIM2_CR1_CEN (1u<<0)//使能计数器。在单脉冲模式下，当发生更新事件时，CEN被自动清除。
#define TIM2_DIER_UIE (1U<<0)//允许更新中断 (Update interrupt enable)
#define TIM2_SR_UIF_CLR (0U<<0)//更新中断标记 (Update interrupt flag) 位0：产生更新事件时硬件置 1，rc_w0 类型，写 0 清零（故直接给 SR 赋 0 清 UIF）

/*------------------------------- NVIC 寄存器 -------------------------------*/

/**
 * @brief   NVIC 部分寄存器（只定义用到的两个，Cortex-M3 内核固定地址）
 * @note    ISER 写 1 使能中断号对应的通道；ICPR 写 1 清除挂起状态。
 *          EXTI0 是 IRQ6，TIM2 是 IRQ28（参考手册中断向量表）。
 */
#define NVIC_base (0xE000E100)//NVIC 寄存器组基地址
#define NVIC_ICPR0 ((volatile unsigned int *)(NVIC_base + 0x180))//中断清除挂起寄存器 0：位 n 写 1 清除 IRQn 的挂起状态
#define NVIC_ISER0 ((volatile unsigned int *)(NVIC_base))//中断使能寄存器 0：位 n 写 1 使能 IRQn
#define NVIC_EXTI0 ((volatile unsigned char *)(NVIC_base + 0x306))//EXTI0
#define NVIC_TIM2 ((volatile unsigned char *)(NVIC_base + 0x31c))//TIM2

/*------------------------------ USART1 寄存器 ------------------------------*/

/**
 * @brief   USART1 寄存器组（串行通信接口，偏移 0x00~0x14，挂载在 APB2 总线）
 * @note    DR 地址对 CPU 只有一个，但硬件内部写 DR 进 TDR（发送）、读 DR 从 RDR（接收）取数，互不干扰。
 */
typedef struct
{
	volatile unsigned int SR;//状态寄存器，偏移 0x00：TXE(bit7) TDR 空，TC(bit6) 发送完成，RXNE(bit5) 接收非空，ORE(bit3) 溢出错误
	volatile unsigned int DR;//数据寄存器，偏移 0x04：写 = 送 TDR 发送，读 = 取 RDR 接收值（读 DR 自动清 RXNE）
	volatile unsigned int BRR;//波特率寄存器，偏移 0x08：OVER16 模式下分频值 = PCLK / 波特率
	volatile unsigned int CR1;//控制寄存器1，偏移 0x0C：UE(bit13) 使能、TE(bit3) 发送使能、RE(bit2) 接收使能、RXNEIE(bit5) 接收中断使能
	volatile unsigned int CR2;//控制寄存器2，偏移 0x10：STOP[13:12] 停止位位数等
	volatile unsigned int CR3;//控制寄存器3，偏移 0x14：流控、DMA 使能等
}USART1_t;
#define USART1 ((USART1_t *)(0x40013800))//USART1 基地址，挂载在 APB2 总线上
#define USART1_SR_TXE (1u<<7)//发送数据寄存器空标志：写 DR 后清 0，TDR 内容搬进移位寄存器后硬件自动置 1（发新字节前必须先等它为 1）
#define USART1_SR_RXNE (1u<<5)//接收数据寄存器非空标志：收到一帧数据后硬件置 1，读 DR 后自动清 0
#define USART1_CR1_UE (1u<<13)//串口总使能位：1 = 使能 USART（须在 BRR/CR1 参数配好后最后打开）
#define USART1_CR1_TE (1u<<3)//发送器使能位：1 = 使能发送（打开后 TX 先输出一段空闲高电平 preamble）
#define USART1_CR1_RE (1u<<2)//接收器使能位：1 = 使能接收（开始采样 RX 引脚）
#endif /* ALL_H */
