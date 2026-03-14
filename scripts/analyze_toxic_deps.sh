#!/bin/bash
# analyze_toxic_deps.sh - 分析 Toxic 模块依赖关系
# 用法：./analyze_toxic_deps.sh [输出格式：txt|dot|md]

set -e

TOXIC_SRC="/home/user/sync_codes/toxic-gtk/toxic/src"
OUTPUT_FORMAT="${1:-md}"
OUTPUT_FILE="/tmp/toxic_dependencies.${OUTPUT_FORMAT}"

echo "正在分析 Toxic 模块依赖..."
echo "源目录：$TOXIC_SRC"
echo "输出格式：$OUTPUT_FORMAT"
echo ""

# 获取所有 .c 文件
cd "$TOXIC_SRC"
C_FILES=$(ls *.c 2>/dev/null | grep -v "^main\.c$" | grep -v "^prompt\.c$" || true)

if [ -z "$C_FILES" ]; then
    echo "错误：未找到 .c 文件"
    exit 1
fi

# 创建临时文件存储依赖关系
DEPS_FILE=$(mktemp)

# 分析每个文件的依赖
for file in $C_FILES; do
    module_name="${file%.c}"
    
    # 提取本地头文件依赖（排除系统头文件）
    deps=$(grep -h '^#include "' "$file" 2>/dev/null | \
           sed 's/#include "\([^"]*\)"/\1/' | \
           sed 's/\.h$//' | \
           sort -u | \
           tr '\n' ' ' || echo "")
    
    if [ -n "$deps" ]; then
        echo "$module_name:$deps" >> "$DEPS_FILE"
    fi
done

# 根据输出格式生成报告
case "$OUTPUT_FORMAT" in
    txt)
        echo "=== Toxic 模块依赖关系 ===" > "$OUTPUT_FILE"
        echo "" >> "$OUTPUT_FILE"
        while IFS=: read -r module deps; do
            echo "$module.c 依赖：$deps" >> "$OUTPUT_FILE"
        done < "$DEPS_FILE"
        ;;
    
    dot)
        # 生成 Graphviz DOT 格式
        echo "digraph ToxicDependencies {" > "$OUTPUT_FILE"
        echo "  rankdir=LR;" >> "$OUTPUT_FILE"
        echo "  node [shape=box];" >> "$OUTPUT_FILE"
        echo "" >> "$OUTPUT_FILE"
        
        while IFS=: read -r module deps; do
            for dep in $deps; do
                echo "  \"$module\" -> \"$dep\";" >> "$OUTPUT_FILE"
            done
        done < "$DEPS_FILE"
        
        echo "}" >> "$OUTPUT_FILE"
        ;;
    
    md)
        # 生成 Markdown 格式
        cat > "$OUTPUT_FILE" << EOF
# Toxic 模块依赖关系图

生成时间：$(date)
源目录：$TOXIC_SRC

## 依赖关系表

| 模块 | 依赖的头文件 |
|------|-------------|
EOF
        
        while IFS=: read -r module deps; do
            echo "| ${module}.c | $deps |" >> "$OUTPUT_FILE"
        done < "$DEPS_FILE"
        
        cat >> "$OUTPUT_FILE" << 'EOF'

## 使用说明

### 查看文本格式
```bash
./analyze_toxic_deps.sh txt
cat /tmp/toxic_dependencies.txt
```

### 查看 Graphviz 图形
```bash
./analyze_toxic_deps.sh dot
dot -Tpng /tmp/toxic_dependencies.dot -o toxic_deps.png
xdg-open toxic_deps.png
```

### 查看 Markdown 格式
```bash
./analyze_toxic_deps.sh md
cat /tmp/toxic_dependencies.md
```
EOF
        ;;
esac

# 清理
rm -f "$DEPS_FILE"

echo "✓ 分析完成！"
echo "输出文件：$OUTPUT_FILE"
echo ""

# 显示统计信息
total_modules=$(wc -l < "$OUTPUT_FILE" | grep -o '[0-9]*' || echo "0")
echo "共分析 $total_modules 个模块"
