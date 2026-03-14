#!/bin/bash
# Toxic-GTK 主程序构建脚本

set -e  # 出错时退出

echo "=== Toxic-GTK 主程序构建脚本 ==="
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
BUILD_DIR="build-main"
if [ ! -d "$BUILD_DIR" ]; then
    mkdir "$BUILD_DIR"
fi

cd "$BUILD_DIR"

echo ""
echo "配置CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Debug

echo ""
echo "编译程序..."
make -j$(nproc)

echo ""
echo "=== 构建完成 ==="
echo ""
echo "可执行文件: $(pwd)/toxic-gtk"
echo ""
echo "运行程序: ./toxic-gtk"
echo ""
echo "程序说明："
echo "这是Toxic-GTK的主程序，包含基本的GTK界面。"
echo "功能包括："
echo "  • 主窗口带菜单栏和工具栏"
echo "  • 好友列表面板（示例数据）"
echo "  • 欢迎界面"
echo "  • 状态栏"
echo ""
echo "注意：这是一个空程序框架，尚未实现实际的Tox功能。"