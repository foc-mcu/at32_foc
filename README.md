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
| encoder | 编码器角度/速度采集 | TMR |
| pid | PID 控制器（位置式/增量式） | - |
| wk_can | CAN 通信 | CAN |
| wk_usart | 串口调试输出 | USART |

## 当前状态

- [x] SVPWM 开环驱动跑通
- [x] PID 控制器封装（位置式 + 增量式）
- [ ] 编码器接口配置调试中
- [ ] 电流环闭环
- [ ] 速度环闭环

## 编译

```bash
cmake --preset <preset-name>
cmake --build build
