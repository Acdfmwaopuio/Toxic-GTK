#!/bin/bash
# analyze_ncurses_usage.sh - 分析哪些模块使用了 ncurses

set -e

TOXIC_SRC="/home/user/sync_codes/toxic-gtk/toxic/src"
OUTPUT_FILE="/tmp/ncurses_usage.md"

echo "正在分析 ncurses 使用情况..."
echo ""

cd "$TOXIC_SRC"

cat > "$OUTPUT_FILE" << 'EOF'
# Toxic ncurses 依赖分析

## 直接使用 ncurses 的模块

这些模块直接包含了 ncurses 头文件，**需要完全重写或排除**：

```c
EOF

# 查找直接使用 ncurses 的模块
for file in *.c; do
    if grep -q '#include <ncurses\|#include <panel\|#include <curses' "$file" 2>/dev/null; then
        echo "- **${file}**" >> "$OUTPUT_FILE"
    fi
done

cat >> "$OUTPUT_FILE" << 'EOF'
```

## 间接依赖 ncurses 的模块

这些模块通过依赖其他模块间接使用 ncurses：

EOF

# 分析间接依赖
echo "正在分析间接依赖..." >> "$OUTPUT_FILE"
echo "" >> "$OUTPUT_FILE"

# 创建模块分类
cat >> "$OUTPUT_FILE" << 'EOF'
## 模块分类

### ✅ 无 ncurses 依赖（可安全提取）

这些模块不包含任何 ncurses 调用：

EOF

for file in *.c; do
    if ! grep -q '#include <ncurses\|#include <panel\|#include <curses\|WINDOW\|wprintw\|wmove\|getch\|refresh\|endwin' "$file" 2>/dev/null; then
        # 检查是否依赖其他 UI 模块
        deps=$(grep -h '#include "' "$file" 2>/dev/null | grep -E 'windows|line_info|prompt|chat|input' || true)
        if [ -z "$deps" ]; then
            echo "- **${file}** ✅" >> "$OUTPUT_FILE"
        fi
    fi
done

cat >> "$OUTPUT_FILE" << 'EOF'

### ⚠️ 有 ncurses 依赖（需要重构）

这些模块包含 ncurses 调用或依赖 UI 模块：

EOF

for file in *.c; do
    if grep -q '#include <ncurses\|#include <panel\|#include <curses\|WINDOW\|wprintw\|wmove\|getch\|refresh\|endwin' "$file" 2>/dev/null; then
        echo "- **${file}** ❌" >> "$OUTPUT_FILE"
    fi
done

echo ""
echo "✓ 分析完成！"
echo "输出文件：$OUTPUT_FILE"
echo ""
cat "$OUTPUT_FILE"
