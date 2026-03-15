/**
 * libtoxic 集成模块 - 实现
 * 
 * 这个模块实现了 toxic-gtk 与 libtoxic 的集成
 */

#include "toxic_integration.h"
#include <stdio.h>
#include <string.h>

/**
 * 连接状态回调
 */
static void on_connection_status(ToxicInstance *instance, int status, void *user_data) {
    (void)instance;  // 未使用参数
    ToxicIntegration *ctx = (ToxicIntegration *)user_data;
    const char *status_text[] = {"未连接", "TCP", "UDP"};
    
    printf("📡 连接状态：%s\n", status_text[status]);
    
    // 更新 UI 状态标签
    if (ctx->status_label) {
        char text[64];
        snprintf(text, sizeof(text), "🌐 %s", status_text[status]);
        gtk_label_set_text(GTK_LABEL(ctx->status_label), text);
    }
    
    // 如果已连接，更新状态
    if (status == TOXIC_CONN_UDP || status == TOXIC_CONN_TCP) {
        ctx->connected = TRUE;
    }
}

/**
 * 创建 Toxic 集成实例
 */
ToxicIntegration* toxic_integration_new(GtkWidget *status_label, GtkWidget *connect_button) {
    ToxicIntegration *ctx = calloc(1, sizeof(ToxicIntegration));
    if (!ctx) {
        fprintf(stderr, "错误：内存分配失败\n");
        return NULL;
    }
    
    ctx->status_label = status_label;
    ctx->connect_button = connect_button;
    ctx->connected = FALSE;
    ctx->running = FALSE;
    
    // 创建配置
    ctx->config = toxic_config_default();
    if (!ctx->config) {
        fprintf(stderr, "错误：创建配置失败\n");
        free(ctx);
        return NULL;
    }
    
    // 设置数据文件路径（使用默认路径）
    ctx->config->data_path = g_build_filename(g_get_user_data_dir(), "toxic-gtk", "profile.tox", NULL);
    printf("💾 数据文件路径：%s\n", ctx->config->data_path);
    
    // 创建实例
    ctx->tox = toxic_instance_new(ctx->config);
    if (!ctx->tox) {
        fprintf(stderr, "错误：创建 Toxic 实例失败\n");
        g_free(ctx->config->data_path);
        toxic_config_free(ctx->config);
        free(ctx);
        return NULL;
    }
    
    // 设置回调
    ToxicCallbacks cbs = {0};
    cbs.on_connection = on_connection_status;
    cbs.user_data = ctx;
    toxic_set_callbacks(ctx->tox, &cbs);
    
    // 获取 Tox ID
    toxic_instance_get_id(ctx->tox, ctx->tox_id, sizeof(ctx->tox_id));
    printf("✅ Tox ID: %s\n", ctx->tox_id);
    
    return ctx;
}

/**
 * 销毁 Toxic 集成实例
 */
void toxic_integration_free(ToxicIntegration *ctx) {
    if (!ctx) return;
    
    // 停止实例
    if (ctx->running) {
        toxic_instance_stop(ctx->tox);
        toxic_instance_join(ctx->tox);
    }
    
    // 释放资源
    toxic_instance_free(ctx->tox);
    toxic_config_free(ctx->config);
    free(ctx);
}

/**
 * 连接到 Tox 网络
 */
int toxic_integration_connect(ToxicIntegration *ctx) {
    if (!ctx || !ctx->tox) {
        return -1;
    }
    
    // 检查是否已经在运行
    if (ctx->running) {
        printf("⚠️  已经在运行中，先同步状态...\n");
        
        // 检查底层实例状态
        ToxicInstance *instance = ctx->tox;
        toxic_instance_lock(instance);
        bool instance_running = instance->running;
        toxic_instance_unlock(instance);
        
        if (!instance_running) {
            // 底层已停止，但上层标志未清除 - 修复状态不一致
            printf("🔧 检测到状态不一致，修复中...\n");
            ctx->running = FALSE;
            ctx->connected = FALSE;
        } else {
            // 真的在运行
            printf("ℹ️  Tox 实例已在运行\n");
            return 0;
        }
    }
    
    printf("🚀 开始连接 Tox 网络...\n");
    
    // 启动实例
    int ret = toxic_instance_run(ctx->tox);
    if (ret != 0) {
        fprintf(stderr, "错误：启动实例失败\n");
        return -1;
    }
    
    ctx->running = TRUE;
    
    // 等待连接（最多 20 秒）
    printf("⏳ 等待连接...\n");
    for (int i = 0; i < 200; i++) {
        ToxicConnectionStatus status = toxic_instance_get_connection(ctx->tox);
        if (status == TOXIC_CONN_UDP || status == TOXIC_CONN_TCP) {
            printf("✅ 连接成功！状态：%s\n", 
                   status == TOXIC_CONN_UDP ? "UDP" : "TCP");
            ctx->connected = TRUE;
            return 0;
        }
        g_usleep(100000);  // 100ms
    }
    
    printf("⚠️  连接超时（20 秒），但后台仍在尝试连接\n");
    ctx->connected = FALSE;  // 标记为未完全连接
    return 0;
}

