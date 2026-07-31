# myboard H743-Slim — 硬件资源文档

## 已由原理图确认的资源

### MCU 核心

| 项目 | 配置 |
|------|------|
| MCU | STM32H743VIH6, UFBGA100, 480MHz |
| Flash | 2048 KB |
| HSE | 8 MHz (PH0/PH1) |
| LSE | 未安装, PC14/PC15 已用于 IMU — **必须禁用** |
| 系统电压 | 3.3V |
| SWD | SWDIO=PA13, SWCLK=PA14 |
| BOOT | BOOT0 10kΩ 下拉, K1 按键拉高进入 DFU |
| USB | Type-C Device, CC1/CC2 4.7kΩ 下拉, D-=PA11 22Ω, D+=PA12 22Ω |
| USB VBUS 检测 | **无** — 硬件不连接 VBUS 到 MCU, PA8 是 LED |

### 存储器布局

| 起始地址 | 大小 | 用途 |
|----------|------|------|
| 0x08000000 | 128 KB | PX4 Bootloader |
| 0x08020000 | ~1920 KB | PX4 主固件 |

### SPI 总线

#### SPI1 — ICM-42688-P U6 (IMU2)
| 信号 | MCU | 备注 |
|------|-----|------|
| SCK | PA5 | |
| MISO | PA6 | |
| MOSI | PD7 | |
| CS | PC15 | 低有效 |
| INT1 | PB2 | 数据就绪中断 |

#### SPI2 — 模拟 OSD (推测 AT7456E/MAX7456)
| 信号 | MCU | 备注 |
|------|-----|------|
| SCK | PB13 | |
| MISO | PB14 | |
| MOSI | PB15 | |
| CS | PB12 | 低有效 |
| 晶振 | 27 MHz | OSD 专用 |

> 芯片型号尚未从丝印/BOM 确认，当前使用 `DRV_OSD_DEVTYPE_ATXXXX`。

#### SPI3 — 外部 SPI 总线

| 信号 | MCU | 备注 |
|------|-----|------|
| SCK | PB3 | |
| MISO | PB4 | 与 S0 共用 |
| MOSI | PB5 | 与 S1 共用 |
| CS1 | PD4 | |
| CS2 | PE2 | |

#### SPI4 — ICM-42688-P U5 (IMU1)

| 信号 | MCU | 备注 |
|------|-----|------|
| SCK | PE12 | |
| MISO | PE13 | |
| MOSI | PE14 | |
| CS | PC13 | 低有效 |
| INT1 | PC14 | 数据就绪中断 |

### I²C 总线

#### I2C1 — 外部磁力计/外设

| 信号 | MCU | 备注 |
|------|-----|------|
| SCL | PB6 (CL1) | 4.7kΩ 上拉 |
| SDA | PB7 (DA1) | 4.7kΩ 上拉 |

板载无磁力计。

#### I2C2 — 板载 DPS368 气压计

| 信号 | MCU | 备注 |
|------|-----|------|
| SCL | PB10 | |
| SDA | PB11 | |
| 地址 | **0x76 (118)** | CSB=高(I²C), SDO=接地 |
| 中断 | 未连接 | 轮询模式 |

### 串口

| 外设 | TX | RX | 流控 | NuttX 设备 |
|------|-----|-----|------|-----------|
| USART1 | PA9 | PA10 | 无 | /dev/ttyS0 |
| USART2 | PD5 | PD6 | 无 | /dev/ttyS1 |
| USART3 | PD8 | PD9 | 无 | /dev/ttyS2 |
| UART4 | PB9 | PB8 | 无 | /dev/ttyS3 |
| USART6 | PC6 | PC7 | 无 | /dev/ttyS4 |
| UART7 | PE8 | PE7 | RTS=PE9,CTS=PE10 | /dev/ttyS5 |
| UART8 | PE1 | PE0 | 无 | /dev/ttyS6 |

UART5 不可用：PB6/PB7 已分配给 I2C1。

**默认串口分配**：

| 功能 | 串口 |
|------|------|
| Console (NuttX) | USART1 /dev/ttyS0 |
| GPS1 | USART2 /dev/ttyS1 |
| TEL1 | USART3 /dev/ttyS2 |
| TEL2 | UART4 /dev/ttyS3 |
| RC | USART6 /dev/ttyS4 |
| TEL3 | UART7 /dev/ttyS5 |
| TEL4 | UART8 /dev/ttyS6 |

### CAN

| 信号 | MCU | 备注 |
|------|-----|------|
| RX | PD0 | FDCAN1_RX |
| TX | PD1 | FDCAN1_TX |
| Standby | PD3 | 低=正常, 10kΩ 上拉 |
| 收发器 | SIT1051ATK/3 | |
| J1 接口 | 1=GND, 2=CANL, 3=CANH, 4=4V5 | |
| 终端电阻 | 120Ω 板载固定 | 若非末端需移除 R23 |

### SD 卡 — SDMMC1 4-bit

| J3 引脚 | 信号 | MCU |
|---------|------|-----|
| 1 | DAT1 | PC9 |
| 2 | DAT0 | PC8 |
| 3 | GND | — |
| 4 | CLK | PC12 |
| 5 | 3V3 | — |
| 6 | CMD | PD2 |
| 7 | DAT3 | PC11 |
| 8 | DAT2 | PC10 |

D0~D3、CMD 有 51kΩ 上拉，无卡检测引脚。

