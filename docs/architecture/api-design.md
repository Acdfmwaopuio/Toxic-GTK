# libtoxic 架构设计文档

**版本**：0.1
**创建时间**：2026-03-14
**状态**：设计中

---

## 1. 核心数据结构设计

### 1.1 ToxicInstance - 主实例结构体

```c
/**
 * @file instance.h
 * @brief libtoxic 主实例结构体
 * 
 * ToxicInstance 是 libtoxic 的核心结构体，
 * 管理 Tox 实例、配置、数据和回调。
 */

#ifndef TOXIC_INSTANCE_H
#define TOXIC_INSTANCE_H

#include <tox/tox.h>
#include <stdint.h>
#include <stdbool.h>
#include <pthread.h>

// 前向声明
typedef struct ToxicConfig ToxicConfig;
typedef struct ToxicCallbacks ToxicCallbacks;
typedef struct FriendsList FriendsList;
typedef struct MessageQueue MessageQueue;

/**
 * @brief 连接状态枚举
 */
typedef enum {
    TOXIC_CONN_NONE = 0,     ///< 未连接
    TOXIC_CONN_TCP = 1,      ///< TCP 连接
    TOXIC_CONN_UDP = 2       ///< UDP 连接（最佳）
} ToxicConnectionStatus;

/**
 * @brief libtoxic 主实例结构体
 * 
 * 包含所有必要的状态和数据，完全独立于 UI。
 */
typedef struct ToxicInstance {
    // === Tox 核心 ===
    
    /// Tox 实例指针
    Tox *tox;
    
    /// 运行状态
    bool running;
    
    /// 连接状态
    ToxicConnectionStatus connection_status;
    time_t last_bootstrap_time;
    
    // === 数据管理 ===
    
    /// 好友列表
    FriendsList *friends;
    
    /// 消息队列
    MessageQueue *message_queue;
    
    /// 群组列表（可选）
    void *groups;
    
    /// 会议列表（可选）
    void *conferences;
    
    // === 配置 ===
    
    /// 配置指针
    ToxicConfig *config;
    
    /// 数据文件路径
    char *data_path;
    
    // === 回调系统 ===
    
    /// 回调函数集合
    ToxicCallbacks *callbacks;
    
    /// 用户数据指针（传递给回调）
    void *user_data;
    
    // === 线程安全 ===
    
    /// 主互斥锁
    pthread_mutex_t lock;
    
    /// 主线程 ID
    pthread_t main_thread;
    
    /// 是否拥有锁
    bool has_lock;
    
} ToxicInstance;

// === 实例管理 API ===

/**
 * @brief 创建新的 Toxic 实例
 * 
 * @param config 配置参数，NULL 使用默认配置
 * @return 新创建的实例，失败返回 NULL
 * 
 * @note 调用者负责使用 toxic_instance_free() 释放
 */
ToxicInstance *toxic_instance_new(const ToxicConfig *config);

/**
 * @brief 销毁 Toxic 实例
 * 
 * @param instance 要销毁的实例
 * 
 * @note 会保存数据到文件
 */
void toxic_instance_free(ToxicInstance *instance);

/**
 * @brief 启动主循环（在后台线程）
 * 
 * @param instance 实例指针
 * @return 0 成功，-1 失败
 */
int toxic_instance_run(ToxicInstance *instance);

/**
 * @brief 停止主循环
 * 
 * @param instance 实例指针
 */
void toxic_instance_stop(ToxicInstance *instance);

/**
 * @brief 等待主循环结束
 * 
 * @param instance 实例指针
 * @return 线程返回值
 */
int toxic_instance_join(ToxicInstance *instance);

/**
 * @brief 获取 Tox ID
 * 
 * @param instance 实例指针
 * @param tox_id 输出缓冲区（至少 TOX_ADDRESS_SIZE * 2 + 1 字节）
 * @return 0 成功，-1 失败
 */
int toxic_instance_get_id(ToxicInstance *instance, char *tox_id);

/**
 * @brief 获取连接状态
 * 
 * @param instance 实例指针
 * @return 当前连接状态
 */
ToxicConnectionStatus toxic_instance_get_connection(ToxicInstance *instance);

// === 线程安全辅助函数 ===

/**
 * @brief 获取实例锁
 * 
 * @param instance 实例指针
 */
void toxic_instance_lock(ToxicInstance *instance);

/**
 * @brief 释放实例锁
 * 
 * @param instance 实例指针
 */
void toxic_instance_unlock(ToxicInstance *instance);

/**
 * @brief 检查当前线程是否持有锁
 * 
 * @param instance 实例指针
 * @return true 当前线程持有锁
 */
bool toxic_instance_has_lock(ToxicInstance *instance);

#endif // TOXIC_INSTANCE_H
```

