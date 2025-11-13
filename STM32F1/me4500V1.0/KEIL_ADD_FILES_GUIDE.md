# Keil MDK项目文件添加指南

## 🎯 快速步骤

### 方法1: 通过Keil GUI (推荐)

1. **打开项目**
   ```
   文件路径: MDK-ARM/me4500V1.0.uvprojx
   ```

2. **在Project窗口中右键单击"Core"组（或创建新组）**
   ![操作步骤]
   - 右键 → "Add Group"（如果需要）
   - 或直接在现有"Core"组上操作

3. **添加源文件(.c)**
   - 右键单击"Core" → "Add Files to Group..."
   - 选择以下文件：
     ```
     Core/Src/IOI2C.c
     Core/Src/delay.c
     Core/Src/uart_output.c
     Core/Src/imu_app.c
     Core/Src/wit_c_sdk.c
     ```
   - 点击"Add" → "Close"

4. **验证Include Path**
   - Project → Options for target 'me4500V1.0'
   - C/C++ 标签
   - Include Paths应包含：
     ```
     .\Core\Inc
     .\Drivers\CMSIS\Include
     .\Drivers\CMSIS\Device\ST\STM32F1xx\Include
     .\Drivers\STM32F1xx_HAL_Driver\Inc
     ```

5. **编译验证**
   ```
   Ctrl+Shift+B (Rebuild All)
   ```
   期望结果: 0 errors

---

### 方法2: 手动编辑项目文件

如果Keil中的GUI操作有问题，可以手动编辑`.uvprojx`文件：

1. **关闭Keil**

2. **编辑项目文件**
   ```
   编辑: MDK-ARM/me4500V1.0.uvprojx
   使用文本编辑器打开
   ```

3. **找到`<FileGroup>`部分**
   搜索：`<FileGroup>`

4. **在现有文件列表中添加**
   ```xml
   <File>
     <FileName>IOI2C.c</FileName>
     <FileType>1</FileType>
     <FilePath>.\Core\Src\IOI2C.c</FilePath>
   </File>
   <File>
     <FileName>delay.c</FileName>
     <FileType>1</FileType>
     <FilePath>.\Core\Src\delay.c</FilePath>
   </File>
   <File>
     <FileName>uart_output.c</FileName>
     <FileType>1</FileType>
     <FilePath>.\Core\Src\uart_output.c</FilePath>
   </File>
   <File>
     <FileName>imu_app.c</FileName>
     <FileType>1</FileType>
     <FilePath>.\Core\Src\imu_app.c</FilePath>
   </File>
   <File>
     <FileName>wit_c_sdk.c</FileName>
     <FileType>1</FileType>
     <FilePath>.\Core\Src\wit_c_sdk.c</FilePath>
   </File>
   ```

5. **保存并重新打开Keil**

---

## ✅ 验证清单

添加文件后，确保以下步骤完成：

- [ ] 所有5个.c文件都显示在Project窗口中
- [ ] 文件路径正确（相对路径）
- [ ] Include Paths包含Core/Inc
- [ ] 编译无错误（warnings可接受）
- [ ] 二进制大小 < 64KB

---

## 🔍 调试编译问题

### 问题: "undefined reference to XXX"
**解决方案:**
1. 确认所有.c文件都已添加到项目
2. Project → Rebuild All
3. 查看Build Output了解缺少的符号

### 问题: "missing include file"
**解决方案:**
1. Project → Options for target
2. C/C++标签 → Include Paths
3. 确保包含所有必要的路径：
   - .\Core\Inc
   - .\Drivers\...

### 问题: 编译大小超过限制
**解决方案:**
- STM32F103C8只有64K Flash
- 检查Optimization设置：-O2为最佳平衡

---

## 📋 项目结构确认

编译前，Core目录应该包含：

```
Core/
├── Inc/
│   ├── main.h
│   ├── ...
│   ├── IOI2C.h              ← 新增
│   ├── delay.h              ← 修改
│   ├── uart_output.h        ← 新增
│   ├── imu_app.h            ← 新增
│   ├── wit_c_sdk.h          ← 新增
│   └── REG.h                ← 新增
│
└── Src/
    ├── main.c               ← 修改
    ├── ...
    ├── IOI2C.c              ← 新增
    ├── delay.c              ← 修改
    ├── uart_output.c        ← 新增
    ├── imu_app.c            ← 新增
    └── wit_c_sdk.c          ← 新增
```

---

## 🚀 完整的编译-烧录流程

```
1. 打开Keil
   ↓
2. File → Open Project
   ↓
3. 选择: MDK-ARM/me4500V1.0.uvprojx
   ↓
4. 添加5个.c文件到项目
   ↓
5. Project → Options → C/C++
   ↓
6. 验证Include Paths
   ↓
7. Ctrl+Shift+B (Rebuild All)
   ↓
   编译检查: ✓ 0 errors
   ↓
8. 连接ST-Link下载器
   ↓
9. Ctrl+D (Download)
   ↓
   下载检查: ✓ "Downloaded successfully"
   ↓
10. 打开串口监视器 (115200波特率)
    ↓
    验证: ✓ 看到IMU启动消息
```

---

## 💡 常见问题

**Q: 为什么项目文件这么大(19KB)?**
A: 因为它包含了所有的Keil配置、调试器设置、编译选项等信息

**Q: 可以用旧版本的Keil打开吗?**
A: 可以，.uvprojx格式被广泛支持，但建议使用Keil v5.xx或更新版本

**Q: 需要添加头文件吗?**
A: 不需要，.h文件只需在Include Paths中指定目录，Keil会自动搜索

**Q: 如果编译失败怎么办?**
A: 查看Build Output窗口中的错误消息，通常是：
   1. 文件路径错误
   2. Include Paths配置不对
   3. 某个.c文件忘记添加

---

## 📍 项目文件路径

**项目文件完整路径:**
```
/workspaces/ME4500/STM32F1/me4500V1.0/MDK-ARM/me4500V1.0.uvprojx
```

**源文件位置:**
```
/workspaces/ME4500/STM32F1/me4500V1.0/Core/Src/
```

**头文件位置:**
```
/workspaces/ME4500/STM32F1/me4500V1.0/Core/Inc/
```

---

## ✨ 提示

- 如果是第一次添加这么多文件，建议一步步操作，每次添加后Build验证
- 保存项目：File → Save All（Ctrl+S）
- 定期备份：复制整个me4500V1.0文件夹到其他位置

---

**下一步:** 
按照上述步骤添加文件后，执行 `Ctrl+Shift+B` 进行完整编译。如有错误，参考常见问题部分。
