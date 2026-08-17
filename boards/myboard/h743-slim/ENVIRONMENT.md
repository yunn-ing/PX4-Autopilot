# myboard/h743-slim 项目环境文档

> 生成日期：2026-08-15
> 基于当前工作树与已验证的实机测试结果整理

---

## 1. 项目概述

| 项目 | 值 |
|------|-----|
| 板卡 | TOFKH743_V1 (MICO AIR H743 V2) |
| MCU | STM32H743VIT6, 480MHz, Flash 2MB, RAM 1MB |
| 目标名 | `myboard_h743-slim` |
| 基线 | `boards/micoair/h743-v2` |
| PX4 版本 | v1.18.0-beta1 (main 分支) |
| NuttX | 11.0.0 |
| 主晶振 HSE | 8MHz |
| LSE | 未安装 (PC14/PC15 用作 BMI088 DRDY) |

---

## 2. 时钟配置

| 项 | 值 |
|----|-----|
| PLL1 | HSE(8MHz) → VCO 960MHz → P=480MHz, Q=240MHz, R=120MHz |
| SYSCLK | 480MHz |
| HCLK | 240MHz |
| PCLK1/2/3/4 | 120MHz |
| TIM1/TIM8/TIM15 时钟 | 240MHz (2×PCLK2) |
| TIM2/3/4/5 时钟 | 240MHz (2×PCLK1) |

---

## 3. SPI 总线

| 总线 | 信号 | GPIO | 宏 | 挂载器件 |
|------|------|------|-----|---------|
| SPI2 | SCK | PD3 | `GPIO_SPI2_SCK_5` | BMI088 |
| SPI2 | MISO | PC2 | `GPIO_SPI2_MISO_2` | BMI088 |
| SPI2 | MOSI | PC3 | `GPIO_SPI2_MOSI_3` | BMI088 |
| SPI2 | CS-ACC | PD4 | — | BMI088 加速度计 |
| SPI2 | CS-GYR | PD5 | — | BMI088 陀螺仪 |
| SPI2 | DRDY-ACC | PC14 | — | BMI088 INT1 |
| SPI2 | DRDY-GYR | PC15 | — | BMI088 INT3 |
| SPI3 | SCK | PB3 | `GPIO_SPI3_SCK_1` | BMI270 |
| SPI3 | MISO | PB4 | `GPIO_SPI3_MISO_1` | BMI270 |
| SPI3 | MOSI | PD6 | `GPIO_SPI3_MOSI_1` | BMI270 |
| SPI3 | CS | PA15 | — | BMI270 |
| SPI3 | INT | PB7 | — | BMI270 INT1 |

> BMI088 需特殊 SPI 参数：`-f 1000 -m 3`（1MHz, Mode 3）

---

## 4. I2C 总线

| 总线 | 角色 | SCL | SDA | 宏 | 挂载器件 |
|------|------|-----|-----|-----|---------|
| I2C1 | External | PB8 | PB9 | `GPIO_I2C1_SCL_2`/`_SDA_2` | 外接 GPS 复合接口 (P7) |
| I2C2 | Internal | PB10 | PB11 | `GPIO_I2C2_SCL_1`/`_SDA_1` | SPL06(0x77) + QMC5883L(0x0D) |

---

## 5. 串口/UART 映射（已验证）

| 功能 | 设备 | UART | TX | RX | 宏后缀 | 硬件接口 |
|------|------|------|-----|-----|--------|---------|
| TELEM1 | /dev/ttyS0 | USART1 | PA9 | PA10 | `_2` | P8 |
| GPS2/DJI/VTX | /dev/ttyS1 | USART2 | PA2 | PA3 | `_1` | P10/P11 |
| GPS1 | /dev/ttyS2 | USART3 | PD8 | PD9 | `_3` | P7 |
| TELEM2 | /dev/ttyS3 | UART4 | PA0 | PA1 | `_2` | P4 |
| TELEM3 | /dev/ttyS4 | UART5 | PB6 | PB5 | `_2` | P3 |
| RC | /dev/ttyS5 | USART6 | PC6 | PC7 | `_1` | P9 |
| TELEM4 | /dev/ttyS6 | UART7 | PE8* | PE7 | `_3` | P1 |
| 蓝牙 | /dev/ttyS7 | UART8 | PE1 | PE0 | `_1` | 板载 |

> \* UART7 TX (PE8) 未引出到连接器，仅 RX 可用

### 串口配置参数（default.px4board）

```
CONFIG_BOARD_SERIAL_GPS1="/dev/ttyS2"
CONFIG_BOARD_SERIAL_GPS2="/dev/ttyS1"
CONFIG_BOARD_SERIAL_TEL1="/dev/ttyS0"
CONFIG_BOARD_SERIAL_TEL2="/dev/ttyS3"
CONFIG_BOARD_SERIAL_TEL3="/dev/ttyS4"
CONFIG_BOARD_SERIAL_TEL4="/dev/ttyS6"
CONFIG_BOARD_SERIAL_RC="/dev/ttyS5"
```

---

## 6. PWM 输出（已验证）

