# myboard H743-Slim vs MicoAir H743 V2 — 变更文档

> 基线：`boards/micoair/h743-v2`
> 目标：`boards/myboard/h743-slim`
> 基线 commit：f1bedda6fe

---

## 一、文件层级差异

myboard 比 MicoAir 多了一个文件：
- `summary.json` — 编译元数据，由 PX4 构建系统自动生成

其余文件结构一致。

---

## 二、`src/board_config.h` — 板级 GPIO 定义

| 类别 | MicoAir H743 V2 | myboard H743-Slim | 原因 |
|------|-----------------|-------------------|------|
| USB VBUS | `GPIO_OTGFS_VBUS = PA8` | **删除**，改为 `BOARD_USB_VBUS_SENSE_DISABLED 1` | PA8 是本板 LED 信号，不是 VBUS |
| LED | PE3=Red, PE2=Green, PE4=Blue | PE3=Red(`GPIO_nLED_RED`), PE4=Blue(`GPIO_nLED_BLUE`)，无 Green | PE2 已用作 SPI3 CS2 |
| 蜂鸣器 | PD15 | **PA15**，高电平鸣叫 | 硬件改动 |
| CAN 静默 | 无 | PD3，`GPIO_CAN1_SILENT_S0`，低电平正常 | 新增 CAN 收发器 |
| 视频电源 | 无 | PD10，`GPIO_VIDEO_PWR` | 新增 VTX 电源控制 |
| 视频切换 | 无 | PD11，`GPIO_VIDEO_CAM` | 新增 TS5A3159 模拟开关 |
| ADC 通道 | PC0, PC1 (2通道) | PC0, PC1, PA4, PA7, PC4, PC5 (6通道) | 新增 BAT2 电压电流、空速、RSSI |
| BAT1_V_DIV | 21.12 (注释掉) | **11.0** (代码启用) | PC0 分压电阻 10k/1k |
| BAT2_V_DIV | 无 | **21.0** | PA4 分压电阻 20k/1k |
| I2C DRDY | PD0 (`GPIO_I2C2_DRDY1_SPL06`) | **删除** | PD0 是 FDCAN1_RX |
| RC 串口 | `/dev/ttyS5` | `/dev/ttyS4` | 去掉 UART5 后编号前移 |
| PWM 通道数 | 10 | **12** | 硬件有更多 PWM 焊盘 |
| IO 定时器数 | 5 | **4** | TIM3/4/5/15 |
| HRT 定时器 | 2 (TIM8) | 2 (TIM2) | 硬件改动 |

## 三、`src/spi.cpp` — SPI 总线

| 总线 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| SPI1 | 未使用 | ICM42688P U6, CS=PC15, DRDY=PB2 |
| SPI2 | BMI088 GYR(CS=PD5)+ACC(CS=PD4) | OSD ATXXXX, CS=PB12 |
| SPI3 | BMI270, CS=PA15 | 外部 SPI, CS1=PD4, CS2=PE2 |
| SPI4 | 未使用 | ICM42688P U5, CS=PC13, DRDY=PC14 |

---

## 四、`src/i2c.cpp` — I2C 总线

| 总线 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| I2C1 | 无/外部 PB6/PB7 | 外部磁力计, PB6=SCL, PB7=SDA, 4.7k 上拉 |
| I2C2 | 内部 PB10/PB11 | 内部 DPS368 气压计, PB10=SCL, PB11=SDA |

---

## 五、`src/timer_config.cpp` — PWM 定时器

| 通道 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| TIM1_CH1-4 | PE9,PE11,PE13,PE14 | **删除** (引脚与 SPI4/UART7 冲突) |
| TIM3_CH3-4 | PB0,PB1 | PB0,PB1 (J2-5, J2-6) |
| TIM4_CH1-2 | PD12,PD13 | PD12,PD13,PD14,PD15 (S7-S10) |
| TIM5_CH1-4 | 无 | PA0,PA1,PA2,PA3 (S3-S6) |
| TIM15_CH1-2 | 无 | PE5,PE6 (S11,S12) |

**定时器分组**：TIM3(2ch) + TIM5(4ch) + TIM4(4ch) + TIM15(2ch) = 12 路。

TIM2 保留为 HRT 定时器，PA0~PA3 使用 TIM5 而非 TIM2。

---

## 六、`src/usb.c` — USB 初始化

| 项目 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| VBUS GPIO 配置 | `stm32_configgpio(GPIO_OTGFS_VBUS)` | **空**（无 VBUS 脚） |
| `board_read_VBUS_state()` | 由通用代码生成（读 PA8） | **返回 0**（始终报告已连接） |

