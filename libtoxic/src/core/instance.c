/**
 * @file instance.c
 * @brief libtoxic 实例管理实现
 */

#include "libtoxic/instance.h"
#include "libtoxic/misc_tools.h"
#include "libtoxic/paths.h"
#include "libtoxic/friendlist.h"
#include "libtoxic/message_queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

// 内部函数声明
static void *toxic_main_loop(void *data);
static void on_tox_connection(Tox *tox, Tox_Connection connection_status, void *user_data);
static void on_tox_friend_request(Tox *tox, const uint8_t *public_key, 
                                   const uint8_t *message, size_t length, 
                                   void *user_data);
static void on_tox_friend_message(Tox *tox, uint32_t friend_number, 
                                   Tox_Message_Type type,
                                   const uint8_t *message, size_t length,
                                   void *user_data);
static void on_tox_friend_status(Tox *tox, uint32_t friend_number, 
                                  Tox_User_Status status, void *user_data);
static void on_tox_friend_connection(Tox *tox, uint32_t friend_number,
                                      Tox_Connection connection_status,
                                      void *user_data);

/**
 * @brief 创建新的 Toxic 实例
 */
ToxicInstance *toxic_instance_new(const ToxicConfig *config) {
    // 分配内存
    ToxicInstance *instance = (ToxicInstance *)calloc(1, sizeof(ToxicInstance));
    if (!instance) {
        return NULL;
    }
    
    // 初始化锁
    pthread_mutex_init(&instance->lock, NULL);
    instance->has_lock = false;
    
    // 复制配置
    if (config) {
        instance->config = toxic_config_default();
        if (!instance->config) {
            free(instance);
            return NULL;
        }
        toxic_config_copy(instance->config, config);
    } else {
        instance->config = toxic_config_default();
        if (!instance->config) {
            free(instance);
            return NULL;
        }
    }
    
    // 设置数据文件路径
    if (instance->config->data_path) {
        instance->data_path = toxic_str_dup(instance->config->data_path);
    } else {
        // 使用默认路径
        char data_dir[1024];
        if (toxic_paths_get_data_dir(data_dir, sizeof(data_dir)) == 0) {
            char default_path[1024];
            toxic_paths_join(data_dir, "profile.tox", default_path, sizeof(default_path));
            instance->data_path = toxic_str_dup(default_path);
        }
    }
    
    // 初始化 Tox 选项
    Tox_Err_Options_New options_err;
    struct Tox_Options *tox_opts = tox_options_new(&options_err);
    if (!tox_opts) {
        toxic_config_free(instance->config);
        free(instance->data_path);
        free(instance);
        return NULL;
    }
    
    // 配置 Tox 选项
    tox_options_default(tox_opts);
    tox_options_set_ipv6_enabled(tox_opts, instance->config->ipv6_enabled);
    tox_options_set_udp_enabled(tox_opts, instance->config->udp_enabled);
    tox_options_set_local_discovery_enabled(tox_opts, instance->config->local_discovery);
    
    if (instance->config->tcp_only) {
        tox_options_set_tcp_port(tox_opts, instance->config->tcp_port > 0 ? 
                                  instance->config->tcp_port : 33445);
    }
    
    // 加载已有数据文件
    if (instance->data_path && toxic_paths_exists(instance->data_path)) {
        FILE *f = fopen(instance->data_path, "rb");
        if (f) {
            fseek(f, 0, SEEK_END);
            long size = ftell(f);
            fseek(f, 0, SEEK_SET);
            
            uint8_t *data = (uint8_t *)malloc(size);
            if (data) {
                fread(data, 1, size, f);
                tox_options_set_savedata_data(tox_opts, data, size);
                tox_options_set_savedata_type(tox_opts, TOX_SAVEDATA_TYPE_TOX_SAVE);
            }
            fclose(f);
        }
    }
    
    // 创建 Tox 实例
    Tox_Err_New new_err;
    instance->tox = tox_new(tox_opts, &new_err);
    if (!instance->tox) {
        // 尝试不使用保存的数据
        tox_options_set_savedata_type(tox_opts, TOX_SAVEDATA_TYPE_NONE);
        instance->tox = tox_new(tox_opts, &new_err);
        if (!instance->tox) {
            tox_options_free(tox_opts);
            toxic_config_free(instance->config);
            free(instance->data_path);
            free(instance);
            return NULL;
        }
    }
    
    tox_options_free(tox_opts);
    
    // 注册 Tox 回调
    tox_callback_self_connection_status(instance->tox, on_tox_connection);
    tox_callback_friend_request(instance->tox, on_tox_friend_request);
    tox_callback_friend_message(instance->tox, on_tox_friend_message);
    tox_callback_friend_status(instance->tox, on_tox_friend_status);
    tox_callback_friend_connection_status(instance->tox, on_tox_friend_connection);
    
    // 初始化状态
    instance->running = false;
    instance->stopped = false;
    instance->connection_status = TOXIC_CONN_NONE;
    instance->last_bootstrap_time = 0;
    
    // 创建好友列表
    instance->friends = friendlist_new(16);
    
    // 创建消息队列
    instance->message_queue = message_queue_new(1000);  // 最多 1000 条消息
    
    // 创建文件传输管理器
    instance->file_transfer = file_transfer_manager_new(32);  // 最多 32 个并发传输
    
    // 创建群组聊天管理器
    instance->group_chat = group_chat_manager_new(16);  // 最多 16 个群组
    
    return instance;
}

