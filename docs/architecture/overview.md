# Toxic-GTK (C Edition) 架构设计

## 1. 总体架构

### 1.1 架构哲学
1. **清晰分层**：核心逻辑与界面分离，便于测试和维护
2. **最小依赖**：仅依赖 libtoxcore 和 GTK，减少系统负担
3. **资源可控**：C 语言手动管理资源，精确控制内存使用
4. **异步友好**：适应 GTK 和 Tox 的异步事件模型

### 1.2 架构图
```
┌─────────────────────────────────────────────────────────────┐
│                    Toxic-GTK 应用程序                        │
├──────────────┬────────────────┬─────────────────────────────┤
│    GUI 层    │    核心层       │        Tox 层               │
│   (GTK/C)    │   (纯 C)       │     (libtoxcore 封装)       │
├──────────────┼────────────────┼─────────────────────────────┤
│ • 主窗口     │ • 好友管理     │ • Tox 实例管理              │
│ • 聊天界面   │ • 消息处理     │ • 事件回调处理              │
│ • 设置对话框 │ • 配置管理     │ • 网络状态监控              │
│ • 通知系统   │ • 数据持久化   │ • 加密/解密                 │
│ • 主题引擎   │ • 状态机       │ • 文件传输协议              │
└──────────────┴────────────────┴─────────────────────────────┘
                          │
                    ┌─────┴─────┐
                    │  工具层    │
                    │  (纯 C)    │
                    ├────────────┤
                    │ • 日志系统 │
                    │ • 工具函数 │
                    │ • 内存调试 │
                    │ • 错误处理 │
                    └────────────┘
```

### 1.3 数据流
```
用户操作 → GTK 信号 → 核心层 API → Tox 层 → libtoxcore → 网络
                                                          ↓
网络事件 → libtoxcore 回调 → Tox 层事件 → 核心层状态更新 → GUI 更新
```

## 2. 核心模块设计

### 2.1 模块组织原则
1. **单一职责**：每个模块只做一件事
2. **接口清晰**：头文件定义稳定 API，实现可替换
3. **依赖倒置**：高层模块不依赖低层模块细节
4. **资源所有权明确**：每个资源有明确的创建者和销毁者

### 2.2 Tox 层 (`src/tox/`)

#### 2.2.1 Tox 上下文管理 (`tox_context.c`)
```c
// 头文件：include/tox/tox_context.h
typedef struct ToxContext ToxContext;

// 创建和销毁
ToxContext* tox_context_create(const char* config_path);
void tox_context_destroy(ToxContext* ctx);

// 状态查询
bool tox_context_is_connected(const ToxContext* ctx);
Tox_Connection tox_context_connection_status(const ToxContext* ctx);

// 事件循环
void tox_context_iterate(ToxContext* ctx);
uint32_t tox_context_iteration_interval(const ToxContext* ctx);
```

#### 2.2.2 事件回调系统 (`tox_events.c`)
```c
// 事件类型枚举
typedef enum {
    TOX_EVENT_FRIEND_REQUEST,
    TOX_EVENT_FRIEND_MESSAGE,
    TOX_EVENT_FRIEND_STATUS,
    TOX_EVENT_FILE_RECV,
    // ... 其他事件
} ToxEventType;

// 事件回调函数类型
typedef void (*ToxEventCallback)(ToxEventType type, void* data, void* userdata);

// 注册回调
void tox_events_register_callback(ToxContext* ctx, ToxEventCallback cb, void* userdata);
```

#### 2.2.3 好友管理封装 (`tox_friends.c`)
```c
typedef struct {
    uint32_t friend_number;
    char name[TOX_MAX_NAME_LENGTH];
    char status_message[TOX_MAX_STATUS_MESSAGE_LENGTH];
    Tox_User_Status status;
    Tox_Connection connection;
    uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
} ToxFriend;

// 好友列表操作
size_t tox_friends_count(const ToxContext* ctx);
ToxFriend* tox_friends_get(const ToxContext* ctx, size_t index);
bool tox_friend_send_message(const ToxContext* ctx, uint32_t friend_number, 
                           const char* message, Tox_Message_Type type);
```

### 2.3 核心层 (`src/core/`)

