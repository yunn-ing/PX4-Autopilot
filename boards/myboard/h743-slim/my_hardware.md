【原理图硬件参数提取结果（最终复核版）】

提取依据：

* H743.pdf原理图第1-4页
* 用户提供的官网接口定义图、技术参数表
* 用户实机确认：SPL06-001实际地址为0x77
* STM32引脚复用及当前PX4 `micoair/h743-v2`板级配置用于唯一映射验证
* 标记规则：

  * 「原理图确认」：原理图直接给出
  * 「复用推导」：由STM32引脚组合唯一确定
  * 「模板参数」：当前PX4模板值，不等同于原理图硬件参数
  * 「待实测」：现有资料无法唯一确定

板卡名称：TOFKH743_V1
原理图版本：V1.0
MCU：STM32H743VIT6
官网尺寸：36mm × 36mm × 8mm
安装孔距：30.5mm × 30.5mm
安装孔径：4mm
重量：10g

=== 1. MCU核心基础 ===

芯片型号：STM32H743VIT6
主频：480MHz
Flash：2MB
RAM：1MB

主晶振HSE：

* 器件：X1
* 频率：8MHz
* OSC_IN：PH0-OSC_IN
* OSC_OUT：PH1-OSC_OUT
* 器件类型特征：三端谐振器/晶振形式
* GND端：接地
* 负载电容：器件内部集成
* 外接负载电容：无

低速晶振LSE：

* 外部32.768kHz晶振：未配置
* PC14-OSC32_IN实际用途：BMI088_INT1
* PC15-OSC32_OUT实际用途：BMI088_INT3
* LSE频率：无外部LSE，不填写32.768kHz硬件晶振

BOOT0：

* 引脚：BOOT0
* 下拉电阻：R6，10kΩ至GND
* 按键：SW1
* 默认电平：低
* 按键动作：BOOT0连接+3.3V，变为高电平
* 用途：进入系统Bootloader/启动模式选择

BOOT1：

* 独立BOOT1封装引脚：无
* PB2连接：R1，10kΩ下拉至GND
* PB2原理图标注：PB2
* 结论：PB2不得作为本设计的独立BOOT1硬件引脚处理

复位电路：

* MCU引脚：NRST
* 网络名：RESET
* 上拉：原理图标注“MCU内部上拉”
* 对地电容：C1，100nF
* 外部复位按键：无
* 外部复位监控芯片：无

SWD：

* SWDIO：PA13
* SWCLK：PA14
* P13 Pin1：+3.3V
* P13 Pin2：GND
* P13 Pin3：PA13/SWDIO
* P13 Pin4：PA14/SWCLK
* P13安装/外壳脚：GND

MCU特殊硬件连接：

* PA8：经R5 0Ω直接接GND
* PA8实际硬件状态：固定低电平
* PA8未连接USB VBUS

原理图页码：第1页、第3页。

=== 2. SPI总线 ===

【SPI1】

控制器：SPI1（复用推导）

SCK：

* GPIO：PA5
* 功能：SPI1_SCK
* 网络名：AT-CLK

MISO：

* GPIO：PA6
* 功能：SPI1_MISO
* 网络名：AT-MISO

MOSI：

* GPIO：PA7
* 功能：SPI1_MOSI
* 网络名：AT-MOSI

挂载器件1：AT7456E

* 类型：模拟视频OSD
* CS：PB12
* CS类型：普通GPIO片选
* CS网络名：AT-CS
* 外部时钟：Y1，27MHz
* RESET#：直接上拉至+3.3V
* HSYNC#：R39 1kΩ上拉至+3.3V
* VSYNC#：R40 1kΩ上拉至+3.3V
* 中断/DRDY：无
* 供电：+3.3V
* 总线电平转换：无
* SCK/MISO/MOSI/CS上拉或下拉：无

PX4模板状态：