/**
 * @brief 销毁 Toxic 实例
 */
void toxic_instance_free(ToxicInstance *instance) {
    if (!instance) {
        return;
    }
    
    // 停止运行
    if (instance->running) {
        toxic_instance_stop(instance);
        toxic_instance_join(instance);
    }
    
    // 保存数据
    if (instance->tox && instance->data_path) {
        size_t size = tox_get_savedata_size(instance->tox);
        uint8_t *data = (uint8_t *)malloc(size);
        if (data) {
            tox_get_savedata(instance->tox, data);
            
            // 创建父目录
            char parent[1024];
            if (toxic_paths_get_parent(instance->data_path, parent, sizeof(parent)) == 0) {
                toxic_paths_mkdir_recursive(parent, 0755);
            }
            
            FILE *f = fopen(instance->data_path, "wb");
            if (f) {
                fwrite(data, 1, size, f);
                fclose(f);
            }
            free(data);
        }
    }
    
    // 销毁 Tox 实例
    if (instance->tox) {
        tox_kill(instance->tox);
    }
    
    // 清理资源
    if (instance->friends) {
        friendlist_free(instance->friends);
    }
    if (instance->message_queue) {
        message_queue_free(instance->message_queue);
    }
    if (instance->file_transfer) {
        file_transfer_manager_free(instance->file_transfer);
    }
    if (instance->group_chat) {
        group_chat_manager_free(instance->group_chat);
    }
    
    toxic_config_free(instance->config);
    free(instance->data_path);
    pthread_mutex_destroy(&instance->lock);
    free(instance);
}

/**
 * @brief 启动主循环
 */
int toxic_instance_run(ToxicInstance *instance) {
    if (!instance) {
        return -1;
    }
    
    toxic_instance_lock(instance);
    
    if (instance->running) {
        toxic_instance_unlock(instance);
        return -1;  // 已经在运行
    }
    
    instance->running = true;
    instance->stopped = false;
    
    toxic_instance_unlock(instance);
    
    // 创建主线程
    int ret = pthread_create(&instance->main_thread, NULL, 
                             toxic_main_loop, instance);
    if (ret != 0) {
        instance->running = false;
        return -1;
    }
    
    return 0;
}

/**
 * @brief 停止主循环
 */
void toxic_instance_stop(ToxicInstance *instance) {
    if (!instance) {
        return;
    }
    
    toxic_instance_lock(instance);
    instance->stopped = true;
    toxic_instance_unlock(instance);
}

