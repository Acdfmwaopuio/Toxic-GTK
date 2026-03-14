#!/bin/bash
# libtoxic 集成测试脚本

echo "=== libtoxic 集成测试 ==="
echo ""

cd /home/user/sync_codes/toxic-gtk/build-main

echo "1. 检查可执行文件..."
if [ -f "./toxic-gtk" ]; then
    echo "✅ toxic-gtk 可执行文件存在"
    ls -lh ./toxic-gtk
else
    echo "❌ toxic-gtk 可执行文件不存在"
    exit 1
fi

echo ""
echo "2. 检查 libtoxic 库..."
if [ -f "./libtoxic/libtoxic.so" ]; then
    echo "✅ libtoxic.so 存在"
else
    echo "❌ libtoxic.so 不存在"
fi

if [ -f "./libtoxic/libtoxic-static.a" ]; then
    echo "✅ libtoxic-static.a 存在"
else
    echo "❌ libtoxic-static.a 不存在"
fi

echo ""
echo "3. 检查集成模块..."
if grep -q "HAVE_LIBTOXIC" ../src/gui/main_window.c; then
    echo "✅ main_window.c 包含 libtoxic 集成代码"
else
    echo "❌ main_window.c 未包含 libtoxic 集成代码"
fi

if grep -q "toxic_integration" ../src/toxic_integration.c; then
    echo "✅ toxic_integration.c 存在"
else
    echo "❌ toxic_integration.c 不存在"
fi

echo ""
echo "4. 运行 libtoxic 测试..."
cd libtoxic/build
ctest --output-on-failure 2>&1 | tail -10

echo ""
echo "5. 检查符号依赖..."
cd /home/user/sync_codes/toxic-gtk/build-main
echo "检查 toxic-gtk 是否链接了 libtoxic:"
ldd ./toxic-gtk | grep -E "tox|toxic" || echo "未找到 tox 相关库（可能是静态链接）"

echo ""
echo "=== 测试完成 ==="
echo ""
echo "📝 使用说明:"
echo "  1. 运行 toxic-gtk: ./build-main/toxic-gtk"
echo "  2. 点击工具栏的'连接'按钮"
echo "  3. 观察状态栏显示 Tox ID 和连接状态"
echo "  4. 再次点击'连接'按钮断开连接"