* 当前`micoair/h743-v2`模板没有注册SPI1
* 当前模板没有注册AT7456E
* 当前模板SPI设备表只包含SPI2的BMI088和SPI3的BMI270。

原理图页码：第3页。

【SPI2】

控制器：SPI2（复用推导）

SCK：

* GPIO：PD3
* 功能：SPI2_SCK

MISO：

* GPIO：PC2
* 功能：SPI2_MISO

MOSI：

* GPIO：PC3
* 功能：SPI2_MOSI

挂载器件1：BMI088加速度计部分

* CS：PD4
* 器件引脚：CSB1
* DRDY/INT：PC14
* 器件引脚：INT1
* MISO：PC2/SDO1

挂载器件2：BMI088陀螺仪部分

* CS：PD5
* 器件引脚：CSB2
* DRDY/INT：PC15
* 器件引脚：INT3
* MISO：PC2/SDO2

其他连接：

* INT2：未连接
* INT4：未连接
* PS：接GND，选择SPI模式
* GNDA、GNDIO：GND
* VDD、VDDIO：3.3V1
* 电平转换：无
* 总线上拉/下拉：无

共享关系：

* PC2同时连接BMI088的SDO1与SDO2
* 两个内部传感器使用独立CS，共用MISO

原理图页码：第3页。

【SPI3】

控制器：SPI3（复用推导）

SCK：

* GPIO：PB3
* 功能：SPI3_SCK
* 网络名：BMI270_SCLK

MISO：

* GPIO：PB4
* 功能：SPI3_MISO
* 网络名：BMI270_MISO

MOSI：

* GPIO：PD6
* 功能：SPI3_MOSI
* 网络名：BMI270_MOSI

挂载器件1：BMI270

* CS：PA15
* CS类型：普通GPIO片选
* 网络名：BMI270_CS
* INT1：PB7
* 网络名：BMI270_EXTI
* INT2：未连接
* VDD、VDDIO：3.3V1
* 电平转换：无
* 总线上拉/下拉：无

外置SPI Flash：无

原理图页码：第3页。

=== 3. I2C总线 ===

【I2C1】

控制器：I2C1

SCL：

* GPIO：PB8
* 功能：I2C1_SCL

SDA：

* GPIO：PB9
* 功能：I2C1_SDA

板载器件：无
用途：外接I2C设备、GPS组合接口

上拉电阻：

* SCL/PB8：R36，5.1kΩ
* SDA/PB9：R37，5.1kΩ
* 上拉电源：**+5V**
* 电平转换器：无

🔴【修正】此前填写为上拉至+3.3V不正确；放大复核原理图后，R36、R37明确上拉至+5V。

P6独立I2C1接口：

* Pin1：GND
* Pin2：+5V
* Pin3：PB8/I2C1_SCL
* Pin4：PB9/I2C1_SDA

P7 GPS1/I2C1组合接口：

* Pin1：GND
* Pin2：+5V
* Pin3：PD8/USART3_TX
* Pin4：PD9/USART3_RX
* Pin5：PB8/I2C1_SCL
* Pin6：PB9/I2C1_SDA

PX4总线属性：当前模板注册为外部I2C总线。

原理图页码：第3页。

【I2C2】

控制器：I2C2

SCL：

* GPIO：PB10
* 功能：I2C2_SCL
* 网络名：IIC2_SCL

SDA：

* GPIO：PB11
* 功能：I2C2_SDA
* 网络名：IIC2_SDA

上拉电阻：

* SCL/PB10：R45，5.1kΩ
* SDA/PB11：R46，5.1kΩ
* 上拉电源：+3.3V主电源
* 传感器供电：3.3V1
* 电平转换器：无

挂载器件1：SPL06-001

