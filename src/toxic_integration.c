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
    if (!ctx) {
        return -1;
    }
    
    if (ctx->running && ctx->tox) {
        printf("⚠️  已经在运行中\n");
        return 0;
    }
    
    // 如果实例不存在，重新创建
    if (!ctx->tox) {
        printf("🔄 重新创建 Toxic 实例...\n");
        ctx->tox = toxic_instance_new(ctx->config);
        if (!ctx->tox) {
            fprintf(stderr, "错误：重新创建实例失败\n");
            return -1;
        }
        
        // 重新设置回调
        ToxicCallbacks cbs = {0};
        cbs.on_connection = on_connection_status;
        cbs.user_data = ctx;
        toxic_set_callbacks(ctx->tox, &cbs);
    }
    
    printf("🚀 开始连接 Tox 网络...\n");
    
    // 启动实例
    int ret = toxic_instance_run(ctx->tox);
    if (ret != 0) {
        fprintf(stderr, "错误：启动实例失败\n");
        return -1;
    }
    
    ctx->running = TRUE;
    
    // 等待连接（最多 5 秒）
    printf("⏳ 等待连接...\n");
    for (int i = 0; i < 50; i++) {
        ToxicConnectionStatus status = toxic_instance_get_connection(ctx->tox);
        if (status == TOXIC_CONN_UDP || status == TOXIC_CONN_TCP) {
            printf("✅ 连接成功！状态：%s\n", 
                   status == TOXIC_CONN_UDP ? "UDP" : "TCP");
            return 0;
        }
        g_usleep(100000);  // 100ms
    }
    
    printf("⚠️  连接超时，但后台仍在尝试连接\n");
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
        return;
    }
    
    printf("🔌 断开连接...\n");
    
    // 停止实例
    toxic_instance_stop(ctx->tox);
    toxic_instance_join(ctx->tox);
    
    // 释放实例（但不释放 config）
    toxic_instance_free(ctx->tox);
    ctx->tox = NULL;
    
    ctx->running = FALSE;
    ctx->connected = FALSE;
    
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
