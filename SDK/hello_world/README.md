# hello_world（USART1 + printf + LED 心跳）/ hello_world

本板最小可运行工程：USART1 打印板卡信息与 UID，收到任意字符原样回显，
同时板载 LED 每 500 ms 翻转一次。工程骨架取自本板 `SDK\Applications\SPI_FLASH\`，
器件 / 时钟 / 启动文件 / 下载算法均与其它例程一致。
Minimal demo: prints board info and the UID over USART1, echoes every received
character, and toggles the LED every 500 ms.

## 功能 / Behavior

1. `MX_USART1_UART_Init()` 打开 **USART1，115200 8N1**（PA9 TX / PA10 RX）；
2. `printf` 打印板名、MCU 型号与 96 位 UID；
3. `HAL_UART_Receive_IT()` 单字节中断接收，回调中回显并重新挂起接收；
4. 主循环每 500 ms 翻转 LED（GPIOC GPIO_PIN_1）。

## 编译 / Build

用 Keil MDK 打开 `MDK-ARM\hello_world.uvprojx`，F7 编译、F8 下载
（**0 Error / 0 Warning**）。串口 115200 8N1 查看输出。