### PWM 输出 (12 路已配置)

| 焊盘 | MCU | 定时器通道 |
|------|-----|-----------|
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
| LED 灯带 | PA8 | TIM1_CH1 |

**定时器分组**：TIM3(2ch) + TIM5(4ch) + TIM4(4ch) + TIM15(2ch) = 12 路

**预留未启用**：PB4(TIM3_CH1)=S0, PB5(TIM3_CH2)=S1 — PB4 是 JTAG NJTRST，调试阶段保留。

### ADC 输入

| 功能 | MCU | ADC 通道 | 分压 | 倍率 |
|------|-----|---------|------|------|
| 主电压 BAT1 | PC0 | ADC1_IN10 | 10k/1k | ×11 |
| 主电流 | PC1 | ADC1_IN11 | 外部传感器 | — |
| 第二电压 BAT2 | PA4 | ADC1_IN18 | 20k/1k | ×21 |
| 第二电流 CUR2 | PA7 | ADC1_IN7 | 直接 | — |
| 空速 Airs | PC4 | ADC1_IN4 | 20k/20k | ×2 |
| RSSI | PC5 | ADC1_IN8 | 200Ω | — |

> Airs 硬件已映射 ADC。当前固件未启用空速处理链路（适用于多旋翼）。如需固定翼空速支持，需恢复 `CONFIG_DRIVERS_DIFFERENTIAL_PRESSURE_*` 和 `CONFIG_MODULES_AIRSPEED_SELECTOR`。

### LED / 蜂鸣器 / 控制 GPIO

| 功能 | MCU | 有效电平 |
|------|-----|---------|
| LED1 (Blue) | PE4 | 低电平亮 |
| LED2 (Red) | PE3 | 低电平亮 |
| LED3 (电源) | — | 无 MCU 控制 |
| LED 灯带 | PA8 | TIM1_CH1 数字输出 |
| 蜂鸣器 | PA15 | 高电平鸣叫 (S8050) |
| CAN 静默 | PD3 | 低=正常通信 |
| 视频电源 VSW | PD10 | GPI O, 默认低(关闭) |
| 摄像头切换 | PD11 | GPI O, TS5A3159 |

### 连接器

#### J1 — CAN
| 引脚 | 信号 |
|------|------|
| 1 | GND |
| 2 | CANL |
| 3 | CANH |
| 4 | 4V5 |

#### J2 — 电源/ESC
| 引脚 | 信号 |
|------|------|
| 1 | VBAT |
| 2 | GND |
| 3 | 主电流检测 (PC1) |
| 4 | RX8 (PE0) |
| 5 | S1 / PB0 |
| 6 | S2 / PB1 |
| 7 | S3 / PA0 |
| 8 | S4 / PA1 |

#### J3 — MicroSD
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

## 电源结构

```
VBAT → MP9943GQ-Z (buck, 10µH) → 5V
                                     ↓
USB VBUS ─→ D3/D4 (肖特基 OR) → 4V5 → U2 SPX3819 → 3V3 (MCU + 数字)
                                     ↓    → U7 SPX3819 → VDD (传感器)
                                     ↓
                                  CAN 收发器 (4V5, VIO=3V3)
```

---

## USB 身份（开发阶段，发布前必须更换）

| 项目 | 值 |
|------|-----|
| Board ID | 1179 (临时沿用 MicoAir) |
| App VID:PID | 0x3162:0x0037 |
| BL VID:PID | 0x3162:0x0038 |
| App Product | "MyBoard-H743" |
| BL Product | "PX4 BL MyBoard-H743" |

> **警告**：0x3162 是 Matek 的 USB VID，0x1179 是 MicoAir 的 Board ID。仅限开发使用。正式发布必须申请独立 VID/PID 和 Board ID。Bootloader 与 Application 必须使用不同 PID。

---

## 发布前必须修正

| 项目 | 当前状态 | 要求 |
|------|---------|------|
| Board ID | 1179 (MicoAir) | 申请独立 ID |
| USB VID | 0x3162 (Matek) | 申请合法独立 VID |
| BL PID ≠ App PID | 0x0038 ≠ 0x0037 | ✅ 已修正 |
| 参数存储 | 仅 SD 卡 | 建议恢复 Flash 或增加 Flash fallback |
| `hrt_ioctl.c` 补丁 | 临时条件保护 | 找到构建根因后恢复公共代码 |
| LSE 配置 | board.h 可能仍定义 LSE | 确认已禁用 (PC14/PC15=IMU) |

---

## 待实物验证

| 项目 | 能否由原理图确定 | 说明 |
|------|:--:|------|
| IMU 旋转参数 | 否 | 当前 `-R 12`/`-R 26`，需 PCB 实物测试 |
| OSD 芯片型号 | 否 | 推测 AT7456E/MAX7456，确认丝印 |
| PWM 逻辑编号 | 否 | S0~S12 的最终映射 |
| VSW/视频切换电平 | 否 | PD10/PD11 的有效状态需实测 |
| 电流传感器比例 | 否 | PC1/PA7 的 A/V 值 |
| CAN Silent 极性 | 否 | PD3 低/高对应 normal/silent 需确认 |
| DShot DMA | 否 | 需波形和 ESC 测试 |
| 空速支持 | 否 | PC4 已映射 ADC，固件链路未启用 |

---

*最后更新：2026-07-31*