---

### 1.2 配置结构体

```c
/**
 * @file config.h
 * @brief libtoxic 配置管理
 */

#ifndef TOXIC_CONFIG_H
#define TOXIC_CONFIG_H

#include <stdbool.h>
#include <stdint.h>

/**
 * @brief 代理类型
 */
typedef enum {
    TOXIC_PROXY_NONE = 0,
    TOXIC_PROXY_SOCKS5 = 1,
    TOXIC_PROXY_HTTP = 2
} ToxicProxyType;

/**
 * @brief 配置结构体
 */
typedef struct ToxicConfig {
    // === 网络配置 ===
    
    /// 启用 IPv6
    bool ipv6_enabled;
    
    /// 启用 UDP
    bool udp_enabled;
    
    /// 强制使用 TCP（穿透困难网络）
    bool tcp_only;
    
    /// 本地发现（LAN）
    bool local_discovery;
    
    /// TCP 端口（0 表示禁用）
    uint16_t tcp_port;
    
    // === 代理配置 ===
    
    /// 代理类型
    ToxicProxyType proxy_type;
    
    /// 代理主机
    char proxy_host[256];
    
    /// 代理端口
    uint16_t proxy_port;
    
    // === 数据文件 ===
    
    /// 数据文件路径
    char *data_path;
    
    /// 数据文件密码（可选，用于加密）
    char *data_password;
    
    // === 日志 ===
    
    /// 启用日志
    bool logging_enabled;
    
    /// 日志文件路径
    char *log_path;
    
    /// 日志级别（0=error, 1=warn, 2=info, 3=debug）
    int log_level;
    
    // === 其他 ===
    
    /// 自动接受好友请求
    bool auto_accept_friends;
    
    /// 自动接受文件传输
    bool auto_accept_files;
    
    /// 最大好友数（0 表示无限制）
    size_t max_friends;
    
} ToxicConfig;

/**
 * @brief 创建默认配置
 * 
 * @return 新配置（需要手动释放）
 */
ToxicConfig *toxic_config_default(void);

/**
 * @brief 释放配置
 * 
 * @param config 配置指针
 */
void toxic_config_free(ToxicConfig *config);

/**
 * @brief 从文件加载配置
 * 
 * @param path 配置文件路径
 * @return 配置指针，失败返回 NULL
 */
ToxicConfig *toxic_config_load(const char *path);

/**
 * @brief 保存配置到文件
 * 
 * @param config 配置指针
 * @param path 保存路径
 * @return 0 成功，-1 失败
 */
int toxic_config_save(const ToxicConfig *config, const char *path);

/**
 * @brief 验证配置
 * 
 * @param config 配置指针
 * @return 0 有效，错误码 > 0
 */
int toxic_config_validate(const ToxicConfig *config);

#endif // TOXIC_CONFIG_H
```

---

### 1.3 回调系统