* 类型：气压传感器
* SCL：PB10
* SDA：PB11
* CSB：接GND，选择I2C模式
* SDO/ADDR：连接PD0
* SDO=GND：0x76
* SDO=VCC：0x77
* 实际7位地址：0x77
* 实际运行状态：SDO为高逻辑
* 地址确认：用户实机确认，当前PX4模板也以0x77启动。
* R44：100kΩ，SDO至GND
* R44图形状态：原理图中灰显并带交叉填充，表示不装/DNP
* 中断/DRDY：原理图未引出独立DRDY

PD0结论：

* 硬件实际功能：SPL06 SDO/地址选择
* 不能标注为SPL06 DRDY
* 0x77只能证明运行时SDO为高，不能仅凭原理图断言PD0一定配置为推挽输出高
* 当前PX4模板将PD0命名为`GPIO_I2C2_DRDY1_SPL06`，与原理图实际功能不一致。

挂载器件2：QMC5883L

* 类型：三轴磁传感器
* SCL：PB10
* SDA：PB11
* DRDY：未连接
* VDD：3.3V1
* VDDIO：3.3V1
* SETP：经C42 220nF连接GND
* SETC：经C43 4.7µF连接GND
* 固定7位地址：0x0D
* 地址依据：器件固定地址及当前PX4模板启动配置。

原理图页码：第3页。

=== 4. 串口/UART ===

【USART1】

* TX：PA9/USART1_TX
* RX：PA10/USART1_RX
* 功能：TELEM1/SERIAL1
* P8 Pin1：GND
* P8 Pin2：+5V
* P8 Pin3：TX1/PA9
* P8 Pin4：RX1/PA10
* CTS/RTS：无

【USART2】

* TX：PA2/USART2_TX
* RX：PA3/USART2_RX
* 功能：GPS2、DJI O3/O4、模拟VTX控制
* CTS/RTS：无

P10 DJI接口：

* Pin1：+12V
* Pin2：GND
* Pin3：TX2/PA2
* Pin4：RX2/PA3
* Pin5：GND
* Pin6：RX6/PC7

P11模拟VTX接口：

* Pin1：+12V
* Pin2：GND
* Pin3：VIDEO_OUT
* Pin4：TX2/PA2

【USART3】

* TX：PD8/USART3_TX
* RX：PD9/USART3_RX
* 功能：GPS1/SERIAL3
* 接口：P7
* CTS/RTS：无

【UART4】

* TX：PA0/UART4_TX
* RX：PA1/UART4_RX
* 功能：TELEM2/SERIAL4
* P4 Pin1：GND
* P4 Pin2：+5V
* P4 Pin3：TX4/PA0
* P4 Pin4：RX4/PA1
* CTS/RTS：无

【UART5】

* TX：PB6/UART5_TX
* RX：PB5/UART5_RX
* 功能：TELEM3/SERIAL5
* P3 Pin1：GND
* P3 Pin2：+5V
* P3 Pin3：TX5/PB6
* P3 Pin4：RX5/PB5
* CTS/RTS：无

【USART6】

* TX：PC6/USART6_TX
* RX：PC7/USART6_RX
* 功能：RC/SERIAL6
* P9 Pin1：GND
* P9 Pin2：+5V
* P9 Pin3：TX6/PC6
* P9 Pin4：RX6/PC7
* PC7同时连接P10 Pin6
* 外部反相器：无
* CTS/RTS：无

【UART7】

* RX：PE7/UART7_RX
* TX：未引出
* 接口位置：P1 Pin7
* 官网信号名：RX7
* 实际硬件形式：仅接收
* PE8：原理图未连接UART7接口
* CTS/RTS：无

🔴【模板差异】当前PX4模板定义UART7_TX为PE8，但本原理图没有将PE8引至连接器。

【UART8】

* TX：PE1/UART8_TX
* RX：PE0/UART8_RX
* TX串联电阻：R47，33Ω
* RX串联电阻：R48，33Ω
* 功能：板载蓝牙数传
* 供电：3.3V2
* U12 Pin2连接PE1
* U12 Pin3连接PE0
* 原理图旁注明确：

  * U12 Pin2：模块串口输入
  * U12 Pin3：模块串口输出

