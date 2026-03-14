/**
 * @file instance.h
 * @brief libtoxic 实例管理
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
#include <time.h>

#include "libtoxic/config.h"
#include "libtoxic/callbacks.h"
#include "libtoxic/friendlist.h"
#include "libtoxic/message_queue.h"
#include "libtoxic/file_transfer.h"
#include "libtoxic/group_chat.h"

#ifdef __cplusplus
extern "C" {
#endif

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
 */
typedef struct ToxicInstance {
    // === Tox 核心 ===
    
    /// Tox 实例指针
    Tox *tox;
    
    /// 运行状态
    bool running;
    
    /// 是否已停止
    bool stopped;
    
    /// 连接状态
    ToxicConnectionStatus connection_status;
    
    /// 上次 Bootstrap 时间
    time_t last_bootstrap_time;
    
    // === 配置 ===
    
    /// 配置指针（拥有所有权）
    ToxicConfig *config;
    
    /// 数据文件路径
    char *data_path;
    
    // === 数据管理 ===
    
    /// 好友列表
    FriendList *friends;
    
    /// 消息队列
    MessageQueue *message_queue;
    
    /// 文件传输管理器
    FileTransferManager *file_transfer;
    
    /// 群组聊天管理器
    GroupChatManager *group_chat;
    
    // === 回调系统 ===
    
    /// 回调函数集合
    ToxicCallbacks callbacks;
    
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
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_instance_get_id(ToxicInstance *instance, char *tox_id, size_t bufsize);

/**
 * @brief 获取昵称
 * 
 * @param instance 实例指针
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_instance_get_nick(ToxicInstance *instance, char *buffer, size_t bufsize);

/**
 * @brief 设置昵称
 * 
 * @param instance 实例指针
 * @param nick 新昵称
 * @return 0 成功，-1 失败
 */
int toxic_instance_set_nick(ToxicInstance *instance, const char *nick);

/**
 * @brief 获取状态消息
 * 
 * @param instance 实例指针
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_instance_get_status_message(ToxicInstance *instance, char *buffer, size_t bufsize);

/**
 * @brief 设置状态消息
 * 
 * @param instance 实例指针
 * @param message 新状态消息
 * @return 0 成功，-1 失败
 */
int toxic_instance_set_status_message(ToxicInstance *instance, const char *message);

/**
 * @brief 获取连接状态
 * 
 * @param instance 实例指针
 * @return 当前连接状态
 */
ToxicConnectionStatus toxic_instance_get_connection(ToxicInstance *instance);

/**
 * @brief 检查实例是否正在运行
 * 
 * @param instance 实例指针
 * @return true 正在运行
 */
bool toxic_instance_is_running(ToxicInstance *instance);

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

#ifdef __cplusplus
}
#endif

#endif // TOXIC_INSTANCE_H
