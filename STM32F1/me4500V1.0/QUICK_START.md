# 🚀 快速开始 - 5分钟指南

## 📍 项目文件位置确认

✅ **项目文件已找到！**

```
/workspaces/ME4500/STM32F1/me4500V1.0/MDK-ARM/me4500V1.0.uvprojx
```

文件大小: 20KB (XML格式)

---

## ⚡ 3个步骤完成迁移

### 步骤1️⃣: 打开Keil项目

1. 打开Keil MDK v5
2. `File` → `Open Project`
3. 选择文件：
   ```
   me4500V1.0/MDK-ARM/me4500V1.0.uvprojx
   ```

### 步骤2️⃣: 添加源文件到项目

在Project窗口中：

1. 找到 **"Core"** 组（或"Src"组）
2. **右键单击** → `Add Files to Group...`
3. 浏览到 `Core/Src` 目录
4. **Ctrl+单击** 选择这5个文件：
   - ✅ `IOI2C.c`
   - ✅ `delay.c`
   - ✅ `uart_output.c`
   - ✅ `imu_app.c`
   - ✅ `wit_c_sdk.c`
5. 点击 `Add` → `Close`

### 步骤3️⃣: 编译和烧录

```
按 Ctrl+Shift+B          编译 (Rebuild All)
    ↓
检查: 0 errors
    ↓
按 Ctrl+D                烧录 (Download)
    ↓
检查: "Downloaded successfully"
    ↓
打开串口监视器 (115200)    查看输出
```

---

## ✅ 编译后应该看到的输出

串口监视器中 (115200波特率):

```
================== ME4500 IMU System ====================
System initialized successfully!
IMU App: Initializing...
IMU App: Scanning sensor address...
IMU App: Sensor found at address 0x50
IMU App: Initialization successful
IMU system ready, waiting for data...
========================================================

[ACC] X:0.12 g, Y:0.08 g, Z:9.81 g
[GYRO] X:1.23 °/s, Y:-0.45 °/s, Z:0.67 °/s
[ANGLE] Roll:2.34°, Pitch:-1.23°, Yaw:45.67°
```

---

## 🔗 文件对应表

| 文件 | 位置 | 功能 |
|------|------|------|
| IOI2C.c | Core/Src | I2C驱动 (HAL库) |
| delay.c | Core/Src | 延时模块 (SysTick) |
| uart_output.c | Core/Src | UART输出 + printf |
| imu_app.c | Core/Src | IMU应用层 |
| wit_c_sdk.c | Core/Src | 传感器协议库 |
| *(还有6个.h文件)* | Core/Inc | 已自动包含 |

---

## 🎯 关键要点

✨ **所有文件已创建完毕** → 无需手动编写代码

🔧 **仅需添加到项目** → 使用Keil GUI的"Add Files"功能

📦 **无外部依赖** → 只使用STM32 HAL库

🚀 **即插即用** → 添加后直接可编译

---

## ❓ 常见问题

### Q: 找不到.c文件?
**A:** 确认文件存在:
```
/workspaces/ME4500/STM32F1/me4500V1.0/Core/Src/
```
应该包含: IOI2C.c, delay.c, uart_output.c, imu_app.c, wit_c_sdk.c

### Q: 编译报"undefined reference"错误?
**A:** 确保5个.c文件都已添加到项目，然后:
- 清理: `Project` → `Clean`
- 重编: `Ctrl+Shift+B`

### Q: 编译报找不到头文件错误?
**A:** 检查Include Path:
- `Project` → `Options for target`
- `C/C++` 标签
- 确保包含 `.\Core\Inc`

### Q: 烧录失败?
**A:** 检查:
- [ ] ST-Link已连接
- [ ] 设备电源已打开
- [ ] USB驱动已安装
- [ ] 下载器选择正确: `Debug` → `Settings` → `ST-Link`

---

## 📚 详细文档

| 文档 | 内容 |
|------|------|
| KEIL_ADD_FILES_GUIDE.md | Keil详细操作步骤 |
| MIGRATION_GUIDE.md | 完整功能说明 |
| QUICK_REFERENCE.md | API参考和配置 |
| MDK_CONFIGURATION.md | 高级Keil配置 |

---

## 🎉 完成！

现在你可以：

✅ 编译项目  
✅ 烧录到STM32F103C8  
✅ 通过UART获取IMU数据  
✅ 基于欧拉角控制PWM  

**祝编码愉快！** 🚀

---

*需要帮助? 查看上方文档或KEIL_ADD_FILES_GUIDE.md*