#### 2.3.1 应用程序状态机 (`app_state.c`)
```c
// 应用程序状态
typedef struct {
    // 运行时状态
    bool running;
    bool connected;
    time_t start_time;
    
    // 数据状态
    FriendList* friends;
    ChatHistory* history;
    UserSettings* settings;
    
    // 资源引用
    ToxContext* tox;
    GMainContext* gtk_context;
} AppState;

// 状态机操作
AppState* app_state_create(void);
void app_state_destroy(AppState* state);
bool app_state_load_config(AppState* state, const char* path);
bool app_state_save_config(const AppState* state, const char* path);
```

#### 2.3.2 好友列表管理 (`friend_list.c`)
```c
// 扩展的好友信息（包含 GUI 相关状态）
typedef struct {
    ToxFriend base;           // Tox 层的好友信息
    bool is_selected;         // 是否在界面中被选中
    bool has_unread;          // 是否有未读消息
    int unread_count;         // 未读消息数量
    char alias[MAX_NAME_LEN]; // 用户设置的别名
    time_t last_seen;         // 最后在线时间
} AppFriend;

// 好友列表容器
typedef struct {
    AppFriend* friends;
    size_t count;
    size_t capacity;
    GHashTable* by_number;    // 快速查找：friend_number -> index
    GHashTable* by_pubkey;    // 快速查找：public_key -> index
} FriendList;

// 线程安全的操作
bool friend_list_add(FriendList* list, const ToxFriend* friend);
bool friend_list_remove(FriendList* list, uint32_t friend_number);
AppFriend* friend_list_find_by_number(const FriendList* list, uint32_t friend_number);
```

#### 2.3.3 消息队列系统 (`message_queue.c`)
```c
// 消息类型
typedef struct {
    uint32_t friend_number;
    char* message;
    time_t timestamp;
    bool is_outgoing;
    bool is_delivered;
    uint32_t message_id;  // 用于回执跟踪
} ChatMessage;

// 消息队列（每个好友一个）
typedef struct {
    ChatMessage* messages;
    size_t count;
    size_t capacity;
    size_t unread_index;  // 第一个未读消息的索引
} MessageQueue;

// 线程安全的消息操作
bool message_queue_append(MessageQueue* queue, const ChatMessage* msg);
bool message_queue_mark_read(MessageQueue* queue, size_t up_to_index);
ChatMessage* message_queue_get_last(const MessageQueue* queue, size_t count);
```

### 2.4 GUI 层 (`src/gui/`)

#### 2.4.1 主窗口控制器 (`main_window.c`)
```c
// 主窗口数据结构
typedef struct {
    GtkApplication* app;
    GtkWindow* window;
    
    // 子组件
    GtkWidget* friend_list_view;
    GtkWidget* chat_notebook;
    GtkWidget* status_bar;
    
    // 模型
    FriendList* friend_list;
    AppState* app_state;
    
    // 定时器
    guint tox_timer_id;
    guint update_timer_id;
} MainWindow;

// GTK 信号处理
static void on_friend_selected(GtkTreeView* view, MainWindow* win);
static void on_send_message(GtkButton* button, MainWindow* win);
static gboolean on_tox_iterate(gpointer user_data);
```

#### 2.4.2 好友列表视图 (`friend_list_view.c`)
```c
// GTK ListStore 列定义
enum {
    FRIEND_COL_NAME,
    FRIEND_COL_STATUS,
    FRIEND_COL_STATUS_MSG,
    FRIEND_COL_UNREAD,
    FRIEND_COL_FRIEND_NUM,  // 隐藏列，用于查找
    FRIEND_COL_COUNT
};

// 视图控制器
typedef struct {
    GtkTreeView* tree_view;
    GtkListStore* list_store;
    GtkTreeSelection* selection;
    
    // 与核心层同步
    FriendList* friend_list;
    GThread* update_thread;
    GMutex update_mutex;
} FriendListView;

// 线程安全的更新
void friend_list_view_update_async(FriendListView* view, const FriendList* new_list);
```

