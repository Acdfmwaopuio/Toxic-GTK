# libtoxic 解耦计划

## 📋 项目概述

**目标**：从 Toxic 终端客户端中提取核心业务逻辑，创建一个独立的 C 库 `libtoxic`，供图形界面（如 toxic-gtk）或其他应用程序使用。

**当前状态**：Toxic 的所有功能紧密耦合在 ncurses 界面中，无法作为独立库使用。

**预期成果**：
- 独立的 `libtoxic.so` 动态库
- 清晰的 C API 接口
- 支持多线程调用
- 与 UI 层完全解耦

---

## 📊 第一阶段：架构分析（1-2 周）

### 1.1 代码结构分析

#### 任务清单
- [ ] 绘制 Toxic 完整模块依赖图
- [ ] 识别核心业务逻辑模块
- [ ] 识别 UI 层模块（ncurses 相关）
- [ ] 识别第三方依赖

#### 关键文件分析

**核心模块（需要提取）**：
```
toxic/src/
├── toxic.c              # 主结构体和核心逻辑 ⭐
├── toxic.h              # 核心数据结构 ⭐
├── api.c                # 现有 API 层（需重构）⭐
├── api.h                # API 头文件 ⭐
├── friendlist.c         # 好友管理 ⭐
├── friendlist.h         # 好友管理头文件 ⭐
├── bootstrap.c          # DHT 连接 ⭐
├── bootstrap.h          # DHT 连接头文件 ⭐
├── message_queue.c      # 消息队列 ⭐
├── settings.c           # 配置管理 ⭐
├── execute.c            # 命令执行 ⭐
└── windows.c            # 窗口管理（需解耦）
```

**UI 模块（需要分离）**：
```
├── prompt.c             # 提示符界面 ❌
├── chat.c               # 聊天界面 ❌
├── line_info.c          # 消息显示（ncurses）❌
├── friendlist.c         # 部分 UI 代码 ❌
├── windows.c            # 部分 UI 代码 ❌
├── input.c              # 输入处理 ❌
└── *.c (其他界面相关)    ❌
```

**工具模块（可能需要）**：
```
├── misc_tools.c         # 通用工具函数
├── toxic_strings.c      # 字符串处理
├── paths.c              # 路径管理
├── configdir.c          # 配置目录
└── log.c                # 日志系统
```

### 1.2 依赖关系映射

#### 创建依赖分析脚本

```bash
#!/bin/bash
# analyze_deps.sh - 分析模块依赖

cd /home/user/sync_codes/toxic-gtk/toxic/src

for file in *.c; do
    echo "=== $file ==="
    grep -h "^#include \"" *.c | grep -v "$file" | sort -u
done > /tmp/toxic_deps.txt
```

#### 预期输出示例

```
=== api.c ===
#include "friendlist.h"
#include "windows.h"
#include "line_info.h"
#include "message_queue.h"
#include "execute.h"

=== friendlist.c ===
#include "windows.h"
#include "chat.h"
#include "prompt.h"
#include "line_info.h"
```

---

## 🏗️ 第二阶段：架构设计（1-2 周）

### 2.1 分层架构设计

```
┌─────────────────────────────────────┐
│         应用层（Application）        │
│   toxic-gtk | toxic-ncurses | ...   │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│      libtoxic API（公共接口）        │
│   toxic_api.h - 稳定的 C API        │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│     libtoxic Core（业务逻辑）       │
│  Tox 实例管理 | 好友 | 消息 | 群组   │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│        libtoxcore（协议层）          │
│         Tox 协议实现                 │
└─────────────────────────────────────┘
```

### 2.2 核心数据结构设计

#### Toxic 实例结构（简化版）

```c
// toxic_instance.h
#ifndef TOXIC_INSTANCE_H
#define TOXIC_INSTANCE_H

#include <tox/tox.h>
#include <stdint.h>
#include <stdbool.h>

// 前向声明
typedef struct ToxicFriend ToxicFriend;
typedef struct ToxicConfig ToxicConfig;
typedef struct ToxicCallbacks ToxicCallbacks;

// libtoxic 主实例结构
typedef struct {
    // Tox 核心实例
    Tox *tox;
    
    // 配置
    ToxicConfig *config;
    
    // 状态
    bool connected;
    bool running;
    
    // 数据
    ToxicFriend *friends;
    size_t num_friends;
    
    // 回调
    ToxicCallbacks *callbacks;
    
    // 线程同步
    pthread_mutex_t lock;
    
} ToxicInstance;

// 创建实例
ToxicInstance *toxic_instance_new(const ToxicConfig *config);

// 销毁实例
void toxic_instance_free(ToxicInstance *instance);

// 运行主循环
void toxic_instance_run(ToxicInstance *instance);

// 停止运行
void toxic_instance_stop(ToxicInstance *instance);

#endif // TOXIC_INSTANCE_H
```

