# MDK项目配置指南

## 如何在Keil MDK中添加新文件到项目

### 方法1: 通过Project菜单（推荐）

1. 打开`MDK-ARM/me4500V1.0.uvprojx`项目
2. 在Project窗口中，展开项目树
3. 找到"Core"组（如果没有则创建）
4. **为Core创建两个子组**：
   - 子组1: 命名为"Inc" (用于.h文件)
   - 子组2: 命名为"Src" (用于.c文件)

### 步骤1: 添加Inc组中的头文件

在MDK中右键单击"Core/Inc"子组，选择"Add Files to Group"：

添加以下文件到项目：
```
Core/Inc/IOI2C.h
Core/Inc/delay.h
Core/Inc/uart_output.h
Core/Inc/imu_app.h
Core/Inc/wit_c_sdk.h
Core/Inc/REG.h
```

### 步骤2: 添加Src组中的源文件

在MDK中右键单击"Core/Src"子组，选择"Add Files to Group"：

添加以下文件到项目：
```
Core/Src/IOI2C.c
Core/Src/delay.c
Core/Src/uart_output.c
Core/Src/imu_app.c
Core/Src/wit_c_sdk.c
Core/Src/main.c (已存在，确认已更新)
```

### 步骤3: 验证Include Path

1. 打开Project → Options for target 'me4500V1.0'
2. 切换到"C/C++"标签
3. 在"Include Paths"中确保包含：
   ```
   .\Core\Inc
   .\Drivers\CMSIS\Include
   .\Drivers\CMSIS\Device\ST\STM32F1xx\Include
   .\Drivers\STM32F1xx_HAL_Driver\Inc
   ```

### 步骤4: 其他关键设置

**Optimization标签**:
- Optimization Level: 建议 -O2 (balance)
- 或使用 -O3 (fastest)

**Misc Controls标签**:
- 添加任何特定编译器标志（通常不需要）

**Linker标签**:
- 确保Linker Script正确指向STM32F103C8的链接脚本

## 编译配置

### 工具链设置

确保使用的是ARM Compiler (ARMCC):
```
Compiler: ARM Compiler v5 或 v6
Target Device: STM32F103C8Tx
```

### 调试器配置

1. Debug标签中选择：
   ```
   Use: ST-Link Debugger
   ```

2. Settings → Port: 选择合适的下载器（ST-Link v2等）

## 编译步骤

### 首次编译

```
1. Project → Clean (清除旧的build文件)
2. Project → Rebuild All (完整重编)
   - 应显示: 
     Target: 'me4500V1.0'
     *** 编译开始 ***
     Compiling IOI2C.c ...
     Compiling delay.c ...
     Compiling uart_output.c ...
     Compiling imu_app.c ...
     Compiling wit_c_sdk.c ...
     ...
     *** 编译完成 ***
```

### 错误处理

**如果出现"undefined reference"错误**:
1. 检查是否所有.c文件都已添加到项目
2. Project → Options → Linker标签
3. 确保Object Files中包含所有编译的.obj文件

**如果出现"missing include file"错误**:
1. 检查Include Paths是否正确
2. 确保路径使用正确的分隔符（.\ for relative)
3. Project → Rebuild All

## 烧录和调试

### 烧录新代码

1. 编译成功后，点击"Download"按钮或按Ctrl+D
2. 如果看到"Downloaded successfully"消息，表示烧录完成
3. 设备将自动复位并运行新代码

### 串口调试

1. 打开串口监视器（波特率115200）
2. 打开Power、重启设备
3. 应该看到启动消息

**推荐使用的工具**:
- PuTTY (免费)
- Realterm
- Tera Term
- VS Code插件 (Serial Monitor)

### 设置断点调试

1. 在main.c中想要调试的位置左键点击行号旁边
2. 点击"Start/Stop Debug Session"或按Ctrl+Alt+D
3. 使用F10单步、F5继续执行

## 项目文件结构（编译后）

```
me4500V1.0 (项目名)
├── Objects/
│   ├── me4500V1.0.axf (可执行文件)
│   └── *.o (目标文件)
├── Listings/
│   └── *.lst (汇编列表)
├── Core/
│   ├── Inc/ (头文件)
│   └── Src/ (源文件)
└── MDK-ARM/
    └── me4500V1.0.uvprojx
```

## 常见MDK问题

### 问题1: "elf2hex error"
**解决**: Project → Options → Output标签
- 取消勾选 "Create HEX Image"（除非需要）

### 问题2: 编译速度很慢
**解决**: 
- 关闭不必要的优化 (Optimization: -O0)
- 减少warning级别

### 问题3: "Cannot download"
**解决**:
- 检查下载器连接和驱动
- 确认目标设备已连接和上电
- Debug → Settings → Port选择正确

### 问题4: 代码大小超过Flash
**解决**:
- STM32F103C8只有64K Flash
- 优化代码或升级到更大Flash的器件
- 查看Target → Device信息

## 快速命令参考

| 快捷键 | 功能 |
|--------|------|
| Ctrl+Shift+B | Rebuild All |
| Ctrl+D | Download/烧录 |
| Ctrl+Alt+D | Start Debug |
| F10 | 单步执行 |
| F5 | 继续执行 |
| Ctrl+K | 编译当前文件 |

## 项目备份

### 保存项目备份
```
1. 项目编译成功后
2. 将整个me4500V1.0文件夹复制到其他位置
3. 特别重要的文件：
   - me4500V1.0.uvprojx (项目配置)
   - Core/Src/ (所有源代码)
   - Core/Inc/ (所有头文件)
```

### 版本控制建议
```
推荐使用Git或SVN管理项目：
- 忽略: Objects/, Listings/, DebugConfig/
- 跟踪: Core/, Drivers/, MDK-ARM/*.uvprojx
```

## 技术支持资源

- STM32F1 HAL User Manual
- Keil μVision 帮助文件 (F1)
- WIT-Motion wit_c_sdk文档
- STMicroelectronics官方论坛

---

**最后检查清单** ✓

- [ ] 所有.c和.h文件已添加到项目
- [ ] Include Path正确配置
- [ ] 目标器件为STM32F103C8
- [ ] 编译优化级别设置（推荐-O2）
- [ ] 下载器已连接并识别
- [ ] 编译无错误（仅警告可接受）
- [ ] 烧录成功
- [ ] 串口监视器显示IMU初始化消息

若所有项都✓，则可以开始IMU数据获取和PWM控制开发！
