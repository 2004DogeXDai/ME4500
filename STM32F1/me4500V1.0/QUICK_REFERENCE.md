# ME4500 IMU迁移 - 快速参考

## 📁 新增文件列表

### 头文件 (Core/Inc/)
| 文件名 | 描述 | 关键函数 |
|--------|------|---------|
| `IOI2C.h` | I2C驱动层 | `IICreadBytes()`, `IICwriteBytes()` |
| `delay.h` | 延时模块 | `delay_ms()`, `delay_us()` |
| `uart_output.h` | UART输出 | `uart_send_imu_data()`, `printf()` |
| `imu_app.h` | IMU应用层 | `imu_app_init()`, `imu_read_data()` |
| `wit_c_sdk.h` | wit_c_sdk库 | `WitReadReg()`, `WitInit()` |
| `REG.h` | 寄存器定义 | 各种寄存器宏定义 |

### 源文件 (Core/Src/)
| 文件名 | 描述 |
|--------|------|
| `IOI2C.c` | I2C实现（基于HAL库I2C2） |
| `delay.c` | 延时实现（基于SysTick） |
| `uart_output.c` | UART实现（基于USART1） |
| `imu_app.c` | IMU应用实现 |
| `wit_c_sdk.c` | wit_c_sdk实现 |
| `main.c` | 主程序（已修改） |

## 🔧 关键配置

### I2C配置
- **接口**: I2C2
- **引脚**: PB10(SCL), PB11(SDA)
- **速率**: 100kHz
- **设备地址**: 0x50

### UART配置
- **接口**: USART1
- **引脚**: PA9(TX), PA10(RX)
- **波特率**: 115200
- **用途**: printf输出、调试

### 时钟配置
- **SysTick**: 1ms中断
- **系统时钟**: 72MHz (HSE 8MHz × 9)

## 📊 数据流图

```
JY901S (I2C) 
    ↓
IOI2C读写 (HAL I2C2)
    ↓
wit_c_sdk 协议解析
    ↓
imu_app_c 数据处理
    ↓
IMU_DataTypeDef 数据结构
    ↓
uart_output printf输出
    ↓
串口监视器显示
```

## 🚀 初始化流程

```c
HAL_Init() → 系统初始化
    ↓
MX_*_Init() → 外设初始化（GPIO/I2C/UART/TIM）
    ↓
uart_output_init() → UART准备就绪
    ↓
imu_app_init() → IMU初始化
    ├─→ delay_init()
    ├─→ IOI2C_Init()
    ├─→ WitInit()
    └─→ 自动扫描传感器地址
    ↓
main loop → imu_read_data() 循环读取
```

## 💻 编译前检查清单

- [ ] Keil项目已打开
- [ ] 确认所有6个新.c文件已添加到项目
- [ ] Include Path包含`Core/Inc`
- [ ] Optimization设置合理（推荐 -O2）
- [ ] 目标器件为STM32F103C8T6

## 📋 编译命令

```bash
# 在Keil中
Build -> Rebuild All (Ctrl+Shift+B)

# 烧录
Flash -> Download (Ctrl+D)
```

## 🔍 验证步骤

1. **编译**: 应无错误，仅警告可接受
2. **烧录**: 使用ST-Link或其他烧录器
3. **运行**: 打开串口监视器
4. **输出**: 应看到IMU初始化消息

```
================== ME4500 IMU System ====================
System initialized successfully!
IMU App: Initializing...
IMU App: Scanning sensor address...
IMU App: Sensor found at address 0x50
IMU App: Initialization successful
IMU system ready, waiting for data...
========================================================

[ACC] X:0.08 g, Y:0.05 g, Z:9.81 g
[GYRO] X:-0.12 °/s, Y:0.08 °/s, Z:0.05 °/s
[ANGLE] Roll:0.87°, Pitch:-0.34°, Yaw:2.45°
...
```

## 🎯 PWM控制集成（后续）

```c
/* 在main循环中添加 */
if(imu_read_data() == 0) {
    IMU_DataTypeDef *data = imu_get_data();
    
    /* 根据欧拉角计算PWM */
    uint16_t pwm = 50 + (uint16_t)(data->angle[0] * 10);
    
    /* 设置PWM占空比 */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, pwm);
}
```

## ⚠️ 常见错误及解决

| 错误 | 原因 | 解决方案 |
|------|------|---------|
| undefined reference to `IICreadBytes` | 未添加IOI2C.c | 将IOI2C.c添加到项目 |
| I2C communication error | 硬件连接问题 | 检查PB10/PB11上拉电阻 |
| No output on UART | PA9/PA10错配 | 检查串口连接顺序 |
| Sensor not found | 地址不匹配 | 修改imu_app.c中的0x50地址 |

## 🔗 技术文档

- **STM32F103C8**: ARM Cortex-M3, 64K RAM, 64K Flash
- **wit_c_sdk**: WIT-Motion IMU SDK
- **HAL库版本**: STM32F1xx标准库

## 📞 故障排查

### 串口无输出
1. 检查波特率设置：115200
2. 检查PA9(TX)连接
3. 在main.c中验证`uart_output_init()`调用

### I2C无响应
1. 使用示波器检查SCL/SDA信号
2. 验证传感器电源
3. 检查地址：0x50或0xA0

### 编译失败
1. 清除Build Output: Project -> Clean
2. 检查Include Path
3. 重新Build: Rebuild All

---
**迁移完成日期**: 2025-01-13
**项目路径**: `/workspaces/ME4500/STM32F1/me4500V1.0`