#### 回调系统设计

```c
// toxic_callbacks.h
#ifndef TOXIC_CALLBACKS_H
#define TOXIC_CALLBACKS_H

#include <tox/tox.h>

typedef struct {
    // 连接状态变化
    void (*on_connection_status)(Tox_Connection status, void *user_data);
    
    // 好友请求
    void (*on_friend_request)(const uint8_t *public_key, 
                              const char *message, 
                              void *user_data);
    
    // 好友消息
    void (*on_friend_message)(uint32_t friend_number,
                              Tox_Message_Type type,
                              const char *message,
                              void *user_data);
    
    // 好友状态变化
    void (*on_friend_status)(uint32_t friend_number,
                             Tox_User_Status status,
                             void *user_data);
    
    // 好友连接状态变化
    void (*on_friend_connection)(uint32_t friend_number,
                                 Tox_Connection status,
                                 void *user_data);
    
    // 群组邀请
    void (*on_group_invite)(uint32_t friend_number,
                            Tox_Conference_Type type,
                            const uint8_t *cookie,
                            size_t length,
                            void *user_data);
    
    // 文件传输请求
    void (*on_file_recv)(uint32_t friend_number,
                         uint32_t file_number,
                         uint32_t kind,
                         uint64_t filesize,
                         const char *filename,
                         void *user_data);
    
    // 用户数据指针
    void *user_data;
    
} ToxicCallbacks;

// 注册回调
void toxic_set_callbacks(ToxicInstance *instance, 
                         const ToxicCallbacks *callbacks);

#endif // TOXIC_CALLBACKS_H
```

### 2.3 API 设计原则

1. **不依赖 ncurses**：所有 UI 相关代码必须移除
2. **线程安全**：所有公共 API 必须线程安全
3. **清晰的内存管理**：明确所有权，提供释放函数
4. **错误处理**：统一的错误码和错误信息
5. **向后兼容**：保持 API 稳定，版本化管理

---

## 🔧 第三阶段：代码解耦（3-4 周）

### 3.1 创建独立库框架

#### 目录结构

```
libtoxic/
├── CMakeLists.txt           # 构建配置
├── README.md                # 库说明
├── include/
│   └── libtoxic/
│       ├── toxic.h          # 主头文件
│       ├── instance.h       # 实例管理
│       ├── friend.h         # 好友管理
│       ├── message.h        # 消息处理
│       ├── group.h          # 群组聊天
│       ├── file.h           # 文件传输
│       ├── config.h         # 配置管理
│       └── callbacks.h      # 回调系统
├── src/
│   ├── core/
│   │   ├── instance.c       # 实例管理
│   │   ├── tox_wrapper.c    # Tox 包装
│   │   └── callbacks.c      # 回调系统
│   ├── friend/
│   │   ├── friendlist.c     # 好友列表
│   │   └── friend_ops.c     # 好友操作
│   ├── message/
│   │   ├── message_queue.c  # 消息队列
│   │   └── message_send.c   # 消息发送
│   ├── group/
│   │   ├── group_chats.c    # 群组聊天
│   │   └── group_ops.c      # 群组操作
│   ├── file/
│   │   ├── file_transfers.c # 文件传输
│   │   └── file_ops.c       # 文件操作
│   ├── config/
│   │   ├── settings.c       # 配置管理
│   │   └── paths.c          # 路径管理
│   └── utils/
│       ├── misc_tools.c     # 工具函数
│       └── toxic_strings.c  # 字符串处理
└── tests/
    ├── test_instance.c      # 实例测试
    ├── test_friends.c       # 好友测试
    └── test_messages.c      # 消息测试
```

### 3.2 逐步解耦步骤

#### Step 1: 提取核心数据结构