#### 2.4.3 聊天窗口管理 (`chat_manager.c`)
```c
// 聊天标签页
typedef struct {
    uint32_t friend_number;
    GtkWidget* container;
    GtkTextView* message_view;
    GtkTextBuffer* message_buffer;
    GtkEntry* input_entry;
    GtkScrolledWindow* scroll_window;
    
    // 消息标签
    GtkTextTag* outgoing_tag;
    GtkTextTag* incoming_tag;
    GtkTextTag* system_tag;
    
    // 状态
    bool is_scrolled_to_bottom;
    size_t displayed_count;
} ChatTab;

// 标签页管理
typedef struct {
    GtkNotebook* notebook;
    GHashTable* tabs_by_friend;  // friend_number -> ChatTab*
    GQueue* tab_order;           // 最近使用的标签顺序
    
    // 样式
    GtkCssProvider* css_provider;
} ChatManager;

// 消息显示
void chat_manager_append_message(ChatManager* mgr, uint32_t friend_number,
                                const char* message, bool is_outgoing);
```

## 3. 关键数据结构

### 3.1 内存管理策略

#### 3.1.1 所有权规则
```c
// 规则1：创建者负责销毁
ToxContext* ctx = tox_context_create(path);
// ... 使用 ctx ...
tox_context_destroy(ctx);  // 创建者销毁

// 规则2：转移所有权需明确
FriendList* list1 = friend_list_create();
FriendList* list2 = friend_list_clone(list1);  // list2 是新对象
friend_list_destroy(list1);
friend_list_destroy(list2);  // 两个都需要销毁

// 规则3：借用不负责销毁
void process_friend(const AppFriend* friend) {
    // 只是读取，不负责释放
    printf("Name: %s\n", friend->base.name);
}
```

#### 3.1.2 引用计数（需要时）
```c
typedef struct {
    void* data;
    int refcount;
    void (*destroy_fn)(void*);
} RefCounted;

RefCounted* refcounted_create(void* data, void (*destroy_fn)(void*));
RefCounted* refcounted_ref(RefCounted* rc);
void refcounted_unref(RefCounted* rc);
```

### 3.2 配置管理

#### 3.2.1 配置文件格式
```json
{
  "version": "1.0",
  "tox": {
    "data_file": "~/.config/tox/toxic_profile.tox",
    "proxy_type": "none",
    "udp_enabled": true
  },
  "gui": {
    "window_width": 800,
    "window_height": 600,
    "theme": "default",
    "font_size": 12,
    "notifications": true
  },
  "friends": {
    "12345": {
      "alias": "Alice",
      "auto_accept_files": false,
      "log_chat": true
    }
  }
}
```

#### 3.2.2 配置加载流程
```
1. 检查命令行参数
2. 加载默认配置
3. 加载用户配置文件（如果存在）
4. 合并配置（用户覆盖默认）
5. 验证配置有效性
6. 应用到各个模块
```

### 3.3 线程模型

#### 3.3.1 线程分工
- **主线程**：GTK 事件循环，必须所有 GUI 操作在此线程
- **Tox 线程**：libtoxcore 迭代和网络处理
- **工作线程**：文件传输、消息处理等耗时操作

#### 3.3.2 线程间通信
```c
// 使用 GLib 的异步队列
GAsyncQueue* message_queue;

// 工作线程生产
ChatMessage* msg = create_message(...);
g_async_queue_push(message_queue, msg);

// 主线程消费（在空闲时处理）
static gboolean process_messages_idle(gpointer user_data) {
    ChatMessage* msg = g_async_queue_try_pop(message_queue);
    if (msg) {
        update_gui_with_message(msg);
        destroy_message(msg);
        return G_SOURCE_CONTINUE;  // 继续检查更多消息
    }
    return G_SOURCE_REMOVE;  // 没有消息，移除空闲处理器
}

// 当有消息到达时
g_idle_add(process_messages_idle, NULL);
```

## 4. 关键流程设计

### 4.1 应用程序启动流程
```
1. 初始化 GLib 类型系统
2. 创建 GtkApplication 实例
3. 解析命令行参数
4. 加载用户配置
5. 创建核心层 AppState
6. 初始化 Tox 上下文并连接
7. 创建主窗口和子组件
8. 启动定时器（Tox 迭代、状态更新）
9. 进入 GTK 主循环
```

