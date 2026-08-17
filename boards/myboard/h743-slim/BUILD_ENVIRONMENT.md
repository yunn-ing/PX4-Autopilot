# myboard/h743-slim 构建环境配置

> 生成日期：2026-08-15

---

## 1. 宿主机与开发容器

| 项 | 值 |
|----|-----|
| 宿主 OS | Windows 11 Home China (build 26200) |
| WSL 发行版 | Ubuntu 24.04.4 LTS |
| 内核 | WSL2 |
| 代码位置 | `/root/PX4-Autopilot` |
| Windows 访问路径 | `\\wsl.localhost\Ubuntu-24.04\root\PX4-Autopilot` |
| 磁盘 | 1007G (已用 22G) |
| 内存 | 7.8 GiB |

---

## 2. 交叉编译工具链

| 工具 | 版本 | 路径 |
|------|------|------|
| arm-none-eabi-gcc | 15:13.2.rel1-2 (13.2.1) 20231009 | `/usr/bin/arm-none-eabi-gcc` |
| arm-none-eabi-gdb | 未安装 | — |
| CMake | 3.28.3 | — |
| Ninja | 1.11.1 | — |
| ccache | 4.9.1 | 命中率 83.61% |
| git | 2.43.0 | — |
| dfu-util | 0.11 | — |

> 另有 Windows 侧工具（PATH 中可见）：
> - `C:\develop\xpack-arm-none-eabi-gcc-15.2.1-1.1` (xpack gcc 15.2.1)
> - `C:\develop\xpack-openocd-0.12.0-7`
> - QGroundControl、u-center2 (UM960 配置)、STM32CubeProgrammer

---

## 3. Python 环境

| 项 | 版本 |
|----|------|
| Python | 3.12.3 |
| empy | 3.3.4 |
| Jinja2 | 3.1.2 |
| kconfiglib | 14.1.0 |
| packaging | 26.2 |
| PyYAML | 6.0.1 |
| toml | 0.10.2 |

> 上述均为 PX4 构建系统必需依赖（参数生成、Kconfig、串口配置模板）。

---

## 4. CMake 构建配置

从 `build/myboard_h743-slim_default/CMakeCache.txt` 提取：

| 项 | 值 |
|----|-----|
| 工具链文件 | `platforms/nuttx/cmake/Toolchain-arm-none-eabi.cmake` |
| 编译类型 | MinSizeRel |
| 平台 | nuttx |
| 架构 | cortex-m7 |
| 工具链名 | arm-none-eabi |
| ABI | arm-none-eabi (GNU EABI) |
| 硬件浮点 | 双精度 (double FP) |

---

## 5. 关键环境变量

PX4 构建一般**无需额外环境变量**，工具链已在 PATH 中。构建过程中会用到的变量：

| 变量 | 用途 |
|------|------|
| `CCACHE_DISABLE=1` | 临时关闭 ccache（排查缓存问题时） |
| `PX4_GIT_TAG` | 构建时自动注入，当前 `v1.18.0-beta1-152-gf119b85320` |

---

## 6. 完整环境安装清单（从零搭建时参考）

```sh
# 1. 系统依赖
sudo apt update
sudo apt install -y \
    cmake ninja-build ccache git \
    python3 python3-pip \
    dfu-util \
    gcc-arm-none-eabi

# 2. Python 依赖
pip3 install --user \
    empy jinja2 kconfiglib packaging pyyaml toml

# 3. 拉取代码（含子模块）
git clone --recursive https://github.com/PX4/PX4-Autopilot.git
cd PX4-Autopilot

# 4. 初始化子模块（若未 recursive）
git submodule update --init --recursive
```

---

## 7. WSL USB 直通（烧录必需）

```powershell
# Windows PowerShell 管理员
usbipd wsl list                          # 查看 USB 设备
usbipd wsl attach --busid <BUSID>       # 直通到 WSL
```

烧录方式：

| 方式 | 适用场景 |
|------|---------|
| `dfu-util` (WSL) | 已直通 USB，按住 BOOT0 上电进 DFU |
| STM32CubeProgrammer (Windows) | USB 直通失败时，直接读 `\\wsl.localhost\...\combined.bin` |
| `make ... upload` | 通过 bootloader 的 USB CDC 升级主固件 |

---

## 8. 常用编译/烧录命令

```sh
# 编译 bootloader
make myboard_h743-slim_bootloader

# 编译主固件（增量）
make myboard_h743-slim_default

# 全量清理重建
rm -rf build/myboard_h743-slim_default && make myboard_h743-slim_default

# 合并固件
python3 -c "
bl=open('build/myboard_h743-slim_bootloader/myboard_h743-slim_bootloader.bin','rb').read()
app=open('build/myboard_h743-slim_default/myboard_h743-slim_default.bin','rb').read()
open('build/myboard_h743-slim_combined.bin','wb').write(bl + b'\xff'*(0x20000-len(bl)) + app)
"

# DFU 烧录合并固件
dfu-util -a 0 -D build/myboard_h743-slim_combined.bin -s 0x08000000

# 通过 bootloader 烧主固件
make myboard_h743-slim_default upload
```

---

## 9. 编译缓存注意事项

| 问题 | 现象 | 解决 |
|------|------|------|
| defconfig 改后不生效 | `ninja: no work to do` | 清理 NuttX 缓存后重建 |
| NuttX .config 缓存污染 | 串口/SPI 禁不掉 | 删除 `platforms/nuttx/NuttX/nuttx/.config` |
| 参数未更新 | 新参数在固件中缺失 | `rm -rf build/<target>` 全量重建 |

```sh
# NuttX 缓存清理（遇到 defconfig 不生效时）
rm -f platforms/nuttx/NuttX/nuttx/.config
rm -f platforms/nuttx/NuttX/nuttx/defconfig
```

---

## 10. 地面站与调试工具

| 工具 | 用途 |
|------|------|
| QGroundControl | 参数配置、校准、固件烧录 |
| u-center2 | UM960/UM980 配置（波特率、NMEA 报文） |
| UPrecise | UM960/UM980 上位机（GGA/RMC/VTG 报文勾选） |
| STM32CubeProgrammer | DFU 烧录 |
| NSH (USB CDC) | 飞控命令行调试 |