/**
 * 断开 Tox 网络
 */
void toxic_integration_disconnect(ToxicIntegration *ctx) {
    if (!ctx || !ctx->tox) {
        return;
    }
    
    if (!ctx->running) {
        printf("⚠️  实例未运行\n");
        ctx->connected = FALSE;  // 同步状态
        return;
    }
    
    printf("🔌 断开连接...\n");
    
    // 先清除标志，防止重复操作
    ctx->running = FALSE;
    ctx->connected = FALSE;
    
    // 停止实例
    toxic_instance_stop(ctx->tox);
    
    // 等待线程结束（非阻塞检查）
    toxic_instance_join(ctx->tox);
    
    // 确保底层状态也清除
    ToxicInstance *instance = ctx->tox;
    if (instance) {
        toxic_instance_lock(instance);
        instance->running = false;
        instance->stopped = true;
        toxic_instance_unlock(instance);
    }
    
    // 更新 UI
    if (ctx->status_label) {
        gtk_label_set_text(GTK_LABEL(ctx->status_label), "🌐 未连接");
    }
    
    printf("✅ 已断开\n");
}

/**
 * 获取连接状态
 */
gboolean toxic_integration_is_connected(ToxicIntegration *ctx) {
    if (!ctx) {
        return FALSE;
    }
    
    // 使用 running 标志判断，而不是底层 Tox 状态
    // 因为断开后 Tox 状态可能不会立即更新
    return ctx->running && ctx->connected;
}

/**
 * 获取 Tox ID
 */
const char* toxic_integration_get_id(ToxicIntegration *ctx) {
    if (!ctx) {
        return "未知";
    }
    return ctx->tox_id;
}

/**
 * 获取连接状态文本
 */
const char* toxic_integration_get_status_text(ToxicIntegration *ctx) {
    if (!ctx || !ctx->tox) {
        return "未连接";
    }
    
    ToxicConnectionStatus status = toxic_instance_get_connection(ctx->tox);
    const char *status_text[] = {"未连接", "TCP", "UDP"};
    
    return status_text[status];
}

/* ============ 好友请求功能 ============ */

static ToxicFriendRequestCallback g_friend_request_cb = NULL;
static void *g_friend_request_user_data = NULL;

/**
 * libtoxic 好友请求回调
 */
static bool on_friend_request_libtoxic(ToxicInstance *instance, 
                                        const uint8_t *public_key,
                                        const char *message,
                                        void *user_data) {
    (void)instance;
    
    ToxicIntegration *ctx = (ToxicIntegration*)user_data;
    
    // 转换为十六进制字符串
    char pk_hex[128];
    for (int i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
        sprintf(&pk_hex[i*2], "%02X", public_key[i]);
    }
    
    // 调用上层回调
    if (g_friend_request_cb) {
        g_friend_request_cb(ctx, pk_hex, message, g_friend_request_user_data);
    }
    
    // 默认不接受（让 UI 来决定）
    return false;
}

void toxic_integration_on_friend_request(ToxicIntegration *ctx,
                                          ToxicFriendRequestCallback cb,
                                          void *user_data) {
    if (!ctx || !ctx->tox) return;
    
    g_friend_request_cb = cb;
    g_friend_request_user_data = user_data;
    
    // 注册到 libtoxic
    ToxicCallbacks cbs = {0};
    cbs.on_friend_request = on_friend_request_libtoxic;
    cbs.user_data = ctx;
    toxic_set_callbacks(ctx->tox, &cbs);
}