```c
// 从 toxic.h 中提取，移除 ncurses 依赖
typedef struct ToxicInstance {
    Tox *tox;                        // Tox 实例
    struct FriendsList *friends;     // 好友列表
    struct BlockedList *blocked;     // 黑名单
    Client_Data client_data;         // 数据文件
    Client_Config *config;           // 配置
    bool running;                    // 运行状态
    bool connected;                  // 连接状态
    pthread_mutex_t lock;            // 线程锁
} ToxicInstance;
```

#### Step 2: 移除 ncurses 依赖

**修改前**（friendlist.c）：
```c
#include <ncurses.h>
#include "windows.h"
#include "line_info.h"

void friendlist_draw(Toxic *toxic, WINDOW *win) {
    // ncurses 绘图代码
    wmove(win, y, x);
    wprintw(win, "%s", friend->name);
}
```

**修改后**（friendlist.c）：
```c
// 移除 ncurses 头文件
#include "toxic_instance.h"

// 只保留数据操作
ToxicFriend *friendlist_get_by_id(ToxicInstance *toxic, uint32_t id) {
    pthread_mutex_lock(&toxic->lock);
    ToxicFriend *friend = ...;
    pthread_mutex_unlock(&toxic->lock);
    return friend;
}
```

#### Step 3: 重构消息系统

**创建独立的消息队列**：

```c
// message_queue.h
typedef struct {
    char *message;
    size_t length;
    uint32_t friend_number;
    bool is_outgoing;
    time_t timestamp;
} QueuedMessage;

typedef struct {
    QueuedMessage *messages;
    size_t count;
    size_t capacity;
    pthread_mutex_t lock;
} MessageQueue;

// API
MessageQueue *message_queue_new(void);
void message_queue_free(MessageQueue *queue);
bool message_queue_push(MessageQueue *queue, const QueuedMessage *msg);
bool message_queue_pop(MessageQueue *queue, QueuedMessage *msg);
```

#### Step 4: 创建事件循环

```c
// instance.c
static void *toxic_main_loop(void *data) {
    ToxicInstance *toxic = (ToxicInstance *)data;
    
    while (toxic->running) {
        // Tox 主迭代
        tox_iterate(toxic->tox, toxic);
        
        // DHT 连接管理
        do_tox_connection(toxic);
        
        // 处理消息队列
        message_queue_process(toxic);
        
        // 等待下次迭代
        uint32_t interval = tox_iteration_interval(toxic->tox);
        usleep(interval * 1000);
    }
    
    return NULL;
}

void toxic_instance_run(ToxicInstance *toxic) {
    toxic->running = true;
    pthread_create(&toxic->thread, NULL, toxic_main_loop, toxic);
}
```

### 3.3 关键模块重构清单

#### ✅ 核心模块（优先提取）

- [ ] **toxic_instance.c** - 实例生命周期管理
- [ ] **tox_wrapper.c** - Tox API 包装层
- [ ] **callbacks.c** - 回调系统
- [ ] **friendlist.c** - 好友管理（移除 UI）
- [ ] **bootstrap.c** - DHT 连接（已有独立逻辑）

#### ⚠️ 复杂模块（需要重构）

- [ ] **message_queue.c** - 移除 ncurses 依赖
- [ ] **execute.c** - 命令执行系统（需简化）
- [ ] **windows.c** - 窗口管理（完全重写或移除）
- [ ] **settings.c** - 配置管理（简化）

#### ❌ UI 模块（不包含在 libtoxic 中）

- prompt.c - 提示符界面
- chat.c - 聊天界面
- line_info.c - 消息显示
- input.c - 输入处理
- 其他 ncurses 相关代码

---

## 🔨 第四阶段：构建系统（1 周）

### 4.1 CMake 配置