🔴【符号文字冲突】

* U12符号把Pin2标为TX、Pin3标为RX
* 旁注则定义Pin2为模块输入、Pin3为模块输出
* 板级代码应以MCU网络方向为准：PE1为MCU TX，PE0为MCU RX

U12完整模块型号：原理图未明确标注
相关芯片标注：BP2P063、GD32E230

原理图页码：第3-4页。

=== 5. CAN总线 ===

CAN控制器：未配置
CAN_TX：未配置
CAN_RX：未配置
CAN收发器：未配置
CAN终端电阻：未配置
CAN接口：未配置

原理图页码：第1-4页。

=== 6. 执行器输出（PWM/DSHOT） ===

总通道数：10路
输出名称：M1-M10
电平：3.3V MCU GPIO
独立电平转换：无
独立驱动芯片：无
每路串联电阻：100Ω

【M1】

* GPIO：PE14
* 定时器：TIM1_CH4
* 电阻：R16 100Ω
* DShot DMA：TIM1 `DMA::Index1`

【M2】

* GPIO：PE13
* 定时器：TIM1_CH3
* 电阻：R17 100Ω
* DShot DMA：TIM1 `DMA::Index1`

【M3】

* GPIO：PE11
* 定时器：TIM1_CH2
* 电阻：R18 100Ω
* DShot DMA：TIM1 `DMA::Index1`

【M4】

* GPIO：PE9
* 定时器：TIM1_CH1
* 电阻：R19 100Ω
* DShot DMA：TIM1 `DMA::Index1`

【M5】

* GPIO：PB1
* 定时器：TIM3_CH4
* 电阻：R21 100Ω
* DShot DMA：TIM3 `DMA::Index1`

【M6】

* GPIO：PB0
* 定时器：TIM3_CH3
* 电阻：R22 100Ω
* DShot DMA：TIM3 `DMA::Index1`

【M7】

* GPIO：PD12
* 定时器：TIM4_CH1
* 电阻：R23 100Ω
* DShot DMA：TIM4 `DMA::Index1`

【M8】

* GPIO：PD13
* 定时器：TIM4_CH2
* 电阻：R24 100Ω
* DShot DMA：TIM4 `DMA::Index1`

【M9】

* GPIO：PE5
* 定时器：TIM15_CH1
* 电阻：R25 100Ω
* DShot DMA：未配置
* 当前PX4模板用途：普通PWM

【M10】

* GPIO：PE6
* 定时器：TIM15_CH2
* 电阻：R26 100Ω
* DShot DMA：未配置
* 当前PX4模板用途：普通PWM

DMA汇总：

* TIM1/M1-M4：`DMA::Index1`
* TIM3/M5-M6：`DMA::Index1`
* TIM4/M7-M8：`DMA::Index1`
* TIM15/M9-M10：无DMA参数

当前PX4模板定时器表与上述GPIO和通道逐项一致。([GitHub][1])

官网协议说明：

* M1-M8：PWM、DShot、双向DShot，取决于固件
* M9-M10：官网未明确标注DShot
* 当前PX4目标启用了DShot驱动。

附加定时器输出：

* LED Strip：PD14/TIM4_CH3
* PD14与M7、M8共用TIM4但使用不同通道
* 当前PX4 `timer_io_channels`未注册PD14/TIM4_CH3
* PD14不计入10路电机输出

P1电调接口：

* Pin1：GND
* Pin2：VBAT/VIN
* Pin3：M1/PE14
* Pin4：M2/PE13
* Pin5：M3/PE11
* Pin6：M4/PE9
* Pin7：RX7/PE7
* Pin8：Curr/PC1
* Pin9、Pin10：GND/固定脚

P2电调接口：