int toxic_integration_add_friend(ToxicIntegration *ctx, 
                                  const char *tox_id, 
                                  const char *message) {
    if (!ctx || !ctx->tox || !tox_id) {
        return -1;
    }
    
    // 解析 Tox ID（76 字符十六进制）
    uint8_t id[TOX_ADDRESS_SIZE];
    if (toxic_parse_id(tox_id, id) != 0) {
        fprintf(stderr, "❌ 无效的 Tox ID\n");
        return -1;
    }
    
    // 提取公钥（前 64 字符 = 32 字节）
    uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
    memcpy(public_key, id, TOX_PUBLIC_KEY_SIZE);
    
    // 发送好友请求（带消息）
    Tox_Err_Friend_Add err;
    uint32_t friend_num = tox_friend_add(ctx->tox->tox, 
                                          public_key,
                                          (const uint8_t*)(message ? message : "Hi"),
                                          message ? strlen(message) : 2,
                                          &err);
    
    if (err != TOX_ERR_FRIEND_ADD_OK) {
        fprintf(stderr, "❌ 发送好友请求失败：%d\n", err);
        return -1;
    }
    
    printf("✅ 已发送好友请求 (friend_number=%u)\n", friend_num);
    return (int)friend_num;
}

int toxic_integration_accept_friend(ToxicIntegration *ctx, 
                                     const char *public_key_hex) {
    if (!ctx || !ctx->tox || !public_key_hex) {
        return -1;
    }
    
    // 解析公钥
    uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
    for (int i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
        unsigned int byte;
        if (sscanf(&public_key_hex[i*2], "%2x", &byte) != 1) {
            return -1;
        }
        public_key[i] = (uint8_t)byte;
    }
    
    return toxic_friend_accept(ctx->tox, public_key);
}

int toxic_integration_reject_friend(ToxicIntegration *ctx, 
                                     const char *public_key_hex) {
    if (!ctx || !ctx->tox || !public_key_hex) {
        return -1;
    }
    
    // 解析公钥
    uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
    for (int i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
        unsigned int byte;
        if (sscanf(&public_key_hex[i*2], "%2x", &byte) != 1) {
            return -1;
        }
        public_key[i] = (uint8_t)byte;
    }
    
    return toxic_friend_reject(ctx->tox, public_key);
}

ToxicFriendRequestInfo* toxic_integration_get_friend_requests(ToxicIntegration *ctx, 
                                                               int *count) {
    if (!ctx || !count) {
        return NULL;
    }
    
    size_t req_count;
    FriendRequest *requests = toxic_friend_requests_get_all(ctx->tox, &req_count);
    
    if (!requests || req_count == 0) {
        *count = 0;
        return NULL;
    }
    
    // 转换为 GTK 友好的格式
    ToxicFriendRequestInfo *result = g_new(ToxicFriendRequestInfo, req_count);
    
    for (size_t i = 0; i < req_count; i++) {
        // 公钥转十六进制
        for (int j = 0; j < TOX_PUBLIC_KEY_SIZE; j++) {
            sprintf(&result[i].public_key_hex[j*2], "%02X", requests[i].public_key[j]);
        }
        strncpy(result[i].message, requests[i].message, sizeof(result[i].message));
        result[i].timestamp = requests[i].timestamp;
    }
    
    free(requests);
    *count = (int)req_count;
    
    return result;
}

/* ============ 好友列表 API ============ */

ToxicFriendInfo* toxic_integration_get_friends(ToxicIntegration *ctx, int *count) {
    if (!ctx || !ctx->tox || !count) {
        return NULL;
    }
    
    size_t lib_count;
    FriendInfo *lib_friends = toxic_friend_get_info_list(ctx->tox, &lib_count);
    
    if (!lib_friends || lib_count == 0) {
        *count = 0;
        return NULL;
    }
    
    // 转换为 GTK 友好的格式
    ToxicFriendInfo *friends = g_new(ToxicFriendInfo, lib_count);
    
    for (size_t i = 0; i < lib_count; i++) {
        friends[i].friend_number = lib_friends[i].friend_number;
        
        // 公钥转十六进制
        for (int j = 0; j < TOX_PUBLIC_KEY_SIZE; j++) {
            sprintf(&friends[i].public_key_hex[j*2], "%02X", lib_friends[i].public_key[j]);
        }
        
        strncpy(friends[i].name, lib_friends[i].name, sizeof(friends[i].name));
        strncpy(friends[i].status_message, lib_friends[i].status_message, sizeof(friends[i].status_message));
        friends[i].online = lib_friends[i].online;
        friends[i].connection_status = lib_friends[i].connection_status;
    }
    
    toxic_friend_list_free(lib_friends);
    *count = (int)lib_count;
    
    return friends;
}

void toxic_integration_friends_free(ToxicFriendInfo *friends) {
    if (friends) {
        g_free(friends);
    }
}