```c
/**
 * @file callbacks.h
 * @brief libtoxic 回调系统
 * 
 * 所有事件通过回调通知应用层。
 */

#ifndef TOXIC_CALLBACKS_H
#define TOXIC_CALLBACKS_H

#include <tox/tox.h>
#include <stdint.h>
#include <stdbool.h>

// 前向声明
typedef struct ToxicInstance ToxicInstance;

/**
 * @brief 连接状态变化回调
 * 
 * @param instance 实例指针
 * @param status 新的连接状态
 * @param user_data 用户数据
 */
typedef void (*ToxicOnConnection)(ToxicInstance *instance, 
                                   int status, 
                                   void *user_data);

/**
 * @brief 好友请求回调
 * 
 * @param instance 实例指针
 * @param public_key 好友公钥（TOX_PUBLIC_KEY_SIZE 字节）
 * @param message 好友请求消息
 * @param user_data 用户数据
 * @return true 接受请求，false 拒绝
 */
typedef bool (*ToxicOnFriendRequest)(ToxicInstance *instance,
                                      const uint8_t *public_key,
                                      const char *message,
                                      void *user_data);

/**
 * @brief 收到好友消息回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param message_type 消息类型（普通/动作）
 * @param message 消息内容
 * @param timestamp 时间戳
 * @param user_data 用户数据
 */
typedef void (*ToxicOnFriendMessage)(ToxicInstance *instance,
                                      uint32_t friend_number,
                                      int message_type,
                                      const char *message,
                                      time_t timestamp,
                                      void *user_data);

/**
 * @brief 好友状态变化回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param status 新的状态（在线/离开/忙碌）
 * @param user_data 用户数据
 */
typedef void (*ToxicOnFriendStatus)(ToxicInstance *instance,
                                     uint32_t friend_number,
                                     int status,
                                     void *user_data);

/**
 * @brief 好友连接状态变化回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param connection_status 连接状态（断开/TCP/UDP）
 * @param user_data 用户数据
 */
typedef void (*ToxicOnFriendConnection)(ToxicInstance *instance,
                                         uint32_t friend_number,
                                         int connection_status,
                                         void *user_data);

/**
 * @brief 收到文件传输请求回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param file_number 文件编号
 * @param kind 文件类型（普通/头像/缩略图）
 * @param filename 文件名
 * @param filesize 文件大小（字节）
 * @param user_data 用户数据
 * @return true 接受传输，false 拒绝
 */
typedef bool (*ToxicOnFileRecv)(ToxicInstance *instance,
                                 uint32_t friend_number,
                                 uint32_t file_number,
                                 int kind,
                                 const char *filename,
                                 uint64_t filesize,
                                 void *user_data);

/**
 * @brief 群组邀请回调
 * 
 * @param instance 实例指针
 * @param friend_number 邀请人编号
 * @param group_type 群组类型（文本/语音）
 * @param cookie 加入群组所需的 cookie
 * @param cookie_length cookie 长度
 * @param user_data 用户数据
 */
typedef void (*ToxicOnGroupInvite)(ToxicInstance *instance,
                                    uint32_t friend_number,
                                    int group_type,
                                    const uint8_t *cookie,
                                    size_t cookie_length,
                                    void *user_data);

/**
 * @brief 回调函数集合
 */
typedef struct ToxicCallbacks {
    // 必需回调
    ToxicOnConnection on_connection;
    ToxicOnFriendRequest on_friend_request;
    ToxicOnFriendMessage on_friend_message;
    ToxicOnFriendStatus on_friend_status;
    ToxicOnFriendConnection on_friend_connection;
    
    // 可选回调
    ToxicOnFileRecv on_file_recv;
    ToxicOnGroupInvite on_group_invite;
    
    // 用户数据（传递给所有回调）
    void *user_data;
    
} ToxicCallbacks;

/**
 * @brief 设置回调函数
 * 
 * @param instance 实例指针
 * @param callbacks 回调函数集合
 * @return 0 成功，-1 失败
 */
int toxic_set_callbacks(ToxicInstance *instance, 
                        const ToxicCallbacks *callbacks);

/**
 * @brief 获取当前回调集合
 * 
 * @param instance 实例指针
 * @return 回调集合指针（不要释放）
 */
const ToxicCallbacks *toxic_get_callbacks(ToxicInstance *instance);

#endif // TOXIC_CALLBACKS_H
```

---

## 2. 错误处理设计

