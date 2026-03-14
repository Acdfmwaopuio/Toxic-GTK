#!/bin/bash
# run_valgrind.sh - 运行 Valgrind 内存检查

set -e

cd /home/user/sync_codes/toxic-gtk/libtoxic/build

echo "╔════════════════════════════════════════╗"
echo "║      Valgrind 内存检查                ║"
echo "╚════════════════════════════════════════╝"
echo ""

# 检查 Valgrind 是否安装
if ! command -v valgrind &> /dev/null; then
    echo "❌ Valgrind 未安装"
    echo "请运行：sudo apt-get install valgrind"
    exit 1
fi

echo "Valgrind 版本:"
valgrind --version
echo ""

# 运行 test_utils
echo "=== 测试 test_utils ==="
valgrind --leak-check=full \
         --show-leak-kinds=all \
         --track-origins=yes \
         --verbose \
         --error-exitcode=1 \
         ./test_utils 2>&1 | tail -30

echo ""
echo "=== 测试 test_all (简化版，不连接网络) ==="
# 只运行不连接网络的测试
timeout 30 valgrind --leak-check=full \
         --show-leak-kinds=all \
         --error-exitcode=1 \
         ./test_all 2>&1 | tail -50

echo ""
echo "✅ Valgrind 检查完成！"
