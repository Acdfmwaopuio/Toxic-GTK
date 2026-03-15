# 📋 libtoxic 快速参考卡片

> **版本**: v0.1.0  
> **最后更新**: 2026-03-15  
> **用途**: AI Agent 快速查询 libtoxic API

---

## 🔧 快速开始模板

```c
#include <libtoxic/toxic.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    // 1. 创建配置
    ToxicConfig *config = toxic_config_default();
    config->data_path = "profile.tox";
    
    // 2. 创建实例
    ToxicInstance *tox = toxic_instance_new(config);
    if (!tox) {
        fprintf(stderr, "创建实例失败\n");
        return 1;
    }
    
    // 3. 获取 Tox ID
    char tox_id[TOX_ADDRESS_SIZE * 2 + 1];
    toxic_instance_get_id(tox, tox_id, sizeof(tox_id));
    printf("Tox ID: %s\n", tox_id);
    
    // 4. 设置回调
    ToxicCallbacks cbs = {0};
    cbs.on_friend_message = on_message;
    cbs.on_friend_request = on_friend_request;
    toxic_set_callbacks(tox, &cbs);
    
    // 5. 启动实例
    toxic_instance_run(tox);
    
    // 6. 主循环
    while (1) {
        sleep(1);
    }
    
    // 7. 清理
    toxic_instance_stop(tox);
    toxic_instance_free(tox);
    toxic_config_free(config);
    
    return 0;
}
```

---

## 📦 核心 API

### 实例管理

| 函数 | 描述 | 返回值 |
|------|------|--------|
| `toxic_config_default()` | 创建默认配置 | `ToxicConfig*` |
| `toxic_instance_new(config)` | 创建新实例 | `ToxicInstance*` |
| `toxic_instance_run(inst)` | 启动实例 | `void` |
| `toxic_instance_stop(inst)` | 停止实例 | `void` |
| `toxic_instance_free(inst)` | 释放实例 | `void` |
| `toxic_instance_get_id(inst, buf, len)` | 获取 Tox ID | `int` |

### 好友管理

| 函数 | 描述 | 返回值 |
|------|------|--------|
| `toxic_friend_add(inst, id, msg)` | 添加好友 | `int` (friend_num) |
| `toxic_friend_delete(inst, num)` | 删除好友 | `int` (0 成功) |
| `toxic_friend_count(inst)` | 好友数量 | `size_t` |
| `toxic_friend_get_list(inst, buf, len)` | 获取好友列表 | `size_t` |
| `toxic_friend_send_message(inst, num, msg)` | 发送消息 | `int` |
| `toxic_friend_get_nick(inst, num, buf, len)` | 获取昵称 | `int` |
| `toxic_friend_get_pk(inst, num, buf, len)` | 获取公钥 | `int` |
| `toxic_friend_get_conn_status(inst, num)` | 连接状态 | `int` (0/1/2) |

### 群组聊天

| 函数 | 描述 | 返回值 |
|------|------|--------|
| `toxic_group_create(inst)` | 创建群组 | `uint32_t` |
| `toxic_group_join(inst, id)` | 加入群组 | `uint32_t` |
| `toxic_group_leave(inst, num)` | 离开群组 | `int` |
| `toxic_group_send_message(inst, num, msg)` | 发送消息 | `int` |
| `toxic_group_get_list(inst, buf, len)` | 获取群组列表 | `size_t` |

### 文件传输

| 函数 | 描述 | 返回值 |
|------|------|--------|
| `toxic_file_send(inst, num, kind, size, name, path)` | 发送文件 | `int` |
| `toxic_file_accept(inst, num, file_num, path)` | 接收文件 | `int` |
| `toxic_file_cancel(inst, num, file_num)` | 取消传输 | `int` |

---

## 🔔 回调函数

### 定义回调