```c
/**
 * @file error.h
 * @brief libtoxic 错误处理
 */

#ifndef TOXIC_ERROR_H
#define TOXIC_ERROR_H

/**
 * @brief libtoxic 错误码
 */
typedef enum {
    TOXIC_OK = 0,                    ///< 成功
    
    // 通用错误
    TOXIC_ERR_GENERIC = 1,           ///< 通用错误
    TOXIC_ERR_NULL = 2,              ///< 空指针
    TOXIC_ERR_INVALID = 3,           ///< 无效参数
    TOXIC_ERR_NOMEM = 4,             ///< 内存不足
    
    // 实例错误
    TOXIC_ERR_INSTANCE_CREATE = 10,  ///< 创建实例失败
    TOXIC_ERR_INSTANCE_RUNNING = 11, ///< 实例已在运行
    TOXIC_ERR_INSTANCE_STOPPED = 12, ///< 实例已停止
    
    // Tox 错误
    TOXIC_ERR_TOX_NEW = 20,          ///< tox_new 失败
    TOXIC_ERR_TOX_LOAD = 21,         ///< 加载数据失败
    TOXIC_ERR_TOX_SAVE = 22,         ///< 保存数据失败
    TOXIC_ERR_TOX_BOOTSTRAP = 23,    ///< Bootstrap 失败
    
    // 好友错误
    TOXIC_ERR_FRIEND_ADD = 30,       ///< 添加好友失败
    TOXIC_ERR_FRIEND_DELETE = 31,    ///< 删除好友失败
    TOXIC_ERR_FRIEND_NOT_FOUND = 32, ///< 好友不存在
    TOXIC_ERR_FRIEND_EXISTS = 33,    ///< 好友已存在
    
    // 消息错误
    TOXIC_ERR_MESSAGE_SEND = 40,     ///< 发送消息失败
    TOXIC_ERR_MESSAGE_TOO_LONG = 41, ///< 消息过长
    
    // 文件错误
    TOXIC_ERR_FILE_OPEN = 50,        ///< 打开文件失败
    TOXIC_ERR_FILE_READ = 51,        ///< 读取文件失败
    TOXIC_ERR_FILE_WRITE = 52,       ///< 写入文件失败
    
    // 配置错误
    TOXIC_ERR_CONFIG_LOAD = 60,      ///< 加载配置失败
    TOXIC_ERR_CONFIG_SAVE = 61,      ///< 保存配置失败
    TOXIC_ERR_CONFIG_INVALID = 62,   ///< 配置无效
    
} ToxicErrorCode;

/**
 * @brief 错误信息结构体
 */
typedef struct {
    /// 错误码
    ToxicErrorCode code;
    
    /// 错误消息（可打印）
    char message[256];
    
    /// 源文件
    const char *file;
    
    /// 源行号
    int line;
    
    /// 函数名
    const char *function;
    
} ToxicError;

/**
 * @brief 获取错误码对应的字符串
 * 
 * @param code 错误码
 * @return 错误字符串（静态分配，不要释放）
 */
const char *toxic_error_string(ToxicErrorCode code);

/**
 * @brief 初始化错误结构体
 * 
 * @param error 错误指针
 * @param code 错误码
 * @param file 源文件
 * @param line 行号
 * @param function 函数名
 */
void toxic_error_init(ToxicError *error, 
                      ToxicErrorCode code,
                      const char *file,
                      int line,
                      const char *function);

/**
 * @brief 检查错误是否发生
 * 
 * @param error 错误指针
 * @return true 有错误
 */
static inline bool toxic_error_has(const ToxicError *error) {
    return error && error->code != TOXIC_OK;
}

// 便捷宏
#define TOXIC_ERROR_INIT(err, code) \
    toxic_error_init(err, code, __FILE__, __LINE__, __func__)

#define TOXIC_RETURN_IF_ERROR(err) \
    do { if (toxic_error_has(err)) return; } while(0)

#define TOXIC_RETURN_VAL_IF_ERROR(err, val) \
    do { if (toxic_error_has(err)) return val; } while(0)

#endif // TOXIC_ERROR_H
```