/**
 * @brief 等待主循环结束
 */
int toxic_instance_join(ToxicInstance *instance) {
    if (!instance) {
        return -1;
    }
    
    return pthread_join(instance->main_thread, NULL);
}

/**
 * @brief 主循环实现
 */
static void *toxic_main_loop(void *data) {
    ToxicInstance *instance = (ToxicInstance *)data;
    
    while (!instance->stopped) {
        // Tox 主迭代
        tox_iterate(instance->tox, instance);
        
        // DHT Bootstrap（每 5 秒一次）
        time_t now = time(NULL);
        if (now - instance->last_bootstrap_time > 5) {
            // Bootstrap 到 DHT 网络
            // 使用硬编码的 DHT 节点
            const char *bootstrap_nodes[] = {
                "tox.init.dht.de",
                "tox.biribiri.org",
                "tox.zodiaclabs.org",
            };
            const uint16_t bootstrap_port = 33445;
            const char *bootstrap_key = "0B3C76D92B33A4F2BBC9C77AD8A2BF987E058A671533B7845523F47370CCFD01";
            
            uint8_t pk[TOX_PUBLIC_KEY_SIZE];
            if (toxic_parse_id(bootstrap_key, pk) == 0) {
                Tox_Err_Bootstrap err;
                tox_bootstrap(instance->tox, bootstrap_nodes[0], bootstrap_port, pk, &err);
            }
            
            instance->last_bootstrap_time = now;
        }
        
        // 获取迭代间隔
        uint32_t interval = tox_iteration_interval(instance->tox);
        usleep(interval * 1000);
    }
    
    return NULL;
}

/**
 * @brief 获取 Tox ID
 */
int toxic_instance_get_id(ToxicInstance *instance, char *tox_id, size_t bufsize) {
    if (!instance || !instance->tox || !tox_id) {
        return -1;
    }
    
    if (bufsize < TOX_ADDRESS_SIZE * 2 + 1) {
        return -1;
    }
    
    uint8_t id[TOX_ADDRESS_SIZE];
    tox_self_get_address(instance->tox, id);
    
    return toxic_format_id(id, tox_id, bufsize);
}

/**
 * @brief 获取昵称
 */
int toxic_instance_get_nick(ToxicInstance *instance, char *buffer, size_t bufsize) {
    if (!instance || !instance->tox || !buffer) {
        return -1;
    }
    
    size_t size = tox_self_get_name_size(instance->tox);
    if (size >= bufsize) {
        size = bufsize - 1;
    }
    
    tox_self_get_name(instance->tox, (uint8_t *)buffer);
    buffer[size] = '\0';
    
    return 0;
}

/**
 * @brief 设置昵称
 */
int toxic_instance_set_nick(ToxicInstance *instance, const char *nick) {
    if (!instance || !instance->tox || !nick) {
        return -1;
    }
    
    Tox_Err_Set_Info err;
    tox_self_set_name(instance->tox, (const uint8_t *)nick, strlen(nick), &err);
    
    return (err == TOX_ERR_SET_INFO_OK) ? 0 : -1;
}

/**
 * @brief 获取状态消息
 */
int toxic_instance_get_status_message(ToxicInstance *instance, char *buffer, size_t bufsize) {
    if (!instance || !instance->tox || !buffer) {
        return -1;
    }
    
    size_t size = tox_self_get_status_message_size(instance->tox);
    if (size >= bufsize) {
        size = bufsize - 1;
    }
    
    tox_self_get_status_message(instance->tox, (uint8_t *)buffer);
    buffer[size] = '\0';
    
    return 0;
}

/**
 * @brief 设置状态消息
 */
int toxic_instance_set_status_message(ToxicInstance *instance, const char *message) {
    if (!instance || !instance->tox || !message) {
        return -1;
    }
    
    Tox_Err_Set_Info err;
    tox_self_set_status_message(instance->tox, (const uint8_t *)message, 
                                 strlen(message), &err);
    
    return (err == TOX_ERR_SET_INFO_OK) ? 0 : -1;
}

