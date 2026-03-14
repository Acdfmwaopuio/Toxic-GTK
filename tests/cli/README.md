# Toxic-GTK CLI 测试

这个文件夹包含用于测试 Toxic 功能的独立命令行程序。

## 测试程序

### 1. test_toxic_init - Tox 核心初始化测试 ✅

**状态**：可用

```bash
./test_toxic_init
```

功能：
- 初始化 Tox 实例（toxcore）
- Bootstrap 到 DHT 网络
- 显示连接状态
- 生成并显示 Tox ID

**依赖**：libtoxcore

### 2. test_toxic_api - Toxic API 测试 ⚠️

**状态**：需要修复依赖

目标功能：
- 使用 Toxic 原生 C API（api.c）
- 获取好友列表
- 发送消息
- 执行 Toxic 命令

**问题**：Toxic API 设计为内部使用，依赖 ncurses 窗口系统和多个模块。

**解决方案**：见 `API_TEST_NOTES.md`

### 3. test_toxic_interact.sh - 交互式测试脚本 ⚠️

**状态**：概念验证

```bash
chmod +x test_toxic_interact.sh
./test_toxic_interact.sh
```

**注意**：Toxic 不支持外部进程间通信，此脚本仅作为未来功能的占位符。

## 编译说明

```bash
# 编译所有测试
make all

# 编译单个测试
make test_toxic_init
make test_toxic_api  # 需要修复依赖

# 清理
make clean
```

## 推荐使用

目前**推荐使用 `test_toxic_init`** 进行 Tox 核心功能测试。

如需测试 Toxic 特定功能，建议：
1. 在 Toxic 中使用 Python API（如果已启用）
2. 或修改 Toxic 源码添加测试模式

## 示例输出

```
$ ./test_toxic_init
=== Toxic 初始化测试 ===

1. 初始化 Tox 选项...
   IPv6: 启用
   UDP: 启用

2. 创建 Tox 实例...
   Tox 实例创建成功！

3. 连接到 DHT 网络...
   成功 Bootstrap 1 个节点

你的 Tox ID:
7883 3816 1611 7332
B3A0 B8D3 427C 1CC8
...

[10s] 连接状态：UDP
🎉 已连接到 Tox 网络！
```
