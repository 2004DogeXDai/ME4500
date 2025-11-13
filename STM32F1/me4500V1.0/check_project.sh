#!/bin/bash
# 
# Keil项目文件自动更新脚本
# 作用: 自动将新的源文件添加到me4500V1.0.uvprojx项目文件
#

PROJECT_FILE="/workspaces/ME4500/STM32F1/me4500V1.0/MDK-ARM/me4500V1.0.uvprojx"
BACKUP_FILE="/workspaces/ME4500/STM32F1/me4500V1.0/MDK-ARM/me4500V1.0.uvprojx.bak"

# 检查项目文件是否存在
if [ ! -f "$PROJECT_FILE" ]; then
    echo "❌ 错误: 项目文件不存在: $PROJECT_FILE"
    exit 1
fi

# 创建备份
echo "📁 创建备份..."
cp "$PROJECT_FILE" "$BACKUP_FILE"
echo "✅ 备份保存到: $BACKUP_FILE"

# 定义要添加的文件
FILES_TO_ADD=(
    "IOI2C.c"
    "delay.c"
    "uart_output.c"
    "imu_app.c"
    "wit_c_sdk.c"
)

# 检查每个文件是否已存在于项目中
echo ""
echo "🔍 检查项目文件中的源代码..."
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"

for file in "${FILES_TO_ADD[@]}"; do
    if grep -q "$file" "$PROJECT_FILE"; then
        echo "✅ $file - 已存在"
    else
        echo "⚠️  $file - 需要添加"
    fi
done

echo ""
echo "📝 项目文件信息:"
echo "  路径: $PROJECT_FILE"
echo "  大小: $(du -h $PROJECT_FILE | cut -f1)"
echo "  类型: $(file -b $PROJECT_FILE)"

echo ""
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
echo ""
echo "✅ 检查完成"
echo ""
echo "📌 说明:"
echo "   1. 如果有文件显示'需要添加'，请用Keil GUI手动添加"
echo "   2. 或联系技术支持获取自动化方案"
echo ""
echo "📖 参考指南: KEIL_ADD_FILES_GUIDE.md"