| 电机 | GPIO | 定时器通道 | DShot DMA |
|------|------|-----------|-----------|
| M1 | PE14 | TIM1_CH4 | Index1 |
| M2 | PE13 | TIM1_CH3 | Index1 |
| M3 | PE11 | TIM1_CH2 | Index1 |
| M4 | PE9 | TIM1_CH1 | Index1 |
| M5 | PB1 | TIM3_CH4 | Index1 |
| M6 | PB0 | TIM3_CH3 | Index1 |
| M7 | PD12 | TIM4_CH1 | Index1 |
| M8 | PD13 | TIM4_CH2 | Index1 |
| M9 | PE5 | TIM15_CH1 | 无 |
| M10 | PE6 | TIM15_CH2 | 无 |

`DIRECT_PWM_OUTPUT_CHANNELS = 10`

---

## 7. ADC

| 功能 | GPIO | 通道 |
|------|------|------|
| 电池电压 | PC0 | ADC1_CH10 |
| 电池电流 | PC1 | ADC1_CH11 |
| 电池2电压 | PA4 | ADC1_CH18 |
| 电池2电流 | PA7 | ADC1_CH7 |
| 空速 | PC4 | ADC1_CH4 |
| RSSI | PC5 | ADC1_CH8 |

---

## 8. GPIO 外设

| 外设 | GPIO | 有效电平 |
|------|------|---------|
| LED 绿 | PE2 | 低 |
| LED 红 | PE3 | 低 |
| LED 蓝 | PE4 | 低 |
| 蜂鸣器 | PD15 | 高 |
| 视频电源 | PD10 | — |
| 视频摄像头 | PD11 | — |

> PA8 经 0Ω 接 GND，不可用。

---

## 9. 传感器启动配置（rc.board_sensors）

```sh
board_adc start
bmi088 -s -b 2 -A -f 1000 -m 3 -R 6 start   # IMU0 accel
bmi088 -s -b 2 -G -f 1000 -m 3 -R 6 start   # IMU0 gyro
bmi270 -s -b 3 -R 0 start                    # IMU1
dps310 -I -a 119 start                        # 气压计 (SPL06/DPS368, 0x77)
qmc5883l -I -a 0x0D -R 4 start               # 内部磁力计
```

---

## 10. 关键 EKF 参数（rc.board_defaults）

```
SENS_IMU_MODE = 0      # 多 IMU 模式
EKF2_MULTI_IMU = 2     # 双 IMU
SYS_HAS_MAG = 1        # 有磁力计
SENS_MAG_MODE = 1
EKF2_MULTI_MAG = 0
EKF2_MAG_TYPE = 0      # 自动磁力计融合
```

---

## 11. 当前功能状态

| 功能 | 状态 | 备注 |
|------|------|------|
| 编译 | ✅ 通过 | Flash 95.47% |
| Bootloader | ✅ | PID 0x0038 |
| BMI088 (IMU0) | ✅ 工作 | SPI2, 需 -f 1000 -m 3 |
| BMI270 (IMU1) | ⚠️ 待验证 | SPI3, 之前 FIFO 错误 |
| 气压计 SPL06 | ✅ 工作 | I2C2 0x77 |
| QMC5883L 磁力计 | ✅ 通过 | I2C2 0x0D |
| GPS (UM960) | ⚠️ 需配 RMC | USART3, 已收到数据但需开 RMC 报文 |
| ELRS (RC 口) | ❌ RX=0 | USART6/PC7 物理链路待查 |
| ELRS (TELEM3) | ⚠️ 曾收到数据 | 之前 RX bytes 有增长 |
| 光流 MTF-02P | ✅ 收到数据 | TELEM2, 921600 |
| VTX Tramp | ✅ 收到数据 | USART2, 9600 单线 |

---

## 12. 已知问题

1. **RC 口 (USART6/PC7) RX=0** — 固件配置已全部验证正确，疑似物理链路（PC7 与 DJI P10 Pin6 共享）。
2. **BMI270 FIFO 错误** — SPI3 注册正确，历史遗留，需重启验证。
3. **GPS NMEA 需 RMC** — UM960 需配置输出 RMC 报文，PX4 才发布 sensor_gps。
4. **PC7/PC6 与 DJI 接口共享** — 调试 RC 时 P10 上不要接设备。

---

## 13. 编译命令

```sh
# 编译 bootloader
make myboard_h743-slim_bootloader

# 编译主固件
make myboard_h743-slim_default

# 全量清理重建
rm -rf build/myboard_h743-slim_default && make myboard_h743-slim_default

# 合并固件（bootloader + app）
python3 -c "
bl=open('build/myboard_h743-slim_bootloader/myboard_h743-slim_bootloader.bin','rb').read()
app=open('build/myboard_h743-slim_default/myboard_h743-slim_default.bin','rb').read()
open('build/myboard_h743-slim_combined.bin','wb').write(bl + b'\xff'*(0x20000-len(bl)) + app)
"
```

---

## 14. 烧录

| 方式 | 命令 | 地址 |
|------|------|------|
| DFU 合并固件 | `dfu-util -a 0 -D build/myboard_h743-slim_combined.bin -s 0x08000000` | 0x08000000 |
| 仅主固件(通过bootloader) | `make myboard_h743-slim_default upload` | 0x08020000 |

> WSL 下 dfu-util 需先 `usbipd wsl attach` 直通 USB；否则用 Windows STM32CubeProgrammer。

---

## 15. 内存布局

| 段 | 地址 | 大小 |
|----|------|------|
| Bootloader | 0x08000000 | 128KB |
| 主固件 | 0x08020000 | 1920KB |
| AXI_SRAM | 0x24000000 | 512KB |
| DTCM1/2 | 0x20000000 | 64KB×2 |