* Pin1：GND
* Pin2：VBAT/VIN
* Pin3：M5/PB1
* Pin4：M6/PB0
* Pin5：M7/PD12
* Pin6：M8/PD13
* Pin7：M9/PE5
* Pin8：M10/PE6
* Pin9、Pin10：GND/固定脚

原理图页码：第3页。

=== 7. 板载传感器专项 ===

【BMI088】

* 总线：SPI2
* SCK：PD3
* MISO：PC2
* MOSI：PC3
* Accel CS：PD4
* Gyro CS：PD5
* Accel INT：PC14
* Gyro INT：PC15
* 供电：3.3V1
* 原理图安装方向：未明确标注
* 当前模板初始Rotation：`-R 6`
* 对应模板假设：Yaw 270°、不倒置
* 最终硬件方向：待实机逐轴验证

【BMI270】

* 总线：SPI3
* SCK：PB3
* MISO：PB4
* MOSI：PD6
* CS：PA15
* INT1：PB7
* 供电：3.3V1
* 原理图安装方向：未明确标注
* 当前模板初始Rotation：`-R 0`
* 对应模板假设：无旋转、不倒置
* 最终硬件方向：待实机逐轴验证

【SPL06-001】

* 总线：I2C2
* SCL：PB10
* SDA：PB11
* ADDR/SDO：PD0
* CSB：GND
* 实际地址：0x77
* 供电：3.3V1
* 安装方向：不适用

【QMC5883L】

* 总线：I2C2
* SCL：PB10
* SDA：PB11
* DRDY：未连接
* 地址：0x0D
* 供电：3.3V1
* 原理图安装方向：未明确标注
* 当前模板初始Rotation：`-R 4`
* 对应模板假设：Yaw 180°、不倒置
* 最终硬件方向：待实机逐轴验证

模板中的传感器启动参数分别为BMI088 `-R 6`、BMI270 `-R 0`、SPL06 `0x77`及QMC5883L `0x0D -R 4`。这些Rotation值是固件模板参数，不是原理图直接标注。

原理图页码：第3页。

=== 8. 其他板载外设 ===

【SD/TF卡】

* 控制器：SDMMC1
* 模式：4位
* DAT0：PC8
* DAT1：PC9
* DAT2：PC10
* DAT3：PC11
* CMD：PD2
* CLK：PC12
* 供电：+3.3V
* DAT0上拉：R31 10kΩ
* DAT1上拉：R30 10kΩ
* DAT2上拉：R27 10kΩ
* DAT3上拉：R28 10kΩ
* CMD上拉：R29 10kΩ
* CLK上拉：无
* 独立卡检测GPIO：无
* 写保护GPIO：无
* 官网标配：4GB TF卡

原理图页码：第3页。

【USB】

* 接口：USB Type-C
* 控制器：USB_OTG_FS
* USB_DM：PA11
* USB_DP：PA12
* DN1与DN2：并联至PA11
* DP1与DP2：并联至PA12
* VBUS Pin2与Pin11：并联
* VBUS经D2/DS34W单向连接+5V
* CC2：R42 5.1kΩ至GND
* CC1：未连接
* SBU2：R43 5.1kΩ至GND
* SBU1：未连接
* 外壳Pin13、Pin14：GND
* PA8：经0Ω接GND，不是VBUS检测

🔴【原理图连接异常】

* 只有CC2具有5.1kΩ下拉
* CC1无下拉
* R43连接SBU2而非CC1

🔴【PX4模板冲突】

* 当前模板把PA8定义为USB VBUS检测输入
* 本原理图PA8实际固定接GND。

原理图页码：第1页、第3页。

【安全开关】

* 独立安全开关：无
* GPIO：无
* 有效电平：不适用
* SW1实际硬件功能：BOOT0按键
* 官网文字“蓝牙电源控制”对应的硬件网络：原理图未显示，无法提取GPIO

【MCU状态LED】

* LED1：RGB共阳极
* 公共端：+3.3V
* 有效电平：低电平点亮
* 通道1：PE2，经R2 1kΩ
* 通道2：PE3，经R3 1kΩ
* 通道3：PE4，经R4 1kΩ

