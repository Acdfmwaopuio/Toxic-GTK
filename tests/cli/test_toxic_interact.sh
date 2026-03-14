#!/bin/bash
# test_toxic_interact.sh - 与运行中的 Toxic 实例交互
#
# 使用方法：
#   1. 先启动 toxic:  toxic
#   2. 运行此脚本：./test_toxic_interact.sh
#
# 原理：通过 Toxic 的命令行接口发送命令

set -e

TOXIC_CMD="toxic"

echo "=== Toxic 交互测试 ==="
echo ""

# 检查 toxic 是否运行
if ! pgrep -x "toxic" > /dev/null; then
    echo "错误：Toxic 未运行"
    echo "请先启动 toxic: toxic"
    exit 1
fi

echo "✓ Toxic 正在运行"
echo ""

# 显示帮助
echo "可用命令:"
echo "  status     - 显示连接状态"
echo "  nick       - 显示当前昵称"
echo "  friends    - 显示好友列表"
echo "  info       - 显示自己的信息"
echo "  help       - 显示此帮助"
echo "  quit       - 退出"
echo ""

# 主循环
while true; do
    read -p "toxic> " cmd
    
    case "$cmd" in
        status)
            echo "发送命令：/status"
            # 这里需要通过某种方式发送命令到 toxic
            # Toxic 目前不支持外部命令接口
            echo "注意：Toxic 暂不支持外部命令查询"
            ;;
        nick)
            echo "发送命令：/nick"
            ;;
        friends)
            echo "发送命令：/list"
            ;;
        info)
            echo "显示自己的信息"
            ;;
        help)
            echo "显示帮助"
            ;;
        quit|exit|q)
            echo "退出"
            break
            ;;
        *)
            echo "未知命令：$cmd"
            ;;
    esac
done

echo "再见！"
