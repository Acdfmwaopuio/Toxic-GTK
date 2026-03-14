#!/bin/bash
# Toxic UI 状态机演示程序构建脚本

set -e  # 出错时退出

echo "=== Toxic UI 状态机演示程序构建脚本 ==="
echo ""

# 检查GTK开发库
echo "检查依赖项..."
if ! pkg-config --exists gtk+-3.0; then
    echo "错误: GTK+3.0 开发库未安装。"
    echo "请安装依赖："
    echo "  Ubuntu/Debian: sudo apt-get install libgtk-3-dev"
    echo "  Fedora/RHEL:   sudo dnf install gtk3-devel"
    echo "  Arch:          sudo pacman -S gtk3"
    exit 1
fi

echo "✓ GTK+3.0 已安装。"

# 创建构建目录
BUILD_DIR="build-demo"
if [ ! -d "$BUILD_DIR" ]; then
    mkdir "$BUILD_DIR"
fi

cd "$BUILD_DIR"

echo ""
echo "配置CMake..."
cmake ../src/gui

echo ""
echo "编译程序..."
make -j$(nproc)

echo ""
echo "=== 构建完成 ==="
echo ""
echo "可执行文件: $(pwd)/toxic-state-machine-demo"
echo ""
echo "运行程序: ./toxic-state-machine-demo"
echo ""
echo "程序说明："
echo "这是一个展示Toxic UI状态机的GTK演示程序。"
echo "基于《Toxic UI状态机分析.md》文档实现。"
echo "程序模拟了Toxic应用的状态转移逻辑，可以通过按钮触发状态变化。"