```cmake
# CMakeLists.txt
cmake_minimum_required(VERSION 3.10)
project(libtoxic VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 查找依赖
find_package(PkgConfig REQUIRED)
pkg_check_modules(TOXCORE REQUIRED toxcore)
pkg_check_modules(CURL REQUIRED libcurl)
pkg_check_modules(CONFIG REQUIRED libconfig)

# 包含目录
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${TOXCORE_INCLUDE_DIRS}
    ${CURL_INCLUDE_DIRS}
    ${CONFIG_INCLUDE_DIRS}
)

# 源文件
set(LIBTOXIC_SOURCES
    src/core/instance.c
    src/core/tox_wrapper.c
    src/core/callbacks.c
    src/friend/friendlist.c
    src/friend/friend_ops.c
    src/message/message_queue.c
    src/message/message_send.c
    src/group/group_chats.c
    src/file/file_transfers.c
    src/config/settings.c
    src/config/paths.c
    src/utils/misc_tools.c
    src/utils/toxic_strings.c
)

# 创建共享库
add_library(toxic SHARED ${LIBTOXIC_SOURCES})

target_link_libraries(toxic
    ${TOXCORE_LIBRARIES}
    ${CURL_LIBRARIES}
    ${CONFIG_LIBRARIES}
    pthread
    m
)

# 设置版本
set_target_properties(toxic PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION 1
    PUBLIC_HEADER "include/libtoxic/toxic.h"
)

# 安装
install(TARGETS toxic
    LIBRARY DESTINATION lib
    PUBLIC_HEADER DESTINATION include/libtoxic
)

# 测试
enable_testing()
add_subdirectory(tests)
```

### 4.2 pkg-config 配置

```ini
# libtoxic.pc
prefix=/usr/local
exec_prefix=${prefix}
libdir=${exec_prefix}/lib
includedir=${prefix}/include

Name: libtoxic
Description: Toxic core library (headless)
Version: 0.1.0
Requires: toxcore >= 1.0.0
Libs: -L${libdir} -ltoxic
Cflags: -I${includedir}
```

---

## 🧪 第五阶段：测试验证（1-2 周）

### 5.1 单元测试框架

```c
// tests/test_instance.c
#include <assert.h>
#include <stdio.h>
#include "libtoxic/toxic.h"

void test_instance_creation(void) {
    ToxicConfig config = {0};
    config.data_path = "/tmp/test_toxic.tox";
    
    ToxicInstance *toxic = toxic_instance_new(&config);
    assert(toxic != NULL);
    
    toxic_instance_free(toxic);
    printf("✓ test_instance_creation passed\n");
}

void test_connection(void) {
    ToxicInstance *toxic = create_test_instance();
    
    toxic_instance_run(toxic);
    sleep(5); // 等待连接
    
    assert(toxic_instance_is_connected(toxic));
    
    toxic_instance_stop(toxic);
    toxic_instance_free(toxic);
    printf("✓ test_connection passed\n");
}

int main(void) {
    test_instance_creation();
    test_connection();
    printf("所有测试通过！\n");
    return 0;
}
```

### 5.2 集成测试

```c
// tests/test_integration.c
// 测试完整的消息收发流程

void test_send_message(void) {
    // 创建两个实例
    ToxicInstance *alice = create_instance("Alice");
    ToxicInstance *bob = create_instance("Bob");
    
    // 互相添加好友
    add_friend(alice, get_tox_id(bob));
    add_friend(bob, get_tox_id(alice));
    
    // 等待连接
    wait_for_connection(alice);
    wait_for_connection(bob);
    
    // Alice 发送消息
    send_message(alice, bob->friend_number, "Hello Bob!");
    
    // Bob 接收消息
    Message *msg = receive_message(bob, 5000);
    assert(msg != NULL);
    assert(strcmp(msg->text, "Hello Bob!") == 0);
    
    cleanup(alice, bob);
    printf("✓ test_send_message passed\n");
}
```

### 5.3 与 toxic-gtk 集成测试

```bash
# 在 toxic-gtk 中测试 libtoxic
cd /home/user/sync_codes/toxic-gtk

# 修改 CMakeLists.txt 链接 libtoxic
# 替换原有的 Toxic 源码引用

# 编译并测试
mkdir build && cd build
cmake .. -DUSE_LIBTOXIC=ON
make
./toxic-gtk
```

---

## 📦 第六阶段：文档与发布（1 周）

### 6.1 API 文档

使用 Doxygen 生成 API 文档：

```c
/**
 * 创建新的 Toxic 实例
 * 
 * @param config 配置参数
 * @return 新创建的实例，失败返回 NULL
 * 
 * @example
 * ToxicConfig config = {0};
 * config.data_path = "profile.tox";
 * ToxicInstance *toxic = toxic_instance_new(&config);
 */
ToxicInstance *toxic_instance_new(const ToxicConfig *config);
```

生成文档：
```bash
doxygen Doxyfile
```

### 6.2 使用示例

