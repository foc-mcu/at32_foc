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
| motor_control | 电机闭环控制（V/F 开环拖动 + 速度 PI） | TMR+USART |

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
- [x] VF + 速度环闭环验证通过（目标 171.4RPM / 20Hz，实测误差 +1.3%，转速波动 ±5.5%，低速无异响、无失步）

## 已知限制

当前驱动板未引出相电流采样（无采样电阻 / 运放电路），
无法实现电流闭环，本项目实现到 VF 开环层级：

- 电流环：缺失（无相电流采样通路）
- 速度环：可用编码器反馈实现，待调试
- 位置环：依赖速度环，待实现

后续可通过外接 INA240 或驱动器模拟量反馈补齐电流采样。

闭环调试记录 · 2026-12-20
目标转速 171.4 RPM（20Hz × 60 / 7 对极），MT5701 ABZ 4倍频 4096 counts/机械圈。
调试手段：通过Vofa保留一位小数，目标应该变成171.4×10
| 参数 | 值 | 说明 |
|---|---|---|
| AMP_OFFSET | 3.0f | V/F 基点电压，低速下克服铁损/摩擦 |
| AMP_MAX | 3.5f | 幅值限幅 |
| PI 输出限幅 | ±0.5f | 防突跳失步 |
| Kp / Ki / 死区 | 0.3 / 0.5 / 0.5Hz | 速度环 |
| SPEED_DECIM | 50（5ms） | 实测优于 500，响应更快 |

三轮对比结论

| 版本 | OFFSET | PI限幅 | 现象 |
|---|---|---|---|
| V1 | 3.0V | ±0.5 | 转速 1675~1864，波动±5.5%，无失步，定版 ✅ |
| V2 | 2.5V | ±0.5 | 频率 19.99Hz 恒定，PI≈0；转速波动来自电机侧，非控制环 |
| V3 | 2.5V | ±2.0 | 转速 571~1171 跳变——测速溢出 Bug，数据作废 |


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