### 4.2 消息发送流程
```
1. 用户在聊天窗口输入消息
2. GTK 触发发送按钮点击信号
3. 主窗口控制器获取消息文本和当前好友
4. 验证消息格式和长度
5. 调用核心层：message_prepare_send()
6. 核心层创建 ChatMessage 并添加到队列
7. 调用 Tox 层：tox_friend_send_message()
8. 更新 GUI：显示消息为"发送中"
9. Tox 层异步发送，完成后触发回调
10. 回调中更新消息状态为"已发送"
11. GUI 更新消息显示样式
```

### 4.3 消息接收流程
```
1. libtoxcore 收到网络消息
2. 触发 Tox 层回调：on_friend_message()
3. Tox 层创建 ToxEvent 并放入事件队列
4. 主线程空闲时处理事件队列
5. 核心层：message_handle_incoming()
   - 创建 ChatMessage 对象
   - 添加到对应好友的消息队列
   - 更新未读计数
6. GUI 层：chat_manager_append_message()
   - 如果聊天窗口打开，直接显示
   - 否则更新好友列表的未读指示器
7. 触发桌面通知（如果启用）
```

### 4.4 好友状态更新流程
```
1. libtoxcore 检测到好友状态变化
2. Tox 层回调：on_friend_status()
3. 更新 ToxFriend 结构体中的状态
4. 通知核心层：friend_list_update_status()
5. 核心层更新 AppFriend 并标记需要刷新
6. GUI 空闲时：friend_list_view_update_async()
7. 更新好友列表中的状态指示器
8. 如果状态变化重要（如上线/离线），显示通知
```

## 5. 错误处理设计

### 5.1 错误类型系统
```c
typedef enum {
    ERR_NONE = 0,
    ERR_MEMORY,        // 内存分配失败
    ERR_IO,            // 文件操作失败
    ERR_NETWORK,       // 网络错误
    ERR_TOX,           // Tox 协议错误
    ERR_CONFIG,        // 配置错误
    ERR_INVALID_ARG,   // 无效参数
    ERR_STATE          // 状态不一致
} ErrorCode;

// 错误信息结构
typedef struct {
    ErrorCode code;
    char module[32];   // 模块名
    char function[64]; // 函数名
    char message[256]; // 错误描述
    int line;          // 源代码行号
} ErrorInfo;

// 错误处理函数
ErrorInfo error_create(ErrorCode code, const char* module, 
                      const char* function, int line, const char* fmt, ...);
void error_log(const ErrorInfo* err);
bool error_is_critical(const ErrorInfo* err);
```

### 5.2 错误恢复策略

#### 5.2.1 可恢复错误
```c
// 网络暂时断开
if (error.code == ERR_NETWORK) {
    // 启动重连定时器
    g_timeout_add_seconds(5, reconnect_callback, app);
    // 显示用户提示
    show_notification("网络断开，正在重连...");
    return true;  // 已处理，继续运行
}
```

#### 5.2.2 不可恢复错误
```c
// 内存耗尽
if (error.code == ERR_MEMORY) {
    // 记录错误日志
    error_log(&error);
    // 尝试优雅关闭
    emergency_shutdown();
    // 退出程序
    exit(EXIT_FAILURE);
}
```

### 5.3 断言和调试支持
```c
// 调试版本启用断言
#ifdef DEBUG
#define TOX_ASSERT(expr) \
    do { \
        if (!(expr)) { \
            fprintf(stderr, "Assertion failed: %s, %s:%d\n", \
                    #expr, __FILE__, __LINE__); \
            abort(); \
        } \
    } while (0)
#else
#define TOX_ASSERT(expr) ((void)0)
#endif

// 内存调试
#ifdef MEMORY_DEBUG
void* debug_malloc(size_t size, const char* file, int line);
void debug_free(void* ptr, const char* file, int line);
#define malloc(size) debug_malloc(size, __FILE__, __LINE__)
#define free(ptr) debug_free(ptr, __FILE__, __LINE__)
#endif
```

## 6. 性能优化策略

### 6.1 内存优化
- **对象池**：频繁创建销毁的对象使用对象池
- **内存对齐**：关键结构体手动对齐，提高缓存效率
- **懒加载**：大资源（如头像）按需加载
- **增量更新**：只更新变化的部分，不是整个列表

### 6.2 CPU 优化
- **批量处理**：合并多个小操作为一个大操作
- **缓存热点数据**：频繁访问的数据缓存到快速存储
- **算法优化**：选择合适的数据结构和算法
- **避免阻塞**：耗时操作移到工作线程

