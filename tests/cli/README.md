# Toxic-GTK 命令行交互测试

这个文件夹包含用于测试 Toxic 核心功能的独立命令行程序。

## 编译说明

```bash
cd /home/user/sync_codes/toxic-gtk/tests/cli
make
```

## 测试程序

### 1. test_toxic_init - 测试 Toxic 初始化和 DHT 连接

```bash
./test_toxic_init
```

功能：
- 初始化 Tox 实例
- 连接到 DHT 网络
- 显示连接状态
- 获取并显示自己的 Tox ID

### 2. test_friends_api - 测试好友列表 API

```bash
./test_friends_api
```

功能：
- 获取好友列表
- 显示好友信息（名称、状态、连接状态）

### 3. test_send_message - 测试消息发送

```bash
./test_send_message <Tox_ID> <消息内容>
```

功能：
- 向指定 Tox ID 发送消息

## 依赖

- libtoxcore
- libtoxencryptsave
- Toxic 源码（用于 bootstrap 功能）

## 注意事项

- 首次运行会下载 DHT 节点列表（需要网络连接）
- 测试程序会创建独立的 Tox 数据文件，不会影响主 Toxic 配置
- 按 Ctrl+C 退出程序
