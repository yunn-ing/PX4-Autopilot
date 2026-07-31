# myboard H743-Slim vs MicoAir H743 V2 — 变更文档

> 基线：`boards/micoair/h743-v2`
> 目标：`boards/myboard/h743-slim`
> 状态：开发阶段 / Bring-up 验证

---

## 开发身份（临时，发布前必须更换）

| 项目 | 当前值 | 说明 |
|------|--------|------|
| Board ID | 1179 | 沿用 MicoAir，开发阶段可用，发布前必须分配独立 ID |
| App VID:PID | 0x3162:0x0037 | 0x3162 为 Matek 厂商 ID，开发阶段临时使用 |
| BL VID:PID | 0x3162:0x0038 | Bootloader 与 Application 使用不同 PID |
| BL Product String | "PX4 BL MyBoard-H743" | |
| App Product String | "MyBoard-H743" | |

---

## 一、文件层级差异

myboard 比 MicoAir 多出：
- `CHANGES.md` — 本文档
- `HARDWARE_SPEC.md` — 硬件资源文档
- `extras/myboard_h743-slim_bootloader.bin` — 编译产物（bootloader 备份）

---

## 二、`src/board_config.h` — 板级 GPIO 定义

| 类别 | MicoAir H743 V2 | myboard H743-Slim | 原因 |
|------|-----------------|-------------------|------|
| USB VBUS | `GPIO_OTGFS_VBUS = PA8` | **删除**，设为 `BOARD_USB_VBUS_SENSE_DISABLED 1` | PA8 是 LED 信号，不是 VBUS |
| LED | PE3=Red, PE2=Green, PE4=Blue (3个) | PE3=Red, PE4=Blue (**2个**)，无 Green | PE2 已用作 SPI3 CS2 |
| 蜂鸣器 | PD15 | **PA15**，`GPIO_OUTPUT_CLEAR`(高有效) | 硬件改动，经 S8050 驱动 |
| CAN 静默 | 无 | **PD3**，`GPIO_CAN1_SILENT_S0` | 新增 SIT1051ATK/3 CAN 收发器 |
| 视频电源 | 无 | **PD10**，`GPIO_VIDEO_PWR` | 新增 VTX 电源高边开关 |
| 视频切换 | 无 | **PD11**，`GPIO_VIDEO_CAM` | 新增 TS5A3159 模拟开关 |
| ADC 通道数 | 2ch (PC0, PC1) | **6ch** (PC0,PC1,PA4,PA7,PC4,PC5) | 新增 BAT2 电压电流、空速、RSSI |
| BAT1_V_DIV | 21.12 | **11.0** | PC0 分压 10k/1k |
| BAT2_V_DIV | 无 | **21.0** | PA4 分压 20k/1k |
| I2C DRDY | PD0 | **删除** | PD0 已是 FDCAN1_RX |
| RC 串口 | `/dev/ttyS5` | `/dev/ttyS4` | 去掉 UART5 后 /dev/tty 编号前移 |
| PWM 通道数 | 10 | 12 | 硬件有更多 PWM 焊盘 |
| IO 定时器数 | 5 | 4 | TIM3(2ch)+TIM5(4ch)+TIM4(4ch)+TIM15(2ch) |

## 三、`src/spi.cpp` — SPI 总线

| 总线 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| SPI1 | 未使用 | **ICM42688P U6**, CS=PC15, DRDY=PB2 |
| SPI2 | BMI088(CS=PD5,PD4) | **OSD ATXXXX**, CS=PB12 |
| SPI3 | BMI270(CS=PA15) | **外部 SPI**, CS1=PD4, CS2=PE2 (`initSPIBusExternal`) |
| SPI4 | 未使用 | **ICM42688P U5**, CS=PC13, DRDY=PC14 |

---

## 四、`src/i2c.cpp` — I2C 总线

| 总线 | MicoAir | myboard |
|------|---------|---------|
| I2C1 | 无 | **外部磁力计**, PB6=SCL(CL1), PB7=SDA(DA1), 4.7kΩ 上拉 |
| I2C2 | 内部 PB10/PB11 | 内部 **DPS368** 气压计, 地址 0x76 |

---

## 五、`src/timer_config.cpp` — PWM 定时器

| 通道 | MicoAir | myboard |
|------|---------|---------|
| TIM1_CH1-4(PE9,PE11,PE13,PE14) | PWM 通道 | **删除**（引脚与 SPI4/UART7 冲突） |
| TIM3_CH3-4(PB0,PB1) | PWM 通道 | 保留 (J2-5, J2-6) |
| TIM4_CH1-2(PD12,PD13) | PWM 通道 | **扩展为 4ch** (PD12-15, S7-S10) |
| TIM5_CH1-4(PA0-3) | 无 | **新增** (J2-7,J2-8,S5,S6) |
| TIM15_CH1-2(PE5,PE6) | 无 | **新增** (S11,S12) |

