# 🦞 Toxic-GTK AI Agent 快速上手指南

> **最后更新**: 2026-03-15  
> **当前版本**: v0.2.0 (界面框架完成 + 多行输入框)  
> **适用对象**: AI Agent (OpenClaw, GitHub Copilot, Cursor 等)

---

## 📖 目录

1. [10 分钟快速上手](#10-分钟快速上手)
2. [项目全景](#项目全景)
3. [代码架构详解](#代码架构详解)
4. [libtoxic API 参考](#libtoxic-api-参考)
5. [开发工作流](#开发工作流)
6. [常见任务速查](#常见任务速查)
7. [调试与测试](#调试与测试)
8. [最佳实践](#最佳实践)

---

## 🚀 10 分钟快速上手

### 第一步：找到代码

```bash
cd /home/user/sync_codes/toxic-gtk
```

### 第二步：构建并运行

```bash
cd build-main
make clean && make
./toxic-gtk
```

### 第三步：查看当前状态

```bash
# 查看最近的提交
git log --oneline -5

# 查看当前修改
git status

# 查看项目结构
tree -L 2 -I 'build-*|*.o'
```

### 第四步：开始开发

**要修改界面？** → 编辑 `src/gui/main_window.c`  
**要添加功能？** → 先看 `docs/` 目录的设计文档  
**要集成 Tox？** → 参考 `libtoxic/` 的 API

---

## 🌍 项目全景

### 项目定位

**Toxic-GTK** 是一个基于 **纯 C + GTK3 + libtoxcore** 的图形化 Tox 即时通讯客户端。

- **目标**: 轻量级、高性能、功能完整
- **理念**: 纯 C 架构，模块化设计，不重复造轮子
- **状态**: 界面框架完成，等待 Tox 网络功能集成

### 技术栈

| 组件 | 技术 | 版本 |
|------|------|------|
| 语言 | C11 | - |
| GUI | GTK 3 | 3.24+ |
| Tox 协议 | libtoxcore | 0.2.0+ |
| 中间层 | libtoxic | 0.1.0 (项目内子模块) |
| 构建 | CMake | 3.10+ |
| 版本控制 | Git | - |

### 当前进展 (v0.2.0)

#### ✅ 已完成
- [x] 完整的 GTK 界面框架
- [x] 界面切换系统（欢迎、聊天、群聊）
- [x] **多行文本输入框** (Shift+Enter 换行，Enter 发送)
- [x] **上传按钮** (空壳，待实现)
- [x] 双击事件和右键菜单支持
- [x] 好友列表、群组列表、消息列表
- [x] 好友别名持久化存储
- [x] 本地昵称存储
- [x] 定时刷新任务（每 5 秒自动刷新）
- [x] GTK 弃用警告修复
- [x] 删除好友功能

#### ⏳ 进行中
- [ ] CMake 构建配置优化
- [ ] libtoxic 基本集成

#### 📋 计划中
- [ ] 实际 Tox 网络功能集成
- [ ] 聊天历史持久化存储
- [ ] 文件传输支持
- [ ] 音视频通话支持

---

## 🏗️ 代码架构详解

### 目录结构

```
toxic-gtk/
├── src/                        # 源代码
│   ├── main.c                  # 程序入口
│   ├── core/
│   │   └── app_state.c         # 应用状态管理
│   ├── gui/
│   │   └── main_window.c       # 主窗口界面 (约 4000 行)
│   ├── friend_storage.c        # 好友持久化存储
│   └── toxic_integration.c     # libtoxic 集成层
├── include/                    # 头文件
│   ├── toxic-gtk.h             # 主头文件
│   ├── core/
│   │   └── app_state.h         # 状态管理头文件
│   ├── gui/
│   │   └── main_window.h       # 主窗口结构体定义
│   ├── friend_storage.h        # 好友存储头文件
│   └── toxic_integration.h     # Tox 集成头文件
├── libtoxic/                   # Tox 中间层 (Git 子模块)
│   ├── include/libtoxic/       # 公共 API 头文件
│   ├── src/                    # 实现代码
│   └── docs/                   # libtoxic 文档
├── docs/                       # 项目文档
│   ├── ai-agent-guide.md       # 本文件
│   ├── environment.md          # 环境配置
│   ├── sync-guide.md           # 多设备同步指南
│   ├── project-plan.md         # 项目规划
│   ├── FRIEND_ALIAS_STORAGE.md # 好友别名存储设计
│   ├── LOCAL_NICK_DESIGN.md    # 本地昵称设计
│   ├── PERIODIC_REFRESH_DESIGN.md  # 定时刷新设计
│   └── SETTINGS_DESIGN.md      # 设置界面设计
├── build-main/                 # 主程序构建目录
├── build-demo/                 # 演示程序构建目录
├── CMakeLists.txt              # CMake 主配置
└── README.md                   # 项目说明
```

### 核心数据结构

#### MainWindow 结构体 (`include/gui/main_window.h`)

```c
typedef struct {
    // === 主窗口 ===
    GtkWidget* window;
    GtkWidget* main_box;
    GtkWidget* content_paned;
    
    // === 左侧面板 ===
    GtkWidget* friend_list_view;    // 好友列表
    GtkWidget* group_list_view;     // 群组列表
    GtkWidget* message_list_view;   // 消息列表
    
    // === 右侧面板 (GtkStack) ===
    GtkWidget* welcome_container;     // 欢迎界面
    GtkWidget* chat_container;        // 好友聊天界面
    GtkWidget* group_chat_container;  // 群聊界面
    
    // === 聊天界面组件 ===
    GtkWidget* chat_input_view;       // 多行文本输入框
    GtkWidget* chat_input_scroll;     // 输入框滚动容器
    GtkWidget* chat_send_button;      // 发送按钮
    GtkWidget* chat_upload_button;    // 上传按钮
    GtkWidget* chat_history_view;     // 聊天历史显示
    
    // === 群聊界面组件 ===
    GtkWidget* group_chat_input_view;     // 多行文本输入框
    GtkWidget* group_chat_send_button;    // 发送按钮
    GtkWidget* group_chat_upload_button;  // 上传按钮
    
    // === UI 状态 ===
    UIState current_ui_state;       // 当前界面状态
    gchar* current_status;          // 状态栏消息
    gchar* current_chat_friend;     // 当前聊天好友
    
    // === 数据存储 ===
    GHashTable* friend_storage;     // 好友持久化存储 (公钥 → FriendData)
    GArray* message_records;        // 消息记录数组
    
    // === libtoxic 集成 ===
    ToxicIntegration *toxic_ctx;    // Tox 集成上下文
    guint refresh_timer_id;         // 5 秒定时刷新任务 ID
} MainWindow;
```

#### UI 状态枚举

```c
typedef enum {
    UI_STATE_WELCOME,     // 欢迎界面
    UI_STATE_CHAT,        // 好友聊天界面
    UI_STATE_GROUP_CHAT,  // 群聊界面
    UI_STATE_MANAGE       // 管理界面 (暂未使用)
} UIState;
```

### 界面切换架构

项目使用 **GtkStack** 管理三个界面容器：

```c
// 切换到聊天界面
gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "chat");

// 切换到群聊界面
gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "group_chat");

// 切换到欢迎界面
gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "welcome");
```

**优势**:
- 避免反复添加/移除容器
- 切换流畅，无闪烁
- 状态自动保持

---

## 🔌 libtoxic API 参考

### libtoxic 是什么？

**libtoxic** 是 Toxic 终端客户端的核心业务逻辑库，完全独立于 UI。它封装了 libtoxcore，提供了更高级的 API。

### 核心 API

#### 1. 实例管理

```c
#include <libtoxic/toxic.h>

// 创建实例
ToxicConfig *config = toxic_config_default();
config->data_path = "profile.tox";
ToxicInstance *tox = toxic_instance_new(config);

// 启动实例
toxic_instance_run(tox);

// 获取 Tox ID
char tox_id[TOX_ADDRESS_SIZE * 2 + 1];
toxic_instance_get_id(tox, tox_id, sizeof(tox_id));

// 停止实例
toxic_instance_stop(tox);

// 释放资源
toxic_instance_free(tox);
toxic_config_free(config);
```

#### 2. 好友管理

```c
// 添加好友
int friend_num = toxic_friend_add(tox, "ABCD1234...", "Hello!");

// 删除好友
toxic_friend_delete(tox, friend_num);

// 获取好友数量
size_t count = toxic_friend_count(tox);

// 获取好友列表
uint32_t friends[100];
size_t actual = toxic_friend_get_list(tox, friends, 100);

// 发送消息
toxic_friend_send_message(tox, friend_num, "Hi there!");

// 获取好友信息
char nick[128];
toxic_friend_get_nick(tox, friend_num, nick, sizeof(nick));

uint8_t pk[TOX_PUBLIC_KEY_SIZE];
toxic_friend_get_pk(tox, friend_num, pk, sizeof(pk));

// 获取连接状态
int status = toxic_friend_get_connection_status(tox, friend_num);
// 0 = 断开，1 = TCP, 2 = UDP (最佳)
```

#### 3. 回调系统

```c
// 定义回调函数
void on_message(ToxicInstance *tox, uint32_t friend_num, 
                int type, const char *msg, time_t ts, void *user_data) {
    printf("收到消息：%s\n", msg);
}

void on_friend_request(ToxicInstance *tox, const uint8_t *pk, 
                       const char *msg, void *user_data) {
    printf("收到好友请求：%s\n", msg);
}

// 设置回调
ToxicCallbacks cbs = {0};
cbs.on_friend_message = on_message;
cbs.on_friend_request = on_friend_request;
toxic_set_callbacks(tox, &cbs);
```

#### 4. 文件传输

```c
// 发送文件
int file_num = toxic_file_send(tox, friend_num, 
                               TOX_FILE_KIND_DATA,
                               -1,  // 自动检测文件大小
                               NULL,  // 文件名从路径提取
                               "/path/to/file.txt");

// 接收文件 (通过回调)
// 回调：on_file_chunk_request, on_file_recv_chunk
```

#### 5. 群组聊天

```c
// 创建群组
uint32_t group_num = toxic_group_create(tox);

// 加入群组
uint32_t group_num = toxic_group_join(tox, group_chat_id);

// 发送群消息
toxic_group_send_message(tox, group_num, "Hello everyone!");

// 获取群组列表
uint32_t groups[100];
size_t count = toxic_group_get_list(tox, groups, 100);
```

### libtoxic 头文件索引

| 头文件 | 功能 |
|--------|------|
| `toxic.h` | 主头文件，包含所有 API |
| `instance.h` | 实例管理 (创建、启动、停止) |
| `friends.h` | 好友管理 (添加、删除、查询) |
| `friendlist.h` | 好友列表操作 |
| `message_queue.h` | 消息队列管理 |
| `file_transfer.h` | 文件传输 |
| `group_chat.h` | 群组聊天 |
| `callbacks.h` | 回调系统 |
| `config.h` | 配置管理 |

---

## 🛠️ 开发工作流

### 1. 环境准备

```bash
# 进入项目目录
cd /home/user/sync_codes/toxic-gtk

# 检查 Git 状态
git status

# 查看最近提交
git log --oneline -5
```

### 2. 构建和测试

```bash
# 构建项目
cd build-main
make clean && make

# 运行程序
./toxic-gtk

# 查看调试输出
./toxic-gtk 2>&1 | grep DEBUG
```

### 3. 代码编辑

**主要编辑文件**: `src/gui/main_window.c`

| 行号范围 | 内容 |
|---------|------|
| 1-100 | 函数声明和全局变量 |
| 100-400 | 界面创建函数 |
| 400-800 | 界面切换函数 |
| 800-1200 | 事件回调函数 |
| 1200+ | 工具函数和辅助函数 |

### 4. 提交更改

```bash
# 查看更改
git diff src/gui/main_window.c

# 添加更改
git add src/gui/main_window.c

# 提交 (使用描述性信息)
git commit -m "feat: 添加多行文本输入框

- 将 GtkEntry 替换为 GtkTextView
- 实现 Shift+Enter 换行，Enter 发送
- 添加自动高度调整功能"

# 推送 (如果需要)
git push origin master
```

### 5. 同步代码 (多设备开发)

```bash
# 拉取最新代码
git pull origin master

# 更新子模块
git submodule update --init --recursive
```

详见：[docs/sync-guide.md](sync-guide.md)

---

## 📋 常见任务速查

### 任务 1: 添加新界面

```c
// 1. 添加 UI 状态枚举 (include/gui/main_window.h)
typedef enum {
    UI_STATE_WELCOME,
    UI_STATE_CHAT,
    UI_STATE_GROUP_CHAT,
    UI_STATE_NEW_INTERFACE  // 新增
} UIState;

// 2. 添加容器变量 (MainWindow 结构体)
GtkWidget* new_interface_container;

// 3. 创建界面函数 (src/gui/main_window.c)
static void create_new_interface(MainWindow* win) {
    win->new_interface_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    // 添加界面组件...
}

// 4. 在 create_right_panel 中添加容器
create_new_interface(win);
gtk_box_pack_start(GTK_BOX(win->right_panel), win->new_interface_container, TRUE, TRUE, 0);
gtk_widget_set_no_show_all(win->new_interface_container, TRUE);
gtk_widget_hide(win->new_interface_container);

// 5. 添加切换函数
static void switch_to_new_interface(MainWindow* win, const gchar* param) {
    win->current_ui_state = UI_STATE_NEW_INTERFACE;
    gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "new_interface");
}
```

### 任务 2: 添加事件处理

```c
// 1. 声明回调函数 (文件顶部)
static void on_new_feature_clicked(GtkWidget* widget, gpointer data);

// 2. 连接信号 (创建组件时)
button = gtk_button_new_with_label("新功能");
g_signal_connect(button, "clicked", G_CALLBACK(on_new_feature_clicked), win);

// 3. 实现回调函数
static void on_new_feature_clicked(GtkWidget* widget, gpointer data) {
    MainWindow* win = (MainWindow*)data;
    printf("新功能按钮点击\n");
    main_window_update_status(win, "新功能正在开发中");
}
```

### 任务 3: 使用 libtoxic

```c
// 1. 包含头文件
#include "toxic_integration.h"

// 2. 初始化 (在 main_window_create 或 show 时)
#ifdef HAVE_LIBTOXIC
win->toxic_ctx = toxic_integration_new(win);
toxic_integration_start(win->toxic_ctx);
#endif

// 3. 调用 API
if (win->toxic_ctx && win->toxic_ctx->instance) {
    ToxicInstance *tox = win->toxic_ctx->instance;
    
    // 添加好友
    int friend_num = toxic_friend_add(tox, "ABCD...", "Hello!");
    
    // 发送消息
    toxic_friend_send_message(tox, friend_num, "Hi!");
}
```

### 任务 4: 调试界面问题

```c
// 添加调试输出
printf("DEBUG: 切换到聊天界面，好友：%s\n", friend_name);
printf("DEBUG: 容器指针：welcome=%p, chat=%p\n", 
       (void*)win->welcome_container, 
       (void*)win->chat_container);

// 检查指针
if (!win->chat_container) {
    printf("ERROR: chat_container 为 NULL\n");
    return;
}

// 使用断言
#include <assert.h>
assert(win != NULL);
assert(win->chat_container != NULL);
```

---

## 🐛 调试与测试

### GDB 调试

```bash
# 构建调试版本
cd build-main
cmake -DCMAKE_BUILD_TYPE=Debug ..
make clean && make

# 启动 GDB
gdb ./toxic-gtk

# 常用命令
(gdb) break main                          # 在 main 函数设置断点
(gdb) break switch_to_chat_interface      # 在特定函数设置断点
(gdb) run                                 # 运行程序
(gdb) backtrace                           # 查看调用栈
(gdb) print win->current_ui_state         # 打印变量值
(gdb) continue                            # 继续执行
(gdb) quit                                # 退出 GDB
```

### Valgrind 内存检查

```bash
cd build-main
valgrind --leak-check=full --show-leak-kinds=all ./toxic-gtk
```

### 日志系统

```c
// 简单的日志宏
#define LOG_DEBUG(fmt, ...) \
    printf("[DEBUG] %s:%d: " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)

// 使用示例
LOG_DEBUG("切换到聊天界面，好友：%s", friend_name);
```

---

## ✨ 最佳实践

### 1. 代码组织

- **一个函数一个职责**: 每个函数只做一件事
- **函数长度限制**: 尽量不超过 100 行
- **注释规范**: 函数头部注释说明功能、参数、返回值
- **错误处理**: 检查指针是否为 NULL，添加适当的错误处理

### 2. 内存管理

```c
// 分配内存时检查
gchar* buffer = g_malloc(size);
if (!buffer) {
    printf("ERROR: 内存分配失败，大小：%zu\n", size);
    return NULL;
}

// 释放内存时置 NULL
if (win->current_status) {
    g_free(win->current_status);
    win->current_status = NULL;
}
```

### 3. GTK 最佳实践

```c
// 使用类型安全的宏
MainWindow* win = (MainWindow*)data;  // 简单转换即可

// 连接信号时检查
if (button) {
    g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), win);
}

// 使用 GTK 内存管理
GtkWidget* widget = gtk_button_new_with_label("按钮");
g_object_ref_sink(widget);  // 增加引用计数
// ...使用 widget
g_object_unref(widget);     // 减少引用计数
```

### 4. Git 提交规范

```
类型：简要描述

详细描述：
- 修改了哪些文件
- 解决了什么问题
- 可能的影响

相关 issue: #123
```

**类型包括**:
- `feat`: 新功能
- `fix`: 修复 bug
- `docs`: 文档更新
- `style`: 代码格式调整
- `refactor`: 代码重构
- `test`: 测试相关
- `chore`: 构建过程或辅助工具变动

---

## 📚 相关文档

| 文档 | 描述 |
|------|------|
| [README.md](../README.md) | 项目概述和快速开始 |
| [environment.md](environment.md) | 开发环境配置 |
| [sync-guide.md](sync-guide.md) | 多设备同步指南 |
| [project-plan.md](project-plan.md) | 项目规划和里程碑 |
| [libtoxic/README.md](../libtoxic/README.md) | libtoxic 库文档 |
| [FRIEND_ALIAS_STORAGE.md](FRIEND_ALIAS_STORAGE.md) | 好友别名存储设计 |
| [LOCAL_NICK_DESIGN.md](LOCAL_NICK_DESIGN.md) | 本地昵称存储设计 |
| [PERIODIC_REFRESH_DESIGN.md](PERIODIC_REFRESH_DESIGN.md) | 定时刷新设计 |

---

## 🆘 快速帮助

### 常见问题

**Q: 编译失败，找不到 GTK？**  
A: 安装依赖：`sudo apt-get install libgtk-3-dev`

**Q: 程序崩溃，段错误？**  
A: 使用 GDB 调试：`gdb ./toxic-gtk` → `run` → `bt`

**Q: 界面不显示？**  
A: 检查 `create_right_panel` 中是否添加了容器

**Q: 如何查看最新的修改？**  
A: `git log --oneline -10` 和 `git diff HEAD~1`

### 获取帮助

1. 查看设计文档：`docs/` 目录
2. 查看示例代码：`libtoxic/examples/`
3. 查看测试代码：`libtoxic/tests/`
4. 使用 AI 助手分析代码

---

*最后更新：2026-03-15*  
*维护者：Toxic-GTK 开发团队*
