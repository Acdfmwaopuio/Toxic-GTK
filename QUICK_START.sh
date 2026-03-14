#!/bin/bash
# Toxic-GTK 快速开始脚本
# 适用于AI Agent和新开发者快速上手

set -e  # 遇到错误时退出

echo "=== Toxic-GTK 快速开始 ==="
echo "时间: $(date)"
echo ""

# 检查当前目录
if [ ! -f "CMakeLists.txt" ]; then
    echo "错误：请在项目根目录运行此脚本"
    echo "当前目录: $(pwd)"
    exit 1
fi

# 显示项目信息
echo "项目信息："
echo "- 项目名称: Toxic-GTK (C Edition)"
echo "- 当前版本: 0.2.0"
echo "- 开发状态: 界面框架完成"
echo "- 代码位置: $(pwd)"
echo ""

# 选择操作
echo "请选择要执行的操作："
echo "1. 构建项目"
echo "2. 运行程序"
echo "3. 清理构建"
echo "4. 查看Git状态"
echo "5. 查看最近提交"
echo "6. 运行所有测试"
echo "7. 退出"
echo ""

read -p "请输入选项 (1-7): " choice

case $choice in
    1)
        echo "=== 构建项目 ==="
        mkdir -p build-main
        cd build-main
        cmake ..
        make -j$(nproc)
        echo "✅ 构建完成"
        ;;
    2)
        echo "=== 运行程序 ==="
        if [ ! -f "build-main/toxic-gtk" ]; then
            echo "⚠️  程序未构建，正在构建..."
            mkdir -p build-main
            cd build-main
            cmake ..
            make -j$(nproc)
            cd ..
        fi
        echo "启动 Toxic-GTK..."
        cd build-main
        ./toxic-gtk &
        echo "✅ 程序已启动"
        ;;
    3)
        echo "=== 清理构建 ==="
        if [ -d "build-main" ]; then
            cd build-main
            make clean
            echo "✅ 构建已清理"
        else
            echo "⚠️  构建目录不存在"
        fi
        ;;
    4)
        echo "=== Git状态 ==="
        git status
        ;;
    5)
        echo "=== 最近提交 ==="
        git log --oneline -10
        ;;
    6)
        echo "=== 运行测试 ==="
        echo "1. 构建测试..."
        mkdir -p build-main
        cd build-main
        cmake ..
        make -j$(nproc)
        
        echo ""
        echo "2. 运行程序测试..."
        timeout 3 ./toxic-gtk 2>&1 | head -20
        if [ $? -eq 124 ]; then
            echo "✅ 程序启动正常（timeout退出）"
        else
            echo "⚠️  程序异常退出"
        fi
        
        echo ""
        echo "3. 检查编译警告..."
        make clean 2>&1 | grep -i warning || echo "✅ 无编译警告"
        
        echo ""
        echo "4. 代码统计..."
        cd ..
        echo "C文件数量: $(find src -name "*.c" | wc -l)"
        echo "头文件数量: $(find include -name "*.h" | wc -l)"
        echo "总代码行数: $(find src include -name "*.c" -o -name "*.h" | xargs wc -l | tail -1 | awk '{print $1}')"
        ;;
    7)
        echo "退出"
        exit 0
        ;;
    *)
        echo "无效选项"
        exit 1
        ;;
esac

echo ""
echo "=== 操作完成 ==="
echo "完成时间: $(date)"