```c
// 好友请求
void on_friend_request(ToxicInstance *inst, 
                       const uint8_t *public_key,
                       const char *message,
                       void *user_data) {
    printf("好友请求：%s\n", message);
}

// 收到消息
void on_friend_message(ToxicInstance *inst,
                       uint32_t friend_number,
                       int type,  // 0=在线，1=离线
                       const char *message,
                       time_t timestamp,
                       void *user_data) {
    printf("消息：%s\n", message);
}

// 好友上线/下线
void on_friend_status(ToxicInstance *inst,
                      uint32_t friend_number,
                      int status,  // 0=离线，1=在线
                      void *user_data) {
    printf("好友状态变化：%d\n", status);
}

// 文件传输请求
void on_file_recv_request(ToxicInstance *inst,
                          uint32_t friend_number,
                          uint32_t file_number,
                          uint32_t kind,
                          uint64_t file_size,
                          const char *filename,
                          void *user_data) {
    printf("文件请求：%s (%lu bytes)\n", filename, file_size);
}

// 设置回调
ToxicCallbacks cbs = {0};
cbs.on_friend_request = on_friend_request;
cbs.on_friend_message = on_friend_message;
cbs.on_friend_status = on_friend_status;
cbs.on_file_recv_request = on_file_recv_request;
toxic_set_callbacks(inst, &cbs);
```

---

## 🔢 常量定义

### Tox 地址大小

```c
#define TOX_ADDRESS_SIZE      38  // 公钥 32 + 密钥 8 + 校验和 4
#define TOX_PUBLIC_KEY_SIZE   32
#define TOX_SECRET_KEY_SIZE   32
#define TOX_NOSPAM_SIZE       4
```

### 连接状态

```c
TOX_CONNECTION_NONE   = 0  // 未连接
TOX_CONNECTION_TCP    = 1  // TCP 连接
TOX_CONNECTION_UDP    = 2  // UDP 连接 (最佳)
```

### 消息类型

```c
TOX_MESSAGE_TYPE_NORMAL  = 0  // 普通消息
TOX_MESSAGE_TYPE_ACTION  = 1  // 动作消息
```

### 文件种类

```c
TOX_FILE_KIND_DATA    = 0  // 普通文件
TOX_FILE_KIND_AVATAR  = 1  // 头像
```

---

## 🎯 常用代码片段

### 1. 初始化 Tox 实例

```c
ToxicConfig *config = toxic_config_default();
config->data_path = g_build_filename(g_get_user_data_dir(), 
                                      "toxic-gtk", 
                                      "profile.tox", 
                                      NULL);
config->name = "OpenClaw-Bot";
config->status_message = "在线";

ToxicInstance *tox = toxic_instance_new(config);
if (!tox) {
    fprintf(stderr, "创建 Tox 实例失败\n");
    return NULL;
}
```

### 2. 添加好友

```c
const char *tox_id = "ABCD1234...";  // 76 字符十六进制
const char *msg = "你好，我是...";

int friend_num = toxic_friend_add(tox, tox_id, msg);
if (friend_num < 0) {
    printf("添加好友失败：%d\n", friend_num);
} else {
    printf("添加好友成功，编号：%d\n", friend_num);
}
```

### 3. 遍历好友列表

```c
uint32_t friends[100];
size_t count = toxic_friend_get_list(tox, friends, 100);

for (size_t i = 0; i < count; i++) {
    uint32_t num = friends[i];
    
    char nick[128];
    toxic_friend_get_nick(tox, num, nick, sizeof(nick));
    
    int status = toxic_friend_get_connection_status(tox, num);
    const char *status_str = status == 2 ? "在线" : 
                             status == 1 ? "TCP" : "离线";
    
    printf("好友 %d: %s (%s)\n", num, nick, status_str);
}
```

### 4. 发送消息

```c
int toxic_friend_send_message(tox, friend_num, "Hello, World!");
```

### 5. 保存头像

```c
// 从好友获取头像
uint32_t friend_num = 0;
char avatar_path[512];
snprintf(avatar_path, sizeof(avatar_path), 
         "%s/avatars/%u.png", data_dir, friend_num);

toxic_friend_save_avatar(tox, friend_num, avatar_path);
```

