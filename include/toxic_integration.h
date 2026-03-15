/**
 * libtoxic 集成模块 - 头文件
 * 
 * 这个模块提供 toxic-gtk 与 libtoxic 的集成接口
 */

#ifndef TOXIC_INTEGRATION_H
#define TOXIC_INTEGRATION_H

#include <libtoxic/toxic.h>
#include <gtk/gtk.h>

/**
 * Toxic 集成上下文
 * 
 * 保存 libtoxic 实例和相关状态
 */
typedef struct {
    ToxicInstance *tox;           // libtoxic 实例
    ToxicConfig *config;          // 配置
    gboolean connected;           // 连接状态
    gboolean running;             // 运行状态
    char tox_id[TOX_ADDRESS_SIZE * 2 + 1];  // Tox ID 字符串
    GtkWidget *status_label;      // 状态标签（用于更新 UI）
    GtkWidget *connect_button;    // 连接按钮（用于更新状态）
} ToxicIntegration;

/**
 * 创建 Toxic 集成实例
 * 
 * @param status_label 状态栏标签（用于显示连接状态）
 * @param connect_button 连接按钮（用于更新按钮状态）
 * @return ToxicIntegration 指针，失败返回 NULL
 */
ToxicIntegration* toxic_integration_new(GtkWidget *status_label, GtkWidget *connect_button);

/**
 * 销毁 Toxic 集成实例
 * 
 * @param ctx ToxicIntegration 实例
 */
void toxic_integration_free(ToxicIntegration *ctx);

/**
 * 连接到 Tox 网络
 * 
 * @param ctx ToxicIntegration 实例
 * @return 0 成功，-1 失败
 */
int toxic_integration_connect(ToxicIntegration *ctx);

/**
 * 断开 Tox 网络
 * 
 * @param ctx ToxicIntegration 实例
 */
void toxic_integration_disconnect(ToxicIntegration *ctx);

/**
 * 获取连接状态
 * 
 * @param ctx ToxicIntegration 实例
 * @return TRUE 已连接，FALSE 未连接
 */
gboolean toxic_integration_is_connected(ToxicIntegration *ctx);

/**
 * 获取 Tox ID
 * 
 * @param ctx ToxicIntegration 实例
 * @return Tox ID 字符串（静态缓冲区）
 */
const char* toxic_integration_get_id(ToxicIntegration *ctx);

/**
 * 获取连接状态文本
 * 
 * @param ctx ToxicIntegration 实例
 * @return 状态文本（"未连接" / "TCP" / "UDP"）
 */
const char* toxic_integration_get_status_text(ToxicIntegration *ctx);

#endif // TOXIC_INTEGRATION_H

/**
 * 好友请求回调类型
 */
typedef void (*ToxicFriendRequestCallback)(ToxicIntegration *ctx, 
                                            const char *public_key_hex,
                                            const char *message,
                                            void *user_data);

/**
 * 设置好友请求回调
 */
void toxic_integration_on_friend_request(ToxicIntegration *ctx,
                                          ToxicFriendRequestCallback cb,
                                          void *user_data);

/**
 * 发送好友请求
 */
int toxic_integration_add_friend(ToxicIntegration *ctx, 
                                  const char *tox_id, 
                                  const char *message);

/**
 * 接受好友请求
 */
int toxic_integration_accept_friend(ToxicIntegration *ctx, 
                                     const char *public_key_hex);

/**
 * 拒绝好友请求
 */
int toxic_integration_reject_friend(ToxicIntegration *ctx, 
                                     const char *public_key_hex);

/**
 * 获取所有待处理的好友请求
 * 
 * @param ctx 集成实例
 * @param count 输出：请求数量
 * @return 请求数组（需要 g_free 释放），NULL 表示无请求
 */
typedef struct {
    char public_key_hex[128];  /**< 公钥（十六进制字符串） */
    char message[1024];        /**< 请求消息 */
    long timestamp;            /**< 时间戳 */
} ToxicFriendRequestInfo;

ToxicFriendRequestInfo* toxic_integration_get_friend_requests(ToxicIntegration *ctx, 
                                                               int *count);

/**
 * 获取好友列表
 */
typedef struct {
    uint32_t friend_number;
    char public_key_hex[128];
    char name[TOX_MAX_NAME_LENGTH];
    char status_message[TOX_MAX_STATUS_MESSAGE_LENGTH];
    gboolean online;
    int connection_status;
} ToxicFriendInfo;

ToxicFriendInfo* toxic_integration_get_friends(ToxicIntegration *ctx, int *count);
void toxic_integration_friends_free(ToxicFriendInfo *friends);
