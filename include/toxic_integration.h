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