```c
// examples/basic_client.c
#include <libtoxic/toxic.h>
#include <stdio.h>
#include <unistd.h>

// 连接状态回调
void on_connection(Tox_Connection status, void *user_data) {
    printf("连接状态：%d\n", status);
}

// 消息回调
void on_message(uint32_t friend_num, Tox_Message_Type type,
                const char *msg, void *user_data) {
    printf("收到消息：%s\n", msg);
}

int main(void) {
    // 配置
    ToxicConfig config = {0};
    config.data_path = "my_profile.tox";
    
    // 创建实例
    ToxicInstance *toxic = toxic_instance_new(&config);
    
    // 设置回调
    ToxicCallbacks cbs = {0};
    cbs.on_connection_status = on_connection;
    cbs.on_friend_message = on_message;
    toxic_set_callbacks(toxic, &cbs);
    
    // 运行
    toxic_instance_run(toxic);
    
    // 打印 Tox ID
    char tox_id[TOX_ADDRESS_SIZE * 2 + 1];
    toxic_get_id(toxic, tox_id);
    printf("Tox ID: %s\n", tox_id);
    
    // 主循环
    while (1) {
        sleep(1);
    }
    
    // 清理
    toxic_instance_stop(toxic);
    toxic_instance_free(toxic);
    
    return 0;
}
```

### 6.3 发布清单

- [ ] 编写 CHANGELOG.md
- [ ] 编写 MIGRATION.md（从 Toxic 迁移指南）
- [ ] 创建 GitHub 仓库
- [ ] 设置 CI/CD（GitHub Actions）
- [ ] 发布 v0.1.0 版本
- [ ] 通知社区（Tox chat, Reddit, Discord）

---

## 📅 时间线总览

| 阶段 | 内容 | 预计时间 | 里程碑 |
|------|------|----------|--------|
| 1 | 架构分析 | 1-2 周 | 依赖关系图 |
| 2 | 架构设计 | 1-2 周 | API 设计文档 |
| 3 | 代码解耦 | 3-4 周 | 可编译的 libtoxic |
| 4 | 构建系统 | 1 周 | CMake + pkg-config |
| 5 | 测试验证 | 1-2 周 | 单元测试覆盖率>80% |
| 6 | 文档发布 | 1 周 | v0.1.0 发布 |

**总计**：8-12 周

---

## ⚠️ 风险与挑战

### 技术风险

1. **耦合度过高**
   - 风险：UI 代码与业务逻辑深度纠缠
   - 缓解：逐步重构，先提取最独立的模块

2. **线程安全问题**
   - 风险：原 Toxic 代码未考虑多线程
   - 缓解：添加互斥锁，进行压力测试

3. **API 设计不当**
   - 风险：API 不稳定，频繁变更
   - 缓解：参考成熟库设计，早期多评审

4. **测试覆盖率不足**
   - 风险：遗漏边界情况
   - 缓解：编写全面的单元测试和集成测试

### 资源风险

1. **人力不足**
   - 需要 1-2 名有经验的 C 开发者
   - 预计投入 200-300 人时

2. **测试环境**
   - 需要多台设备测试网络功能
   - 需要自动化测试基础设施

---

## 🎯 成功标准

### 功能标准

- [ ] 可以创建和销毁 Toxic 实例
- [ ] 可以连接到 Tox DHT 网络
- [ ] 可以添加和管理好友
- [ ] 可以发送和接收消息
- [ ] 支持群组聊天
- [ ] 支持文件传输
- [ ] 线程安全

### 质量标准

- [ ] 单元测试覆盖率 > 80%
- [ ] 无内存泄漏（Valgrind 验证）
- [ ] 无未定义行为（UBSan 验证）
- [ ] API 文档完整
- [ ] 提供使用示例

### 集成标准

- [ ] toxic-gtk 可以成功集成
- [ ] 提供 CMake 查找模块
- [ ] 提供 pkg-config 配置
- [ ] 支持跨平台（Linux, macOS, Windows）

---

## 📚 参考资料

- [Toxic 源码](https://github.com/TokTok/toxic)
- [toxcore API 文档](https://toktok.dev/c-toxcore/)
- [GNUnet 架构](https://gnunet.org/)（参考解耦设计）
- [libpurple](https://developer.pidgin.im/wiki/libpurple/)（多协议即时通讯库）

---

*文档版本：0.1*
*创建时间：2026-03-14*
*作者：Toxic-GTK 开发团队*