**定时器分组**：TIM3(2ch) + TIM5(4ch) + TIM4(4ch) + TIM15(2ch) = 12 路。
TIM2 保留为 HRT 定时器。PA0-PA3 使用 TIM5 而非 TIM2。

---

## 六、`src/usb.c` — USB 初始化

| 项目 | MicoAir | myboard |
|------|---------|---------|
| VBUS GPIO 配置 | `stm32_configgpio(GPIO_OTGFS_VBUS)` | **空**（无 VBUS 检测脚） |
| `board_read_VBUS_state()` | 由通用代码生成（读 PA8） | **返回 0**（始终报告 USB 已连接） |

关键修复：`board_read_VBUS_state()` 返回 0 表示 USB 已连接（PX4 约定 0=connected）。之前错误返回 1 导致 MAVLink/CdcAcm 不启动，QGC 无法连接。

---

## 七、`src/led.c` — LED 驱动

| 项目 | MicoAir | myboard |
|------|---------|---------|
| LED 数量 | 3 (Green, Blue, Red) | **2** (Red=index 0, Blue=index 1) |
| 引脚映射 | Green=PE2, Blue=PE4, Red=PE3 | Red=PE3, Blue=PE4 |

---

## 八、`src/hw_config.h` — Bootloader 硬件配置

| 项目 | MicoAir | myboard |
|------|---------|---------|
| `BOOTLOADER_DELAY` | 5000 | **8000**（调试阶段延长等待） |
| `BOARD_VBUS` | `MK_GPIO_INPUT(GPIO_OTGFS_VBUS)` | **删除** |
| `BOARD_USB_VBUS_SENSE_DISABLED` | 无 | **1** |
| `BOARD_PIN_LED_BOOTLOADER` | GPIO_nLED_GREEN | **GPIO_nLED_BLUE** |
| `BOARD_PIN_LED_ACTIVITY` | GPIO_nLED_BLUE | **GPIO_nLED_RED** |

---

## 九、`src/init.c` — 板级初始化

| 项目 | MicoAir | myboard |
|------|---------|---------|
| FLASH_BASED_PARAMS | 启用（flash 参数存储，sector 15） | **禁用**（参数存 SD 卡 `/fs/microsd/params`） |
| SD 卡初始化失败处理 | 返回错误 | 不阻塞启动 |

> **注意**：当前参数完全依赖 SD 卡。SD 卡未插入/损坏时参数无法载入。后续版本建议恢复 Flash 参数存储或增加 Flash fallback。

---

## 十、`nuttx-config/include/board.h` — NuttX 引脚复用

基于 Matek H743-Slim，关键差异 vs MicoAir：

| 外设 | MicoAir | myboard (Matek-based) |
|------|---------|----------------------|
| USART2 | PA2/PA3 | **PD5/PD6** |
| UART4 | PA0/PA1 | **PB9/PB8** |
| I2C1 | PB8/PB9 | **PB6/PB7** |
| SPI2 MISO/MOSI/SCK | PC2/PC3/PD3 | **PB14/PB15/PB13** |
| SPI1 | 无 | **PA5/PA6/PD7** |
| SPI4 | 无 | **PE12/PE13/PE14** |
| UART5 | 启用 | **禁用**（PB6/PB7 已是 I2C1） |
| LED | 3 个 (Red/Green/Blue) | **2 个** (Red/Blue) |

> **注意**：`board.h` 来自 Matek 的时钟/PLL/LSE 配置需确认与本板一致。LSE 必须禁用（PC14/PC15 用于 IMU）。

---

## 十一、`nuttx-config/nsh/defconfig` — NuttX 内核配置

| 配置项 | MicoAir | myboard |
|--------|---------|---------|
| SPI1 | 无 | **启用 + DMA** |
| SPI3 DMA | 有 | 无（外部 SPI 不需要 DMA） |
| SPI4 | 无 | **启用 + DMA** |
| I2C1 | 启用 (PB8/PB9) | **启用** (PB6/PB7) |
| UART5 | 启用 | **禁用** |
| CDCACM VENDORID | 0x1B8C | **0x3162** (临时) |
| CDCACM PRODUCTID | 0x0036 | **0x0037** |
| CDCACM PRODUCTSTR | "MicoAir743v2" | **"MyBoard-H743"** |

---

## 十二、`nuttx-config/bootloader/defconfig` — Bootloader 配置

| 配置项 | MicoAir | myboard |
|--------|---------|---------|
| SPI | 无 | 删除（bootloader 不需要） |
| TIM1 | 无 | 删除（bootloader 不需要） |
| USART1 | 启用 | 启用（硬件 UART bootloader 必须） |
| CDCACM VENDORID | 0x3162 | 0x3162 (临时) |
| CDCACM PRODUCTID | 0x004b | **0x0038** (≠ App PID 0x0037) |
| CDCACM PRODUCTSTR | "MicoAir743v2" | **"PX4 BL MyBoard-H743"** |