/**
 * @brief 获取连接状态
 */
ToxicConnectionStatus toxic_instance_get_connection(ToxicInstance *instance) {
    if (!instance) {
        return TOXIC_CONN_NONE;
    }
    return instance->connection_status;
}

/**
 * @brief 检查实例是否正在运行
 */
bool toxic_instance_is_running(ToxicInstance *instance) {
    if (!instance) {
        return false;
    }
    return instance->running && !instance->stopped;
}

// === 线程安全辅助函数 ===

void toxic_instance_lock(ToxicInstance *instance) {
    if (!instance) {
        return;
    }
    pthread_mutex_lock(&instance->lock);
    instance->has_lock = true;
}

void toxic_instance_unlock(ToxicInstance *instance) {
    if (!instance) {
        return;
    }
    instance->has_lock = false;
    pthread_mutex_unlock(&instance->lock);
}

bool toxic_instance_has_lock(ToxicInstance *instance) {
    if (!instance) {
        return false;
    }
    return instance->has_lock;
}

// === Tox 回调实现 ===

static void on_tox_connection(Tox *tox, Tox_Connection connection_status, void *user_data) {
    ToxicInstance *instance = (ToxicInstance *)user_data;
    
    // 更新连接状态
    instance->connection_status = (ToxicConnectionStatus)connection_status;
    
    // 触发回调
    if (instance->callbacks.on_connection) {
        instance->callbacks.on_connection(instance, connection_status, 
                                           instance->callbacks.user_data);
    }
}

static void on_tox_friend_request(Tox *tox, const uint8_t *public_key, 
                                   const uint8_t *message, size_t length, 
                                   void *user_data) {
    ToxicInstance *instance = (ToxicInstance *)user_data;
    
    // 转换为 C 字符串
    char *msg = (char *)malloc(length + 1);
    if (msg) {
        memcpy(msg, message, length);
        msg[length] = '\0';
    }
    
    // 触发回调
    if (instance->callbacks.on_friend_request) {
        bool accept = instance->callbacks.on_friend_request(instance, public_key, 
                                                             msg ? msg : "",
                                                             instance->callbacks.user_data);
        if (accept) {
            Tox_Err_Friend_Add err;
            tox_friend_add_norequest(tox, public_key, &err);
        }
    }
    
    if (msg) free(msg);
}

static void on_tox_friend_message(Tox *tox, uint32_t friend_number, 
                                   Tox_Message_Type type,
                                   const uint8_t *message, size_t length,
                                   void *user_data) {
    ToxicInstance *instance = (ToxicInstance *)user_data;
    
    // 转换为 C 字符串
    char *msg = (char *)malloc(length + 1);
    if (msg) {
        memcpy(msg, message, length);
        msg[length] = '\0';
        
        // 触发回调
        if (instance->callbacks.on_friend_message) {
            instance->callbacks.on_friend_message(instance, friend_number, 
                                                   type, msg, 
                                                   toxic_get_time(),
                                                   instance->callbacks.user_data);
        }
        free(msg);
    }
}

static void on_tox_friend_status(Tox *tox, uint32_t friend_number, 
                                  Tox_User_Status status, void *user_data) {
    ToxicInstance *instance = (ToxicInstance *)user_data;
    
    if (instance->callbacks.on_friend_status) {
        instance->callbacks.on_friend_status(instance, friend_number, 
                                              status, 
                                              instance->callbacks.user_data);
    }
}

static void on_tox_friend_connection(Tox *tox, uint32_t friend_number,
                                      Tox_Connection connection_status,
                                      void *user_data) {
    ToxicInstance *instance = (ToxicInstance *)user_data;
    
    // 更新好友列表
    friendlist_update_connection(instance->friends, friend_number, connection_status);
    
    // 触发回调
    if (instance->callbacks.on_friend_connection) {
        instance->callbacks.on_friend_connection(instance, friend_number, 
                                                  connection_status,
                                                  instance->callbacks.user_data);
    }
}
