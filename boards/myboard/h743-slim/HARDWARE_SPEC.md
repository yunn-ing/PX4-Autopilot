# myboard H743-Slim — 硬件资源文档

## 核心参数

| 项目 | 配置 |
|------|------|
| MCU | STM32H743VIH6, UFBGA100, 480MHz |
| Flash | 2048 KB |
| HSE | 8 MHz (PH0/PH1) |
| LSE | 未安装 (PC14/PC15 用于 IMU) |
| USB | Type-C Device, CC1/CC2 4.7kΩ 下拉 |
| 调试接口 | SWDIO=PA13, SWCLK=PA14 |
| BOOT | BOOT0 10kΩ 下拉，K1 按键拉高进入 DFU |
| 系统电压 | 3.3V |

---

## 存储器布局

| 起始地址 | 大小 | 用途 |
|----------|------|------|
| 0x08000000 | 128 KB | PX4 Bootloader |
| 0x08020000 | ~1920 KB | PX4 主固件 + 参数 |

---

## SPI 总线

### SPI1 — ICM-42688-P U6 (IMU2)

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| SCK | PA5 | SPI1_SCK |
| MISO | PA6 | SPI1_MISO |
| MOSI | PD7 | SPI1_MOSI |
| CS | PC15 | GPIO, 低有效 |
| INT1 | PB2 | 数据就绪中断 |

### SPI2 — 模拟 OSD

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| SCK | PB13 | SPI2_SCK |
| MISO | PB14 | SPI2_MISO |
| MOSI | PB15 | SPI2_MOSI |
| CS | PB12 | GPIO, 低有效 |
| 晶振 | 27 MHz | OSD 专用 |

芯片推测为 AT7456E/MAX7456 兼容 (DRV_OSD_DEVTYPE_ATXXXX)，需确认丝印/BOM。

### SPI3 — 外部 SPI

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| SCK | PB3 | SPI3_SCK |
| MISO | PB4 | SPI3_MISO (S0) |
| MOSI | PB5 | SPI3_MOSI (S1) |
| CS1 | PD4 | GPIO |
| CS2 | PE2 | GPIO |

### SPI4 — ICM-42688-P U5 (IMU1)

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| SCK | PE12 | SPI4_SCK |
| MISO | PE13 | SPI4_MISO |
| MOSI | PE14 | SPI4_MOSI |
| CS | PC13 | GPIO, 低有效 |
| INT1 | PC14 | 数据就绪中断 |

---

## I²C 总线

### I2C1 — 外部磁力计/外设

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| SCL | PB6 (焊盘 CL1) | 4.7kΩ 上拉 |
| SDA | PB7 (焊盘 DA1) | 4.7kΩ 上拉 |

### I2C2 — 板载 DPS368 气压计

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| SCL | PB10 | |
| SDA | PB11 | |
| 地址 | **0x76** | CSB=高(I²C模式), SDO=接地 |
| 中断 | 未连接 | 使用轮询模式 |

---

## 串口

| 外设 | TX | RX | 流控 | 备注 |
|------|-----|-----|------|------|
| USART1 | PA9 (TX1) | PA10 (RX1) | 无 | NuttX 控制台, 串联 120Ω |
| USART2 | PD5 (TX2) | PD6 (RX2) | 无 | 串联 200Ω |
| USART3 | PD8 (TX3) | PD9 (RX3) | 无 | 串联 200Ω |
| UART4 | PB9 (TX4) | PB8 (RX4) | 无 | 串联 200Ω |
| USART6 | PC6 (TX6) | PC7 (RX6) | 无 | RC 串口, 串联 200Ω |
| UART7 | PE8 (TX7) | PE7 (RX7) | RTS=PE9, CTS=PE10 | 串联 200Ω |
| UART8 | PE1 (TX8) | PE0 (RX8) | 无 | TX8 独立焊盘, RX8 经 J2-4 |

**UART5 不可用**：PB6/PB7 已分配给 I2C1。

**NuttX /dev/tty 编号**：

| 设备 | 外设 |
|------|------|
| /dev/ttyS0 | USART1 |
| /dev/ttyS1 | USART2 |
| /dev/ttyS2 | USART3 |
| /dev/ttyS3 | UART4 |
| /dev/ttyS4 | USART6 |
| /dev/ttyS5 | UART7 |
| /dev/ttyS6 | UART8 |

---

## CAN 总线

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| RX | PD0 | FDCAN1_RX |
| TX | PD1 | FDCAN1_TX |
| Standby | PD3 | 低电平=正常, 高电平=静默 |
| 收发器 | SIT1051ATK/3 | |
| 终端电阻 | 120Ω | 板载固定, 需确认是否在总线末端 |

J1 接口：1=GND, 2=CANL, 3=CANH, 4=4V5。

---

## SD 卡 — SDMMC1 4-bit

| J3 引脚 | 信号 | MCU 引脚 |
|---------|------|----------|
| 1 | DAT1 | PC9 |
| 2 | DAT0 | PC8 |
| 3 | GND | — |
| 4 | CLK | PC12 |
| 5 | 3.3V | — |
| 6 | CMD | PD2 |
| 7 | DAT3 | PC11 |
| 8 | DAT2 | PC10 |

D0~D3、CMD 均有 51kΩ 上拉。无卡检测引脚。

---

## PWM / 电机输出 (12 路)