颜色信息冲突：

* LED符号内部：PE2→R、PE3→G、PE4→B
* 中文文字：PE2→绿色、PE3→红色、PE4→蓝色
* 当前PX4模板：PE2绿色、PE3红色、PE4蓝色。

最终处理：

* 板级初始配置可采用PE2绿、PE3红、PE4蓝
* PE2/PE3真实发光颜色仍建议实机点亮确认
* 电气有效电平已确定为低有效

【蓝牙模块LED】

* LED2颜色：蓝色
* 控制端：U12内部PA1
* 串联电阻：R11 1kΩ
* 高电平点亮
* 不由STM32直接控制

【LED灯带】

* GPIO：PD14
* 复用：TIM4_CH3
* 串联电阻：R33 1kΩ
* 接口：P5 Pin3
* 电源：P5 Pin2 +5V
* 数据协议：原理图未明确标注

【蜂鸣器】

* GPIO：PD15
* 有效电平：高
* 驱动管：Q1/SS8050W
* 驱动方式：NPN低边驱动
* 基极电阻：R32 100Ω
* 基极下拉：R34 10kΩ
* 接口：P5 Pin4/Buzzer-
* 蜂鸣器正端供电：+5V

【电池电压检测】

* GPIO：PC0
* ADC功能：ADC123_INP10
* 当前PX4模板实例：ADC1_CH10
* 上分压：R50 20kΩ
* 下分压：R52 1kΩ
* 滤波：C51 100nF
* 硬件理论倍率：21.0
* 公式：VBAT=ADC电压×21
* 当前模板默认校准值：`BAT1_V_DIV=21.12`
* 21.12属于软件校准值，不是原理图电阻理论值。

【电流检测】

* GPIO：PC1
* ADC功能：ADC123_INP11
* 当前PX4模板实例：ADC1_CH11
* 输入信号：Curr，来自外接电调
* 串联电阻：R20 1kΩ
* 板载采样电阻：无
* 板载电流放大器：无
* 板载分压网络：无
* 板载滤波电容：无
* 硬件A/V系数：原理图未明确标注
* 当前模板默认值：`BAT1_A_PER_V=40`
* 40A/V是模板针对外部电调的默认参数，不是本板原理图推导值。

【模拟视频OSD】

* 芯片：AT7456E
* 总线：SPI1
* CS：PB12
* 晶振：27MHz
* 视频输入接口：P12

  * Pin1：+12V
  * Pin2：GND
  * Pin3：VIDEO_IN
* 输入端接：R41 75Ω
* 视频输出接口：P11

  * Pin1：+12V
  * Pin2：GND
  * Pin3：VIDEO_OUT
  * Pin4：TX2/PA2
* 输出端接：R38 75Ω
* 当前PX4模板：未注册AT7456E硬件OSD

原理图页码：第1、第2、第3、第4页。

=== 9. 电源系统 ===

【电池输入】

* 网络：VIN/VBAT
* 官网输入范围：3-8S
* P1/P2 VBAT：原始电池电压直通
* 保护器件：D5跨接VIN与GND
* D5标注：40V
* D5完整型号：原理图未明确标注

注意：

* 电调接口VBAT/VIN：原始电池电压
* MCU的VBAT引脚：连接+3.3V
* 两个VBAT名称不属于同一电压域

【12V BEC】

* 芯片：U2/SY8303AAIC
* 输入：VIN
* 输出网络：+12V
* 官网额定：12V/3A
* R9：100kΩ
* R10：5.1kΩ
* 理论设定：12.36V
* FS电阻：R7 100kΩ
* 开关频率：1MHz
* EN：经R8 10kΩ连接VIN
* 电感：L2 6.8µH

【5V BEC】