---

## 七、`src/led.c` — LED 驱动

| 项目 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| LED 数量 | 3 (Green, Blue, Red) | **2** (Red=0, Blue=1) |
| 映射 | Green=PE2, Blue=PE4, Red=PE3 | Red=PE3, Blue=PE4 |

---

## 八、`src/hw_config.h` — Bootloader 硬件配置

| 项目 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| `BOOTLOADER_DELAY` | 5000 | **8000** |
| `BOARD_VBUS` | `MK_GPIO_INPUT(GPIO_OTGFS_VBUS)` | **删除** |
| `BOARD_USB_VBUS_SENSE_DISABLED` | 无 | **1** |
| `BOARD_PIN_LED_BOOTLOADER` | GPIO_nLED_GREEN | GPIO_nLED_BLUE |
| `BOARD_PIN_LED_ACTIVITY` | GPIO_nLED_BLUE | GPIO_nLED_RED |

---

## 九、`src/init.c` — 板级初始化

| 项目 | MicoAir H743 V2 | myboard H743-Slim |
|------|-----------------|-------------------|
| FLASH_BASED_PARAMS | 启用（flash 参数存储） | **注释掉**（参数存 SD 卡） |
| SD 卡初始化失败 | 不阻塞启动 | 不阻塞启动（与 Matek 一致） |

---

## 十、`nuttx-config/include/board.h` — NuttX 引脚复用

完整替换为 Matek H743-Slim 的 `board.h`，关键差异：

| 外设 | MicoAir | myboard (Matek-based) |
|------|---------|----------------------|
| USART2 | PA2/PA3 | **PD5/PD6** |
| UART4 | PA0/PA1 | **PB9/PB8** |
| I2C1 | PB8/PB9 | **PB6/PB7** |
| SPI2 MOSI | PC3 | **PB15** |
| SPI2 MISO | PC2 | **PB14** |
| SPI2 SCK | PD3 | **PB13** |
| SPI1 | 无 | **PA5/PA6/PD7** |
| SPI4 | 无 | **PE12/PE13/PE14** |
| UART5 | 启用 | **禁用** |
| LED | 3 个 (Red/Green/Blue) | **2 个** (Red/Blue) |

---

## 十一、`nuttx-config/nsh/defconfig` — NuttX 内核配置

| 配置项 | MicoAir | myboard (Matek-based) |
|--------|---------|----------------------|
| SPI1 | 无 | **启用 + DMA** |
| SPI3 | 有 DMA | 无 DMA |
| SPI4 | 无 | **启用 + DMA** |
| I2C1 | 启用 | **启用** (PB6/PB7) |
| UART5 | 启用 | **禁用** |
| USART6_BAUD | 57600 | **未强制设置** |
| CDCACM VENDORID | 0x1B8C | **0x3162** |
| CDCACM PRODUCTID | 0x0036 | **0x0037** |
| CDCACM PRODUCTSTR | "MicoAir743v2" | **"MyBoard-H743"** |

---

## 十二、`nuttx-config/bootloader/defconfig` — Bootloader NuttX 配置

| 配置项 | MicoAir | myboard |
|--------|---------|---------|
| BOARD_LOOPSPERMSEC | 95150 | 95150 |
| USART1 | 启用 | 启用 |
| TIM1 | 无 | 启用 |
| SPI | 无 | 启用 |
| CDCACM VENDORID | 0x3162 | **0x3162** |
| CDCACM PRODUCTID | 0x004b | **0x0037** |
| CDCACM PRODUCTSTR | "MicoAir743v2" | **"MyBoard-H743"** |

---

## 十三、`init/rc.board_sensors` — 传感器启动脚本

| 项目 | MicoAir | myboard |
|------|---------|---------|
| IMU1 | `bmi088 -s -b 2 -A -R 6` | `icm42688p -s -b 1 -R 12` |
| IMU2 | `bmi088 -s -b 2 -G -R 6` | 合并到 IMU1（ICM42688P 是组合 IMU） |
| IMU3 | `bmi270 -s -b 3 -R 0` | `icm42688p -s -b 4 -R 26` |
| 气压计 | `spl06 -I -a 0x77` | `dps310 -I -a 118` |
| 板载罗盘 | `qmc5883l -I -a 0x0D -R 4` | **删除**（无板载罗盘） |

---

## 十四、`init/rc.board_defaults` — 默认参数

