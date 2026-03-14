# Toxic API 测试说明

## 问题

Toxic 的原生 C API（`api.c`）设计为在 Toxic 进程内部使用，依赖以下全局变量和系统：

1. **全局变量**：
   - `user_toxic` - 指向 Toxic 实例
   - `cur_window` - 当前 ncurses 窗口
   - `self_window` - 当前 ToxWindow

2. **依赖模块**：
   - ncurses（窗口系统）
   - execute（命令执行）
   - line_info（消息显示）
   - message_queue（消息队列）
   - 等等...

## 解决方案

### 方案 1：在 Toxic 进程内测试（推荐）

编写 Python 脚本，通过 Toxic 的 Python API 进行测试：

```python
# test_api.py
from toxic import api

# 获取好友列表
friends = api.get_friendslist()
print(f"好友数：{friends['num_friends']}")

# 获取自己的信息
nick = api.get_nick()
print(f"昵称：{nick}")

# 发送消息
api.send("Hello from Python!")

# 执行命令
api.execute("/nick NewNick", 0)
```

在 Toxic 中运行：`/run test_api.py`

### 方案 2：修改 Toxic 源码添加测试模式

在 Toxic 源码中添加 `--test-mode` 参数，启动时不进入 ncurses 界面，而是执行测试代码。

### 方案 3：创建最小化测试框架

创建一个简化的测试程序，只包含必要的模块：
- 初始化 Tox 实例
- 设置全局变量 `user_toxic`
- 调用 API 函数

由于依赖关系复杂，**建议使用方案 1（Python API）**进行测试。

## 当前可用的测试

### test_toxic_init
- 直接 toxcore 交互
- 测试 Tox 初始化和 DHT 连接
- 不需要 Toxic 源码

```bash
./test_toxic_init
```

## 未来工作

如需真正的 Toxic API 测试，需要：
1. 在 Toxic 中集成 Python 支持（`#define PYTHON`）
2. 编写 Python 测试脚本
3. 或使用 IPC/RPC 机制暴露 Toxic API