* 芯片：U3/SY8303AAIC
* 输入：VIN
* 反馈前输出设定：5.22V
* 输出经D1/DS34W形成+5V
* 官网额定：5V/3A
* R14：100kΩ
* R15：13kΩ
* FS电阻：R12 100kΩ
* 开关频率：1MHz
* EN：经R13 10kΩ连接VIN
* 电感：L3 6.8µH

【主+3.3V】

* 稳压器：U4/SPX3819M5-L-3-3/TR
* 输入：+5V
* 输出：+3.3V
* 主要负载：

  * STM32H743VIT6
  * AT7456E
  * TF卡
  * RGB LED
  * SWD
  * I2C2上拉

【传感器3.3V1】

* 稳压器：U5/SPX3819M5-L-3-3/TR
* 输入：+5V
* 输出经L4形成3.3V1
* 负载：

  * BMI088
  * BMI270
  * SPL06-001
  * QMC5883L

【蓝牙3.3V2】

* 稳压器：U6/SPX3819M5-L-3-3/TR
* 输入：+5V
* 输出：3.3V2
* 负载：

  * U12蓝牙数传模块
  * BP2P063/GD32E230相关电路

原理图页码：第1-3页。

=== 对照micoair h743 v2模板核心差异汇总 ===

【一致项】

* MCU：STM32H743VIT6
* HSE：8MHz
* SPI2 BMI088引脚、CS、DRDY一致
* SPI3 BMI270引脚、CS、DRDY一致
* I2C1外部、I2C2内部定义一致
* SPL06地址0x77一致
* QMC5883L地址0x0D一致
* 10路PWM引脚和定时器一致
* TIM1/TIM3/TIM4 DShot DMA配置一致
* TIM15无DShot DMA
* RGB LED模板映射为PE2绿、PE3红、PE4蓝
* ADC使用PC0/通道10、PC1/通道11

【差异1：USB VBUS】

* 原理图：PA8经0Ω接GND
* 模板：PA8定义为USB VBUS输入
* 结论：🔴明确冲突

【差异2：SPL06 PD0】

* 原理图：PD0为SDO/ADDR
* 模板：命名为SPL06 DRDY/EXTI
* 结论：🔴功能命名不一致

【差异3：UART7 TX】

* 原理图：只引出PE7/UART7_RX
* 模板：同时定义PE8/UART7_TX
* 结论：🔴PE8不可视为板外已连接信号

【差异4：SPI1/AT7456E】

* 原理图：SPI1及AT7456E完整存在
* 模板：未注册SPI1和AT7456E
* 结论：硬件存在，当前模板未适配

【差异5：传感器Rotation】

* 原理图：没有安装方向文字
* 模板：

  * BMI088：R6
  * BMI270：R0
  * QMC5883L：R4
* 结论：模板值可作为首次启动值，不能代替实机方向验证

=== 最终仍存疑项目 ===

1. BMI088实际安装Rotation：待实机逐轴验证。
2. BMI270实际安装Rotation：待实机逐轴验证。
3. QMC5883L实际安装Rotation：待实机逐轴验证。
4. PE2/PE3对应的真实LED发光颜色：符号与中文注释冲突，待点亮确认。
5. U12蓝牙模块完整商品型号：原理图未标注。
6. 外接电调Curr输出的实际A/V系数及零点：由电调决定。
7. 官网所称“BOOT按键兼蓝牙电源控制”的蓝牙控制电路：原理图未显示。

=== 最终校验 ===

1. 所有已确认MCU信号均已填写完整GPIO端口+位号。
2. 未发现同一GPIO同时承担两个独立运行功能；列出的共享均为同网络或不同定时器通道。
3. DShot DMA已确认：TIM1/TIM3/TIM4为`DMA::Index1`，TIM15无DMA。
4. SPL06实际地址已确认：0x77；PD0硬件功能为SDO/ADDR。
5. I2C1上拉电源已修正为+5V。
6. USB PA8、Type-C CC连接及模板冲突已明确。