---

## 十三、`init/rc.board_sensors` — 传感器启动

| 传感器 | MicoAir | myboard |
|--------|---------|---------|
| IMU1 (SPI2) | `bmi088 -s -b 2 -A -R 6` | — |
| IMU1 (SPI2) | `bmi088 -s -b 2 -G -R 6` | — |
| IMU1 (SPI4) | — | `icm42688p -s -b 4 -R 26` |
| IMU2 (SPI3) | `bmi270 -s -b 3 -R 0` | — |
| IMU2 (SPI1) | — | `icm42688p -s -b 1 -R 12` |
| 气压计 (I2C) | `spl06 -I -a 0x77` | `dps310 -I -a 118` |
| 板载罗盘 | `qmc5883l -I -a 0x0D -R 4` | **删除**（无板载罗盘） |

> **注意**：ICM42688P 是组合 IMU（陀螺+加计一体），一颗芯片只需一条启动命令。旋转参数 `-R 12`/`-R 26` 来自 Matek V3，需根据 PCB 朝向实测校正。

---

## 十四、`init/rc.board_defaults` — 默认参数

| 参数 | MicoAir | myboard |
|------|---------|---------|
| `BAT1_V_DIV` | 21.12 | **11** |
| `BAT2_V_DIV` | 无 | **21** |

---

## 十五、`default.px4board` — PX4 模块配置

### 新增
- `CONFIG_BOARD_SERIAL_RC="/dev/ttyS4"` — 明确 RC 串口映射
- `CONFIG_DRIVERS_UAVCAN=y`, `CONFIG_BOARD_UAVCAN_INTERFACES=1`
- `CONFIG_MODULES_ATTITUDE_ESTIMATOR_Q=y`
- `CONFIG_MODULES_FW_MODE_MANAGER=y`, `CONFIG_MODULES_FW_LATERAL_LONGITUDINAL_CONTROL=y`
- `CONFIG_DRIVERS_RC_INPUT=y`

### 恢复（Bring-up 诊断）
- `CONFIG_SYSTEMCMDS_SD_BENCH=y`
- `CONFIG_SYSTEMCMDS_SD_STRESS=y`
- `CONFIG_SYSTEMCMDS_SERIAL_TEST=y`
- `CONFIG_SYSTEMCMDS_TESTS=y`

### 删除（本板不需要）
- `CONFIG_DRIVERS_BAROMETER_GOERTEK_SPL06` → 替换为 `CONFIG_DRIVERS_BAROMETER_DPS310`
- `CONFIG_DRIVERS_IMU_BOSCH_BMI088/BMI270` → 替换为 `CONFIG_DRIVERS_IMU_INVENSENSE_ICM42688P`
- `CONFIG_DRIVERS_CAMERA_CAPTURE/TRIGGER` 等不适用的外设驱动
- `CONFIG_DRIVERS_OSD_MSP_OSD`（模拟 OSD 是 SPI ATXXXX，不是 MSP OSD）
- `CONFIG_MODULES_AIRSPEED_SELECTOR`（Airs 硬件已映射 ADC，但固件未启用空速链路）

---

## 十六、共享代码补丁（临时）

`platforms/nuttx/src/px4/common/hrt_ioctl.c`：
添加 `#if !defined(CONFIG_BUILD_FLAT) && defined(__PX4_NUTTX)` 条件保护。

> **注意**：此补丁是临时工作区修复。如果 Matek/MicoAir 等其他 H743 目标在同一 commit 能正常编译，则说明是 myboard 构建配置根因导致 FLAT 构建中错误编译了 protected-build 文件。应在找到根因后恢复 `git restore`。已知 `hrt_ioctl.c` 仅在 `px4_protected_layers.cmake` 中引用（protected/kernel 构建），但 CMake 的 `NOT DEFINED CONFIG_BUILD_FLAT` 可能未正确检测 NuttX Kconfig 导出的 FLAT 模式。

---

## 十七、仍需实物确认

| 项目 | 说明 |
|------|------|
| ICM42688P 旋转参数 | 当前 `-R 12` / `-R 26`，需根据 PCB 朝向实测 |
| OSD 芯片型号 | U9 推测 AT7456E/MAX7456，确认丝印 |
| PWM 电机顺序 | S0~S12 的最终逻辑编号与物理输出映射 |
| VSW/视频切换有效电平 | PD10/PD11 高/低对应的实际状态 |
| 电流传感器比例 | PC1(Cur1) 和 PA7(Cur2) 的 A/V 值 |
| DShot 兼容性 | 哪些通道支持双向 DShot |
| LSE 是否已真正禁用 | 确认 RTC 使用 HSE，非 LSE |

---

*最后更新：2026-07-31*