| 焊盘 | MCU 引脚 | 定时器通道 |
|------|----------|-----------|
| J2-5 | PB0 | TIM3_CH3 |
| J2-6 | PB1 | TIM3_CH4 |
| J2-7 | PA0 | TIM5_CH1 |
| J2-8 | PA1 | TIM5_CH2 |
| S5 | PA2 | TIM5_CH3 |
| S6 | PA3 | TIM5_CH4 |
| S7 | PD12 | TIM4_CH1 |
| S8 | PD13 | TIM4_CH2 |
| S9 | PD14 | TIM4_CH3 |
| S10 | PD15 | TIM4_CH4 |
| S11 | PE5 | TIM15_CH1 |
| S12 | PE6 | TIM15_CH2 |
| LED | PA8 | TIM1_CH1 (灯带输出) |

**预留未启用**：S0=PB4(TIM3_CH1), S1=PB5(TIM3_CH2) — PB4 是 JTAG NJTRST，调试阶段保留。

**定时器分组**：

| 组 | 定时器 | 通道数 | 引脚 |
|----|--------|--------|------|
| 1 | TIM3 | 2 | PB0, PB1 |
| 2 | TIM5 | 4 | PA0, PA1, PA2, PA3 |
| 3 | TIM4 | 4 | PD12, PD13, PD14, PD15 |
| 4 | TIM15 | 2 | PE5, PE6 |

TIM2 为 HRT 系统定时器，不可用于 PWM。

---

## ADC 模拟输入

| 功能 | MCU 引脚 | ADC 通道 | 分压比 | 计算公式 |
|------|----------|---------|--------|----------|
| 主电池电压 | PC0 | ADC1_IN10 | 10k/1k | VBAT × 11 |
| 主电流检测 | PC1 | ADC1_IN11 | 外部传感器 | — |
| 第二电池电压 | PA4 | ADC1_IN18 | 20k/1k | VBAT2 × 21 |
| 第二电流 | PA7 | ADC1_IN7 | 直接输入 | — |
| 空速 | PC4 | ADC1_IN4 | 20k/20k | Airs × 2 |
| RSSI | PC5 | ADC1_IN8 | 200Ω串联 | — |

---

## LED、蜂鸣器、控制 GPIO

| 功能 | MCU 引脚 | 有效电平/备注 |
|------|----------|--------------|
| LED1 (Blue) | PE4 | 低电平亮 |
| LED2 (Red) | PE3 | 低电平亮 |
| LED3 (电源) | 无 MCU 控制 | 3.3V 电源指示灯 |
| LED 灯带 | PA8 | 数字信号输出 (TIM1_CH1) |
| 蜂鸣器 | PA15 | 高电平鸣叫 (经 S8050 驱动) |
| CAN 静默 | PD3 | 低=正常, 高=静默 (10kΩ 上拉) |
| 视频电源 VSW | PD10 | 高电平开启 (默认关闭) |
| 摄像头切换 | PD11 | TS5A3159 控制 |
| 外接 CS1 | PD4 | GPIO 输出 |
| 外接 CS2 | PE2 | GPIO 输出 |
| CK 焊盘 | PB3 | 普通 GPIO |
| C 焊盘 | PA14 | SWCLK |
| D 焊盘 | PA13 | SWDIO |

---

## USB

| 信号 | MCU 引脚 | 备注 |
|------|----------|------|
| D- | PA11 | 22Ω 串联 |
| D+ | PA12 | 22Ω 串联 |
| VBUS 检测 | **无** | 硬件不连接 VBUS 到 MCU |
| 连接器 | Type-C | Device 模式, CC1/CC2 4.7kΩ 下拉 |

---

## 连接器

### J1 — CAN

| 引脚 | 信号 |
|------|------|
| 1 | GND |
| 2 | CANL |
| 3 | CANH |
| 4 | 4V5 |

### J2 — 电源/ESC

| 引脚 | 信号 |
|------|------|
| 1 | VBAT |
| 2 | GND |
| 3 | 主电流检测 (PC1) |
| 4 | RX8 (PE0) |
| 5 | S1 (PB0) |
| 6 | S2 (PB1) |
| 7 | S3 (PA0) |
| 8 | S4 (PA1) |

### J3 — MicroSD

| 引脚 | 信号 |
|------|------|
| 1 | DAT1 (PC9) |
| 2 | DAT0 (PC8) |
| 3 | GND |
| 4 | CLK (PC12) |
| 5 | 3V3 |
| 6 | CMD (PD2) |
| 7 | DAT3 (PC11) |
| 8 | DAT2 (PC10) |

---

## 电源树

```
VBAT → MP9943GQ-Z (buck) → 5V
                              ↓
USB VBUS ──→ D3/D4 (肖特基 OR) → 4V5 → U2 LDO → 3V3 (MCU+数字)
                              ↓              → U7 LDO → VDD (传感器)
                              ↓
                           CAN 收发器供电
```

---

## 待实物验证

| 项目 | 说明 |
|------|------|
| IMU 旋转参数 | 当前 `-R 12` (SPI1) / `-R 26` (SPI4)，需根据 PCB 朝向校正 |
| OSD 型号 | U9 推测 AT7456E/MAX7456，确认丝印后可能需要调整驱动 |
| 电流传感器比例 | PC1(Cur1)、PA7(Cur2) 的 A/V 值取决于外部传感器 |
| VSW/视频切换电平 | PD10/PD11 高/低对应的实际状态需实测 |
| PWM 电机编号 | J2-5~J2-8 的最终逻辑名称 |
| CAN 终端位置 | 如果板子不在总线末端，需移除 R23 |

---

*最后更新：2026-07-31*
