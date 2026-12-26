# AT32F403A-FOC

基于 AT32F403ARGT7 的电机 FOC 控制项目，使用 CMake + arm-none-eabi-gcc 构建。

## 硬件环境

- MCU: AT32F403ARGT7
- IDE: AT32 WorkBench
- 工具链: arm-none-eabi-gcc
- 构建: CMake

## 功能模块

| 模块 | 说明 | 接口 |
|:---|:---|:---|
| svpwm | SVPWM 空间矢量调制 | - |
| svpwm_at32 | SVPWM 的 AT32 TMR 适配层 | TMR |
| encoder | 编码器角度/速度采集 | TMR+GPIO |
| pid | PID 控制器（位置式/增量式） | - |
| wk_can | CAN 通信 | CAN |
| wk_usart | 串口调试输出 | USART |

## 编码器与电机参数

| 项目 | 值 |
|:---|:---|
| 编码器 | MT5701 磁编码器模块，ABZ 模式 |
| ABZ 输出 | 1024 PPR，4 倍频后 4096 counts/机械圈 |
| 电机极对数 | 7 |
| 电角度一圈 | 4096 / 7 ≈ 585.1 counts |

## 当前状态

- [x] SVPWM 开环驱动跑通
- [x] PID 控制器封装（位置式 + 增量式）
- [x] 编码器接口配置调试完成
- [x] VF开环调试

## 已知限制

当前驱动板未引出相电流采样（无采样电阻 / 运放电路），
无法实现电流闭环，本项目实现到 VF 开环层级：

- 电流环：缺失（无相电流采样通路）
- 速度环：可用编码器反馈实现，待调试
- 位置环：依赖速度环，待实现

后续可通过外接 INA240 或驱动器模拟量反馈补齐电流采样。

## 适用范围

- 电机：小扭矩空心杯/无刷电机（0.5~1g·cm 级别）
- 控制模式：VF 开环，空载或极轻载
- 编码器：16 位绝对值编码器（如 AS5047P）
- 平台：AT32F403ARGT7

## 已知局限

- 速度环增益保守，带载能力有限
- 未实现 FOC 闭环，无电流采样
- 长时间运行后 theta 累加可能影响精度（建议定期重置）

## 踩坑记录

### 1. TMR3 编码器模式 GPIO 必须配成 INPUT

**现象**：编码器计数始终为 0，`tmr_counter_value_get()` 恒返回 0。

**原因**：PA6/PA7 按普通复用功能的习惯配成了 `GPIO_MODE_MUX`，
但 AT32 的 TMR 编码器输入属于**双向复用**，GPIO 必须配置为
`GPIO_MODE_INPUT` ，否则输入通路被切断。
是否上拉取决于编码器的种类，但是带上拉不会影响无需上拉的编码器，建议都配置为上拉。

```
/* 错误 */
gpio_init(GPIOA, GPIO_MODE_MUX, GPIO_OSPEED_HIGH, GPIO_PIN_6 | GPIO_PIN_7);

/* 正确 */
gpio_init(GPIOA, GPIO_MODE_INPUT, GPIO_OSPEED_HIGH, GPIO_PIN_6 | GPIO_PIN_7);
gpio_pull_up_enable(GPIOA, GPIO_PIN_6 | GPIO_PIN_7);

```

## 编译

```bash
cmake --preset <preset-name>
cmake --build build
```
## 许可与第三方代码

### 本项目原创代码

以下由本人编写的 C++ 模块采用 MIT 协议，详见 [LICENSE](LICENSE)：

- `project/src/main.cpp`
- `project/src/motor_control.cpp`
- `project/src/svpwm.cpp`、`project/src/svpwm_at32.cpp`
- `project/src/pwm_gpio.cpp`
- `project/src/encoder.cpp`

### 第三方代码

本仓库其余内容均为第三方代码，版权归各自原作者所有，
遵循其原始许可协议分发，本项目不对其主张任何权利。

**Artery Technology AT32F403A_407 固件库与工程模板（BSD-3-Clause）**

- `libraries/cmsis/`、`libraries/drivers/`：外设驱动库
- `project/src/at32f403a_407_int.c`、`at32f403a_407_wk_config.c`：工程模板
- `project/src/wk_*.c`：AT32 WorkBench 外设封装层
- `project/inc/`：官方头文件
- `startup_at32f403a_407.s`：启动文件
- `AT32F403AxG_FLASH.ld`：链接脚本

Copyright (c) 2025, Artery Technology, All rights reserved.
SPDX-License-Identifier: BSD-3-Clause
来源：https://www.arterytek.com/

**工具链生成文件**

- `project/src/syscalls.c`、`sysmem.c`：由 ARM GCC 工具链生成的系统调用桩函数