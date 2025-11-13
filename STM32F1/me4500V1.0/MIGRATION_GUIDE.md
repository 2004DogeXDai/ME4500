# ME4500 IMU功能迁移完成指南

## 项目概述
已完成将STM32Core_SDK_IIC项目中的IMU I2C读取和UART输出功能成功迁移到me4500V1.0项目中。

## 迁移内容

### 1. wit_c_sdk库文件（无更改）
- `Core/Inc/wit_c_sdk.h` - wit_c_sdk头文件
- `Core/Inc/REG.h` - 寄存器定义
- `Core/Src/wit_c_sdk.c` - wit_c_sdk实现

### 2. 新创建的I2C驱动层
- `Core/Inc/IOI2C.h` / `Core/Src/IOI2C.c`
  - 基于HAL库I2C2接口的I2C读写实现
  - 使用引脚：PB10(SCL), PB11(SDA)
  - 调用HAL_I2C_Master_Transmit/Receive

### 3. 延时模块
- `Core/Inc/delay.h` / `Core/Src/delay.c`
  - 基于HAL库SysTick的延时实现
  - 函数：delay_ms(), delay_us(), GetTickCount()

### 4. UART输出模块
- `Core/Inc/uart_output.h` / `Core/Src/uart_output.c`
  - printf重定向到USART1（PA9/PA10, 115200波特率）
  - 函数：uart_putchar(), uart_send_buffer(), uart_send_imu_data()

### 5. IMU应用层
- `Core/Inc/imu_app.h` / `Core/Src/imu_app.c`
  - 集成wit_c_sdk的IMU传感器应用
  - 数据结构：IMU_DataTypeDef (加速度、角速度、欧拉角、磁场)
  - 核心函数：imu_app_init(), imu_read_data(), imu_get_data()

### 6. 主程序更新
- `Core/Src/main.c`
  - 新增imu_app初始化和数据读取循环
  - 启用printf输出
  - 实时输出IMU数据

## 硬件连接

### I2C连接（JY901S IMU传感器）
```
STM32F103  <------>  JY901S
PB10(SCL)  <------>  SCL
PB11(SDA)  <------>  SDA
GND        <------>  GND
VCC        <------>  VCC
```

### UART连接（调试/输出）
```
STM32F103  <------>  USB-TTL串口
PA9(TX)    <------>  RX
PA10(RX)   <------>  TX
GND        <------>  GND
```

### PWM控制（用于后续电机控制）
- TIM1: PB13 (PWM3)
- TIM2: PB3, PB10
- TIM3: PB4, PB5
- 已在main.c中初始化，可在数据处理后调用HAL_TIM_PWM_Start()

## 编译和烧录

### 使用Keil MDK编译
1. 打开 `MDK-ARM/me4500V1.0.uvprojx`
2. 确保项目设置中包含所有.c和.h文件
3. Build -> Rebuild All
4. Flash -> Download

### 关键配置检查
- ✓ I2C2已启用（100kHz）
- ✓ USART1已启用（115200波特率）
- ✓ SysTick中断已启用（1ms）
- ✓ GPIO已配置

## API使用示例

```c
/* 初始化 */
imu_app_init();

/* 读取数据 */
if(imu_read_data() == 0) {
    IMU_DataTypeDef *data = imu_get_data();
    printf("Roll: %.2f, Pitch: %.2f, Yaw: %.2f\r\n",
           data->angle[0], data->angle[1], data->angle[2]);
}

/* 设置输出速率 */
imu_set_output_rate(RRATE_100HZ);

/* 加速度计校准 */
imu_start_acc_calibration();
HAL_Delay(5000);
imu_stop_acc_calibration();

/* 去初始化 */
imu_app_deinit();
```

## 数据输出格式

通过UART1以115200波特率输出：
```
[ACC] X:0.12 g, Y:0.08 g, Z:9.80 g
[GYRO] X:1.23 °/s, Y:-0.45 °/s, Z:0.67 °/s
[ANGLE] Roll:2.34°, Pitch:-1.23°, Yaw:45.67°
[MAG] X:125, Y:234, Z:-156
```

## 后续PWM控制开发

基于获取的欧拉角数据，可实现姿态控制：

```c
/* 获取欧拉角 */
float roll = imu_data->angle[0];
float pitch = imu_data->angle[1];
float yaw = imu_data->angle[2];

/* 计算PWM占空比 */
uint16_t pwm_value = 50 + (int16_t)(roll * 10);  // 示例

/* 设置PWM */
__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, pwm_value);
```

## 文件列表

新增/修改的文件：
```
Core/Inc/
  ├── IOI2C.h                    (新增)
  ├── delay.h                    (修改)
  ├── uart_output.h              (新增)
  ├── imu_app.h                  (新增)
  ├── wit_c_sdk.h                (新增)
  ├── REG.h                       (新增)

Core/Src/
  ├── IOI2C.c                    (新增)
  ├── delay.c                    (修改)
  ├── uart_output.c              (新增)
  ├── imu_app.c                  (新增)
  ├── wit_c_sdk.c                (新增)
  ├── main.c                     (修改)
```

## 常见问题

### Q: 编译提示找不到头文件
A: 确保Keil项目中的Include Path包含Core/Inc目录

### Q: UART没有输出
A: 检查PA9/PA10连接，确保USB-TTL的RX/TX接对

### Q: I2C通信失败
A: 1. 检查PB10/PB11连接和上拉电阻
   2. 检查传感器I2C地址（默认0x50）
   3. 使用I2C扫描确认地址

### Q: 传感器地址不对
A: 在imu_app.c中的imu_app_init()函数中修改：
   ```c
   WitInit(WIT_PROTOCOL_I2C, 0x50);  // 改为你的地址
   ```

## 注意事项

1. **无桥接方案**：所有库函数直接从STM32Core_SDK_IIC复制，未使用任何符号链接或文件引用
2. **HAL库集成**：I2C和UART均基于STM32 HAL库实现，与Keil自动生成的代码兼容
3. **SysTick中断**：delay.c中的SysTick_Handler覆盖了默认实现
4. **printf重定向**：uart_output.c中的fputc()和_write()支持标准printf

## 测试步骤

1. 编译烧录代码
2. 打开串口监视器（115200波特率）
3. 复位单片机
4. 观察是否输出"IMU system ready"
5. 确认能看到IMU数据输出
6. 尝试晃动传感器，观察欧拉角变化

## 许可证
原wit_c_sdk库来自WIT-Motion，遵守其原有许可协议。
