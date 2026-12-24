# embedded-learning
嵌入式学习记录仓库

## 工程索引

| 编号 | 工程 | 说明 |
|---|---|---|
| 02 | [systick_int_led](02_systick_int_led/) | SysTick 中断翻转 LED，每 500ms 翻转一次 PC13 |
| 03 | [soft_PWM](03_soft_PWM/) | 软件 PWM 呼吸灯，100Hz PWM / 1Hz 正弦 |
| 04 | [exti_tim_dual](04_exti_tim_dual/) | EXTI0 上升沿中断 + TIM2 更新中断（1s），双中断计数 |
| 05 | [uart_echo](05_uart_echo/) | USART1 轮询收发回显（115200 8N1），上电横幅 + LED 联动 |

各工程的详细笔记与踩坑记录，见对应文件夹内的 README。