---

## 3. 内存管理策略

### 3.1 所有权规则

1. **创建者拥有**：谁分配内存，谁负责释放
2. **明确转移**：所有权转移时通过文档说明
3. **const 不拥有**：const 指针不拥有所有权

### 3.2 命名约定

| 函数前缀 | 含义 | 示例 |
|---------|------|------|
| `toxic_*_new()` | 创建并返回新对象 | `toxic_instance_new()` |
| `toxic_*_free()` | 释放对象 | `toxic_instance_free()` |
| `toxic_*_create()` | 创建（内部使用） | `toxic_config_create()` |
| `toxic_*_destroy()` | 销毁（内部使用） | `toxic_config_destroy()` |
| `toxic_*_get()` | 获取（不转移所有权） | `toxic_get_callbacks()` |
| `toxic_*_set()` | 设置（可能转移所有权） | `toxic_set_callbacks()` |

### 3.3 释放规则

```c
// ✅ 正确示例
ToxicInstance *toxic = toxic_instance_new(config);
// ... 使用 ...
toxic_instance_free(toxic);  // 释放

// ✅ 字符串处理
char *nick = toxic_instance_get_nick(toxic);
// ... 使用 ...
free(nick);  // 文档说明需要释放

// ✅ const 指针（不释放）
const ToxicCallbacks *cbs = toxic_get_callbacks(toxic);
// ... 使用 ...
// 不要释放 cbs
```

---

## 4. 线程安全设计

### 4.1 锁策略

- **单一主锁**：`ToxicInstance.lock` 保护所有共享数据
- **递归锁**：允许同一线程多次获取
- **锁状态跟踪**：`has_lock` 字段避免死锁

### 4.2 线程模型

```
主线程（应用层）          后台线程（libtoxic）
     |                          |
     | toxic_instance_run()     |
     |------------------------->|
     |                          | 主循环
     |                          | - tox_iterate()
     |                          | - do_tox_connection()
     |                          | - 触发回调
     |                          |
     | toxic_instance_stop()    |
     |------------------------->|
     |                          | 停止
```

### 4.3 回调执行

- **在主线程执行**：所有回调在 libtoxic 主线程中执行
- **应用层负责同步**：如果回调访问共享资源，应用层负责加锁
- **快速返回**：回调应尽快返回，避免阻塞主循环

---

## 5. API 使用示例

### 5.1 基础示例

```c
#include <libtoxic/toxic.h>
#include <stdio.h>

// 连接状态回调
void on_connection(ToxicInstance *tox, int status, void *user_data) {
    const char *status_str[] = {"断开", "TCP", "UDP"};
    printf("连接状态：%s\n", status_str[status]);
}

// 消息回调
void on_message(ToxicInstance *tox, uint32_t friend_num, 
                int type, const char *msg, time_t ts, void *user_data) {
    printf("收到消息：%s\n", msg);
}

int main(void) {
    // 配置
    ToxicConfig *config = toxic_config_default();
    config->data_path = strdup("my_profile.tox");
    
    // 创建实例
    ToxicInstance *tox = toxic_instance_new(config);
    if (!tox) {
        fprintf(stderr, "创建实例失败\n");
        return 1;
    }
    
    // 设置回调
    ToxicCallbacks cbs = {0};
    cbs.on_connection = on_connection;
    cbs.on_friend_message = on_message;
    toxic_set_callbacks(tox, &cbs);
    
    // 启动
    toxic_instance_run(tox);
    
    // 打印 Tox ID
    char tox_id[TOX_ADDRESS_SIZE * 2 + 1];
    toxic_instance_get_id(tox, tox_id);
    printf("Tox ID: %s\n", tox_id);
    
    // 运行（实际应用中使用事件循环）
    sleep(60);
    
    // 停止并清理
    toxic_instance_stop(tox);
    toxic_instance_join(tox);
    toxic_instance_free(tox);
    toxic_config_free(config);
    
    return 0;
}
```

---

*文档版本：0.1*
*最后更新：2026-03-14*
