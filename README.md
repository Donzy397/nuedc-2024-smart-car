# NUEDC 2024 · H 题 自动行驶小车

2024 年全国大学生电子设计竞赛（TI 杯）H 题「自动行驶小车」参赛作品，获省级奖项。

主控为 TI **MSPM0G3507**，采用裸机架构：定时器中断建立统一控制节拍，8 路灰度传感器循迹，
编码器反馈构成速度闭环，JY61P 陀螺仪提供航向角做差速修正。

## 控制方案

```
8 路灰度传感器 ──┐
                 ├─► 赛道状态判定 ─► 目标速度（5 档）
编码器（外部中断）─┴─► 增量式 PI 速度环（左右轮独立）──► PWM
JY61P 航向角 ───────► PD 航向环 ──► 差速修正左右轮目标速度
```

- **速度环**：左右轮各一个增量式 PI 控制器，直道与弯道分别整定两套 Kp/Ki 参数，按赛道状态切换
- **航向环**：JY61P 经 UART 上报航向角（0x55/0x53 帧，含校验和），PD 输出限幅 ±20 后作为差速补偿
- **节拍**：定时器 100 ms 中断统一采样编码器与航向角，主循环只做计算与输出
- **调试**：OLED 实时显示航向角、编码器计数、PWM 与当前 PI 参数，便于现场整定

## 硬件

| 模块 | 型号 / 说明 |
|---|---|
| 主控 | LP-MSPM0G3507（TI LaunchPad，Cortex-M0+） |
| 巡线 | 8 路灰度传感器阵列（L1–L4 / R1–R4） |
| 姿态 | JY61P 六轴陀螺仪，UART 输出航向角 |
| 驱动 | 双路减速电机 + 编码器，PWM 调速 |
| 显示 | OLED（软件 I2C） |

## 目录结构

```
├── empty.c                 # main：主循环调度
├── board.c/.h              # 板级初始化、SysTick 精确延时
├── ti_msp_dl_config.c/.h   # SysConfig 生成的外设配置
├── empty.syscfg            # SysConfig 图形化配置源文件
├── Hardware/
│   ├── Geared_Motor.c/.h   # 电机 PWM、编码器中断、双闭环控制
│   ├── Uart.c/.h           # JY61P 帧解析（帧头 + 校验和状态机）
│   ├── oled.c/.h           # OLED 驱动
│   ├── Key.c/.h            # 按键中断
│   ├── SG90.c/.h           # 舵机
│   ├── bsp_mpu6050.c/.h    # MPU6050 驱动（基于立创开源例程修改）
│   └── eMPL/               # InvenSense DMP 官方库
├── keil/                   # Keil MDK 工程
└── ti/                     # TI MSPM0 SDK（DriverLib）
```

## 编译

1. 安装 [TI MSPM0 SDK](https://www.ti.com/tool/MSPM0-SDK) 与 SysConfig
2. 用 Keil MDK 打开 `keil/empty_LP_MSPM0G3507_nortos_keil.uvprojx`
3. 如路径变化，在 Keil 中重新指定 SDK 的 include 路径与 `.sct` 分散加载文件

## 已知问题 / 改进方向

- `Incremental_PI_L/R` 的输出限幅下界写成了 `199`（应为 `0`），超调时会输出满占空比，待修正
- `Uart.c` 的接收状态机在遇到错帧时不会复位帧计数，建议增加帧超时或帧头重同步
- `Geared_Motor_Proc()` 中 8 路判定使用十余条独立 `if`，同一周期内可能被多次覆写目标速度，
  建议改为互斥分支或按偏差优先级取值

## 说明

MPU6050 驱动（`Hardware/bsp_mpu6050.c`、`Hardware/eMPL/`）分别来自立创开发板开源例程与
InvenSense 官方 DMP 库，已保留原始版权声明；`ti/` 为 TI MSPM0 SDK。其余应用层代码为本项目编写。
