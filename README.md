# STM32F401 多外设示例系统

> 一个基于 **STM32F401RE（NUCLEO-F401RE）** 的开源嵌入式示例工程，覆盖 LCD 显示、温湿度实时检测、有源蜂鸣器报警、GPIO 与 FreeRTOS，强调**工程规范 + 真实硬件调试经验**。

---

## 📌 项目亮点

- ✅ HAL + FreeRTOS（CMSIS-RTOS V1）
- ✅ LCD1602（4 位模式，非 I2C）
- ✅ **DHT11 温湿度传感器采集示例**
- ✅ 有源蜂鸣器控制示例
- ✅ 清晰的 GPIO 分配与驱动分层
- ✅ 包含真实工程踩坑与解决方案

---

## 📂 项目主要目录结构

```
Core/
├─ Inc/
│  ├─ lcd1602.h
│  ├─ dht11.h
│  └─ main.h
├─ Src/
│  ├─ lcd1602.c
│  ├─ dht11.c
│  ├─ main.c
│  └─ freertos.c
```

---

## 🔧 系统功能

- LCD1602 两行字符显示
- **DHT11 温湿度数据采集（单总线协议）**
- 温湿度数据显示（LCD）
- 蜂鸣器提示音（GPIO 控制）
- 板载 LED（PA5）示例
- FreeRTOS 任务运行示例

---

## 🧱 硬件平台

### 主控 MCU

- **MCU**：STM32F401RE
- **开发板**：NUCLEO-F401RE
- **内核**：ARM Cortex‑M4 @84MHz
- **GPIO 电压**：3.3V

---

## 📦 物料清单（BOM）

| 器件 | 型号 / 参数 | 说明 |
|---|---|---|
| STM32 开发板 | NUCLEO-F401RE | 主控 |
| LCD 显示屏 | LCD1602A | 5V，4 位并口 |
| 温湿度传感器 | **DHT11** | 单总线数字温湿度传感器 |
| 蜂鸣器 | TMB12A05 | 5V 有源蜂鸣器 |
| 电阻 | 1kΩ | GPIO 限流 / VO 分压 |
| 电阻 | 10kΩ | LCD VO 分压 / DHT11 上拉 |
| 电阻 | 150~220Ω | LCD 背光限流 |
| 面包板 | 标准 | 原型验证 |
| 杜邦线 | 公-公 | 连接 |

---|---|---|
| STM32 开发板 | NUCLEO-F401RE | 主控 |
| LCD 显示屏 | LCD1602A | 5V，4 位并口 |
| 蜂鸣器 | TMB12A05 | 5V 有源蜂鸣器 |
| 电阻 | 1kΩ | GPIO 限流 / VO 分压 |
| 电阻 | 10kΩ | LCD VO 分压 |
| 电阻 | 150~220Ω | LCD 背光限流 |
| 面包板 | 标准 | 原型验证 |
| 杜邦线 | 公-公 | 连接 |

---

## 🔌 硬件连接说明
![MCU引脚使用图](引脚使用图.png)
### LCD1602（4 位模式）

| LCD 引脚 | 功能 | STM32 引脚 |
|---|---|---|
| VSS | GND | GND |
| VDD | 5V | 5V |
| VO | 对比度 | 10k + 1k 分压 |
| RS | 控制 | PA8 |
| RW | 读写 | GND |
| E | 使能 | PA9 |
| D4 | 数据 | PA10 |
| D5 | 数据 | PA11 |
| D6 | 数据 | PA12 |
| D7 | 数据 | PA13 |
| BLA | 背光+ | 5V + 150~220Ω |
| BLK | 背光- | GND |

---

### 有源蜂鸣器

```
PA4 ── 1kΩ ── 蜂鸣器 +
GND ────────── 蜂鸣器 -
```

> ⚠️ 说明：该方式适合学习与调试，正式产品建议使用三极管或 MOSFET 驱动。

---

### DHT11 温湿度传感器

| DHT11 引脚 | 功能 | STM32 引脚 | 说明 |
|---|---|---|---|
| VCC | 电源 | 3.3V | DHT11 支持 3.3V |
| DATA | 数据 | PA7 | 单总线数据 |
| GND | 地 | GND | 公共地 |

- DATA 引脚需 **10kΩ 上拉到 3.3V**
- 通信使用软件时序（非硬件外设）

---

### 板载 LED

| LED | MCU 引脚 |
|---|---|
| LD2 | PA5 |

---

## 🧠 设计说明（Design Notes）

### 为什么 LCD 使用 4 位模式？

- 节省 GPIO 引脚
- 时序更简单、稳定
- 更符合实际工程资源受限场景

---

### 为什么 GPIO 不直接“工程化”驱动蜂鸣器？

- GPIO 不是电源引脚
- 蜂鸣器属于感性负载
- 工程设计应使用三极管 / MOSFET

本项目保留 GPIO 直连示例，仅用于示例说明。

---

### 为什么强调 GND 统一？

> 面包板左右电源轨可能**默认不连通**。

不统一 GND 会导致：
- LCD 显示模糊 / 闪烁
- DHT11 读数异常或超时
- 类似“软件 Bug”的异常现象

这是实际调试中极易踩到的坑，已在项目中明确说明。

---

## 🛠️ 开发环境

- **IDE**：STM32CubeIDE
- **配置工具**：STM32CubeMX
- **调试器**：ST-Link（板载）
- **固件库**：STM32 HAL
- **RTOS**：FreeRTOS（CMSIS-RTOS V1）

---

## ⚙️ GPIO 使用与配置

| 引脚 | 功能 | 配置 |
|---|---|---|
| PA4 | 蜂鸣器 | Output Push-Pull |
| PA5 | LED | Output Push-Pull |
| PA7 | DHT11_DATA | Input / Output（动态切换） |
| PA8 | LCD_RS | Output Push-Pull |
| PA9 | LCD_E | Output Push-Pull |
| PA10 | LCD_D4 | Output Push-Pull |
| PA11 | LCD_D5 | Output Push-Pull |
| PA12 | LCD_D6 | Output Push-Pull |
| PA13 | LCD_D7 | Output Push-Pull |

- Pull：No Pull（DHT11 依赖外部 10k 上拉）
- Speed：Low / Medium

---|---|---|
| PA4 | 蜂鸣器 | Output Push‑Pull |
| PA5 | LED | Output Push‑Pull |
| PA8 | LCD_RS | Output Push‑Pull |
| PA9 | LCD_E | Output Push‑Pull |
| PA10 | LCD_D4 | Output Push‑Pull |
| PA11 | LCD_D5 | Output Push‑Pull |
| PA12 | LCD_D6 | Output Push‑Pull |
| PA13 | LCD_D7 | Output Push‑Pull |

- Pull：No Pull
- Speed：Low / Medium

---

## ▶️ 使用方法

1. 按接线表完成硬件连接（确保公共 GND）
2. 使用 STM32CubeIDE 打开工程
3. 编译并下载到 NUCLEO-F401RE
4. 上电后 LCD 显示信息，蜂鸣器与 LED 按逻辑工作

---

## ⚠️ 已知注意事项

- LCD VO 必须稳定在 ~0.3–0.5V
- 背光必须串联限流电阻
- 面包板电源轨需手动连通
- GPIO 不建议长期直连感性负载

---

## 📜 License

建议使用：

- **MIT License**（推荐，宽松、适合教学与复用）

---






