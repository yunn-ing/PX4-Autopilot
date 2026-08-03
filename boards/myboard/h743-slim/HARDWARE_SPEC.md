# HARDWARE_SPEC.md — TOFKH743_V1 (MICO AIR H743 V2)

原理图版本：V1.0 | MCU：STM32H743VIT6 | 主频：480MHz | Flash：2MB | RAM：1MB

---

## 1. 时钟

| 项目 | 配置 |
|------|------|
| HSE | 8MHz (PH0/PH1, 三端谐振器, 内置负载电容) |
| LSE | **未安装** — PC14/PC15 用于 BMI088 DRDY |
| RTC 时钟源 | HSE (非 LSE) |

---

## 2. SPI 总线

### SPI1 — AT7456E OSD (暂未在 PX4 中启用)

| 信号 | GPIO | AF |
|------|------|-----|
| SCK | PA5 | AF5 |
| MISO | PA6 | AF5 |
| MOSI | PA7 | AF5 |
| CS | PB12 | GPIO |

### SPI2 — BMI088 加速度计 + 陀螺仪

| 信号 | GPIO | AF |
|------|------|-----|
| SCK | PD3 | AF5 |
| MISO | PC2 | AF5 |
| MOSI | PC3 | AF5 |
| ACC_CS | PD4 | GPIO |
| GYR_CS | PD5 | GPIO |
| ACC_INT1 (DRDY) | PC14 | GPIO |
| GYR_INT3 (DRDY) | PC15 | GPIO |

SPI 参数：`-f 1000 -m 3` (1MHz, SPI Mode 3)

### SPI3 — BMI270

| 信号 | GPIO | AF |
|------|------|-----|
| SCK | PB3 | AF6 |
| MISO | PB4 | AF6 |
| MOSI | PD6 | AF5 |
| CS | PA15 | GPIO |
| INT1 (DRDY) | PB7 | GPIO |

---

## 3. I2C 总线

### I2C1 — 外部设备 (GPS 复合接口)

| 信号 | GPIO | 上拉 |
|------|------|------|
| SCL | PB8 | 5.1kΩ 至 +5V |
| SDA | PB9 | 5.1kΩ 至 +5V |

### I2C2 — 内部传感器

| 信号 | GPIO | 上拉 |
|------|------|------|
| SCL | PB10 | 5.1kΩ 至 +3.3V |
| SDA | PB11 | 5.1kΩ 至 +3.3V |

挂载器件：
- **SPL06-001** 气压计，地址 0x77 (SDO 接 PD0)
- **QMC5883L** 磁力计，地址 0x0D

---

## 4. 串口 / UART

| 端口 | TX | RX | NuttX 设备 | 功能 |
|------|-----|-----|-----------|------|
| USART1 | PA9 | PA10 | /dev/ttyS0 | 控制台 |
| USART2 | PA2 | PA3 | /dev/ttyS1 | GPS2 / DJI O3 / 模拟 VTX |
| USART3 | PD8 | PD9 | /dev/ttyS2 | GPS1 (P7) |
| UART4 | PA0 | PA1 | /dev/ttyS3 | TELEM2 (P4) |
| UART5 | PB6 | PB5 | /dev/ttyS4 | TELEM3 (P3) |
| USART6 | PC6 | PC7 | /dev/ttyS5 | RC (P9) |
| UART7 | — | PE7 | /dev/ttyS6 | 仅 RX (P1 Pin7) |
| UART8 | PE1 | PE0 | /dev/ttyS7 | 板载蓝牙数传 |

---

## 5. PWM / 电机输出 (10路)

| 通道 | GPIO | 定时器 | DMA |
|------|------|--------|-----|
| M1 | PE14 | TIM1_CH4 | Index1 |
| M2 | PE13 | TIM1_CH3 | Index1 |
| M3 | PE11 | TIM1_CH2 | Index1 |
| M4 | PE9 | TIM1_CH1 | Index1 |
| M5 | PB1 | TIM3_CH4 | Index1 |
| M6 | PB0 | TIM3_CH3 | Index1 |
| M7 | PD12 | TIM4_CH1 | Index1 |
| M8 | PD13 | TIM4_CH2 | Index1 |
| M9 | PE5 | TIM15_CH1 | — |
| M10 | PE6 | TIM15_CH2 | — |
| **LED (状态指示)** | **PD14** | — | — (非 PWM, 非 LED Strip) |

每路串联 100Ω 电阻。M1-M8 支持 DShot。

---

## 6. ADC

| 功能 | GPIO | 通道 | 分压比 |
|------|------|------|--------|
| BAT1 电压 | PC0 | ADC1_IN10 | 11:1 (10k/1k) |
| BAT1 电流 | PC1 | ADC1_IN11 | — |
| BAT2 电压 | PA4 | ADC1_IN18 | 21:1 (20k/1k) |
| BAT2 电流 | PA7 | ADC1_IN7 | — |
| 空速 | PC4 | ADC1_IN4 | 2:1 |
| RSSI | PC5 | ADC1_IN8 | — |

---

## 7. GPIO 控制

| 功能 | GPIO | 有效电平 |
|------|------|---------|
| LED (串口/状态指示) | **PD14** | — |
| LED RED (板载) | PE3 | 低有效 |
| LED BLUE (板载) | PE4 | 低有效 |
| Buzzer | PD15 | 高有效 |
| Video 电源 | PD10 (VSW) | — |
| Video 切换 | PD11 | — |
| CAN | **未配置** | 硬件无 CAN 收发器 |

> **注意**: PA8 经 R5 0Ω 直接接 GND，实际处于固定低电平。不可用作 LED_STRIP 或 VBUS 检测。
> **注意**: PD14 在 Betaflight dump 中为 LED_STRIP (`D14: LED_STRIP`)，在 my_hardware.md 中标注为 TIM4_CH3 LED Strip。当前 PX4 配置中 PD14 被注册为 PWM 通道 TIM4_CH3，需改为 LED 功能。

---

## 8. SDMMC

| 信号 | GPIO |
|------|------|
| D0 | PC8 |
| D1 | PC9 |
| D2 | PC10 |
| D3 | PC11 |
| CK | PC12 |
| CMD | PD2 |

4-bit 模式，SDMMC1。

---

## 9. USB

| 信号 | GPIO |
|------|------|
| D- | PA11 (22Ω 串联) |
| D+ | PA12 (22Ω 串联) |
| CC1/CC2 | 4.7kΩ 下拉 |
| VBUS 检测 | **无** — BOARD_USB_VBUS_SENSE_DISABLED |

Type-C Device only。

---

## 10. SWD 调试

| 信号 | GPIO |
|------|------|
| SWDIO | PA13 |
| SWCLK | PA14 |

---

## 11. 电源树

```
VBAT → MP9943 → 5V → 肖特基 OR (+USB VBUS) → 4V5
                                         ├→ U2 LDO → 3V3 (MCU)
                                         └→ U7 LDO → VDD (传感器，始终上电)
```

传感器 VDD 始终上电，无 MCU 控制——不可通过软件关断传感器来重置。

---

## 12. Flash 布局

| 区域 | 地址 | 大小 |
|------|------|------|
| Bootloader | 0x08000000 | 128KB |
| 固件 | 0x08020000 | ~1920KB |
| 参数 (Flash) | 0x081E0000 | 128KB (sector15, 暂未启用) |

当前参数存储在 SD 卡 `/fs/microsd/params`。