---

## 📁 头文件索引

| 头文件 | 主要功能 |
|--------|---------|
| `libtoxic/toxic.h` | 主头文件，包含所有 API |
| `libtoxic/instance.h` | 实例管理 |
| `libtoxic/friends.h` | 好友管理 |
| `libtoxic/friendlist.h` | 好友列表 |
| `libtoxic/message_queue.h` | 消息队列 |
| `libtoxic/file_transfer.h` | 文件传输 |
| `libtoxic/group_chat.h` | 群组聊天 |
| `libtoxic/callbacks.h` | 回调系统 |
| `libtoxic/config.h` | 配置管理 |

---

## 🐛 错误处理

### 常见错误码

```c
// 添加好友错误
TOX_ERR_FRIEND_ADD_OK           = 0   // 成功
TOX_ERR_FRIEND_ADD_NULL         = 1   // NULL 参数
TOX_ERR_FRIEND_ADD_TOO_LONG     = 2   // 消息太长
TOX_ERR_FRIEND_ADD_NO_MESSAGE   = 3   // 无消息
TOX_ERR_FRIEND_ADD_OWN_KEY      = 4   // 自己的 ID
TOX_ERR_FRIEND_ADD_ALREADY_SENT = 5   // 已发送
TOX_ERR_FRIEND_ADD_BAD_CHECKSUM = 6   // 校验和错误
TOX_ERR_FRIEND_ADD_SET_NEW_NOSPAM = 7 // 设置 nospam 失败
TOX_ERR_FRIEND_ADD_MALLOC       = 8   // 内存分配失败

// 发送消息错误
TOX_ERR_FRIEND_SEND_MESSAGE_OK       = 0  // 成功
TOX_ERR_FRIEND_SEND_MESSAGE_NULL     = 1  // NULL 参数
TOX_ERR_FRIEND_SEND_MESSAGE_FRIEND   = 2  // 好友不存在
TOX_ERR_FRIEND_SEND_MESSAGE_FRIEND_NOT_FOUND = 3  // 好友未找到
TOX_ERR_FRIEND_SEND_MESSAGE_FRIEND_NOT_CONNECTED = 4  // 好友未连接
TOX_ERR_FRIEND_SEND_MESSAGE_SENDQ    = 5  // 发送队列满
TOX_ERR_FRIEND_SEND_MESSAGE_TOO_LONG = 6  // 消息太长
```

### 错误处理模式

```c
int result = toxic_friend_add(tox, tox_id, msg);
if (result < 0) {
    switch (result) {
        case TOX_ERR_FRIEND_ADD_ALREADY_SENT:
            printf("好友请求已发送\n");
            break;
        case TOX_ERR_FRIEND_ADD_BAD_CHECKSUM:
            printf("Tox ID 格式错误\n");
            break;
        default:
            printf("添加好友失败：%d\n", result);
    }
}
```

---

## 🔍 调试技巧

### 1. 启用调试输出

```c
// 在创建实例前设置环境变量
setenv("TOX_DEBUG", "1", 1);
```

### 2. 检查连接状态

```c
ToxicConnectionStatus status = tox->connection_status;
printf("连接状态：%d\n", status);
// 0=未连接，1=TCP, 2=UDP
```

### 3. 查看日志

```c
// libtoxic 使用标准 printf 输出
// 重定向到文件便于调试
./toxic-gtk 2>&1 | tee toxic-gtk.log
```

---

## 📚 相关文档

- [libtoxic README](../libtoxic/README.md) - 完整介绍
- [API Reference](../libtoxic/docs/API_REFERENCE.md) - 详细 API 文档
- [Tox 协议规范](https://tox.chat/developers/spec/protocol.html) - Tox 协议
- [toktok/c-toxcore](https://github.com/TokTok/c-toxcore) - toxcore 源码

---

*快速参考卡片 v1.0 - 2026-03-15*