| 参数 | MicoAir | myboard |
|------|---------|---------|
| `BAT1_V_DIV` | 21.12 | **11** |
| `BAT2_V_DIV` | 无 | **21** |

---

## 十五、`default.px4board` — PX4 模块配置

### 新增模块
- `CONFIG_DRIVERS_UAVCAN=y` — CAN/UAVCAN 支持
- `CONFIG_BOARD_UAVCAN_INTERFACES=1`
- `CONFIG_MODULES_ATTITUDE_ESTIMATOR_Q=y`
- `CONFIG_MODULES_FW_MODE_MANAGER=y`
- `CONFIG_MODULES_FW_LATERAL_LONGITUDINAL_CONTROL=y`
- `CONFIG_DRIVERS_RC_INPUT=y`

### 删除模块（本板不需要）
- `CONFIG_DRIVERS_CAMERA_CAPTURE`, `CONFIG_DRIVERS_CAMERA_TRIGGER`
- `CONFIG_DRIVERS_DIFFERENTIAL_PRESSURE_*`
- `CONFIG_DRIVERS_GNSS_SEPTENTRIO`
- `CONFIG_DRIVERS_POWER_MONITOR_INA2*`, `CONFIG_DRIVERS_POWER_MONITOR_VOXLPM`
- `CONFIG_DRIVERS_PPS_CAPTURE`
- `CONFIG_DRIVERS_SMART_BATTERY_BATMON`
- `CONFIG_DRIVERS_TAP_ESC`
- `CONFIG_DRIVERS_OSD_MSP_OSD`
- `CONFIG_MODULES_AIRSHIP_ATT_CONTROL`, `CONFIG_MODULES_AIRSPEED_SELECTOR`
- `CONFIG_MODULES_CAMERA_FEEDBACK`, `CONFIG_MODULES_ESC_BATTERY`
- `CONFIG_MODULES_FW_AUTOTUNE_ATTITUDE_CONTROL`, `CONFIG_MODULES_FW_POS_CONTROL`
- `CONFIG_MODULES_GIMBAL`, `CONFIG_MODULES_MC_AUTOTUNE_ATTITUDE_CONTROL`
- `CONFIG_MODULES_PAYLOAD_DELIVERER`
- `CONFIG_SYSTEMCMDS_BL_UPDATE`, `CONFIG_SYSTEMCMDS_BSONDUMP`
- `CONFIG_SYSTEMCMDS_DUMPFILE`, `CONFIG_SYSTEMCMDS_SD_BENCH`, `CONFIG_SYSTEMCMDS_SD_STRESS`
- `CONFIG_SYSTEMCMDS_SERIAL_PASSTHRU`, `CONFIG_SYSTEMCMDS_SERIAL_TEST`
- `CONFIG_SYSTEMCMDS_TESTS`, `CONFIG_SYSTEMCMDS_TUNE_CONTROL`

### 串口映射变化
| 端口 | MicoAir | myboard |
|------|---------|---------|
| URT6 (控制台) | `/dev/ttyS6` | **删除**（由 Matek 配置管理） |
| GPS1 | `/dev/ttyS2` | `/dev/ttyS1` |
| GPS2 | `/dev/ttyS1` | **删除** |
| TEL1 | `/dev/ttyS0` | `/dev/ttyS2` |
| TEL2 | `/dev/ttyS3` | `/dev/ttyS3` |
| TEL3 | `/dev/ttyS4` | `/dev/ttyS5` |
| TEL4 | `/dev/ttyS7` | `/dev/ttyS6` |
| RC | `/dev/ttyS5` | **删除** (由 board_config.h 管理) |

---

## 十六、共享代码补丁

`platforms/nuttx/src/px4/common/hrt_ioctl.c`：添加 `CONFIG_BUILD_FLAT` 条件保护，防止 FLAT 构建中重复定义 `get_latency`。

---

## 十七、仍需实物确认的项目

| 项目 | 说明 |
|------|------|
| ICM42688P 旋转参数 | 当前 `-R 12` / `-R 26`，需根据 PCB 朝向实测 |
| OSD 芯片型号 | U9 推测为 AT7456E/MAX7456，需确认丝印 |
| PWM 电机顺序 | S0~S12 的最终编号映射 |
| VSW/视频切换有效电平 | PD10/PD11 的高/低电平对应状态 |
| 电流传感器比例 | PC1(Cur1) 和 PA7(Cur2) 的 A/V 比例 |

---

*最后更新：2026-07-31*
*固件版本：PX4 v1.18.0-beta1-145-gf1bedda6fe*