### 6.3 I/O 优化
- **异步文件操作**：使用 GLib 的异步 I/O
- **缓冲写入**：小写操作合并后批量写入
- **预读取**：预测用户行为，提前加载数据
- **压缩存储**：历史消息等数据压缩存储

## 7. 安全设计

### 7.1 输入验证
```c
bool validate_message(const char* message, size_t max_len) {
    if (!message) return false;
    
    size_t len = strlen(message);
    if (len == 0 || len > max_len) return false;
    
    // 检查控制字符（安全考虑）
    for (size_t i = 0; i < len; i++) {
        if (message[i] == '\0' || message[i] == '\r') {
            return false;
        }
    }
    
    return true;
}
```

### 7.2 内存安全
- **边界检查**：所有数组访问检查边界
- **初始化**：所有变量明确初始化
- **释放后清空**：释放指针后设为 NULL
- **使用安全函数**：`strncpy` 而不是 `strcpy`

### 7.3 加密安全
- **依赖 libtoxcore**：加密由 libtoxcore 处理
- **密钥管理**：私钥加密存储，内存中加密
- **前向保密**：依赖 Tox 协议的前向保密特性
- **验证**：好友公钥验证，防止中间人攻击

## 8. 测试策略

### 8.1 单元测试框架
```c
// 使用 Check 单元测试框架
#include <check.h>

START_TEST(test_friend_list_add) {
    FriendList* list = friend_list_create();
    ToxFriend friend = {0};
    strcpy(friend.name, "Test");
    
    bool result = friend_list_add(list, &friend);
    ck_assert(result == true);
    ck_assert_int_eq(friend_list_count(list), 1);
    
    friend_list_destroy(list);
}
END_TEST

// 测试套件
Suite* friend_list_suite(void) {
    Suite* s = suite_create("FriendList");
    TCase* tc_core = tcase_create("Core");
    
    tcase_add_test(tc_core, test_friend_list_add);
    suite_add_tcase(s, tc_core);
    
    return s;
}
```

### 8.2 集成测试
- **模块接口测试**：测试模块间的接口契约
- **数据流测试**：验证数据在系统中的流动
- **错误路径测试**：测试错误处理恢复能力
- **性能基准测试**：建立性能基准线

### 8.3 系统测试
- **端到端测试**：完整用户场景测试
- **兼容性测试**：不同系统版本测试
- **压力测试**：高负载下的稳定性测试
- **安全测试**：输入验证和边界条件测试

## 9. 构建和分发

### 9.1 CMake 配置
```cmake
cmake_minimum_required(VERSION 3.10)
project(toxic-gtk C)

# 编译器选项
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# 依赖查找
find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)
pkg_check_modules(TOXCORE REQUIRED toxcore)
pkg_check_modules(JSONGLIB REQUIRED json-glib-1.0)

# 包含目录
include_directories(
    ${GTK3_INCLUDE_DIRS}
    ${TOXCORE_INCLUDE_DIRS}
    ${JSONGLIB_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 源代码
add_executable(toxic-gtk
    src/main.c
    src/core/app_state.c
    src/core/friend_list.c
    src/gui/main_window.c
    # ... 其他源文件
)

# 链接库
target_link_libraries(toxic-gtk
    ${GTK3_LIBRARIES}
    ${TOXCORE_LIBRARIES}
    ${JSONGLIB_LIBRARIES}
    m  # 数学库
)

# 安装
install(TARGETS toxic-gtk DESTINATION bin)
install(FILES resources/icons/toxic-gtk.png DESTINATION share/icons/hicolor/48x48/apps)
```

### 9.2 打包格式
1. **源代码包**：`.tar.gz`，包含所有源代码
2. **Debian 包**：`.deb`，用于 Debian/Ubuntu
3. **RPM 包**：`.rpm`，用于 Fedora/RHEL
4. **AppImage**：便携式 Linux 应用
5. **Flatpak**：沙箱化应用包

### 9.3 持续集成
- **自动构建**：每次提交触发构建
- **自动测试**：运行单元测试和集成测试
- **代码质量检查**：静态分析和代码风格检查
- **打包发布**：标签提交自动创建发布包

---

*文档版本：2.0 (C Edition)*
*创建日期：2026-03-13*
*最后更新：2026-03-13*