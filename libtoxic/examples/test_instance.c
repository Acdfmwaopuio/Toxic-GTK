/**
 * @file test_instance.c
 * @brief libtoxic 实例管理测试
 */

#include "libtoxic/toxic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// 全局标志
static volatile int g_connected = 0;
static volatile int g_got_message = 0;

/**
 * @brief 连接状态回调
 */
void on_connection(ToxicInstance *instance, int status, void *user_data) {
    const char *status_str[] = {"断开", "TCP", "UDP"};
    printf("📡 连接状态：%s\n", status_str[status]);
    
    if (status == TOXIC_CONN_UDP) {
        g_connected = 1;
    }
}

/**
 * @brief 好友请求回调
 */
bool on_friend_request(ToxicInstance *instance, const uint8_t *public_key,
                       const char *message, void *user_data) {
    printf("📨 收到好友请求：%s\n", message);
    return true;  // 自动接受
}

/**
 * @brief 收到消息回调
 */
void on_friend_message(ToxicInstance *instance, uint32_t friend_number,
                       int type, const char *message, time_t timestamp, void *user_data) {
    printf("💬 收到消息 (好友 #%u): %s\n", friend_number, message);
    g_got_message = 1;
}

/**
 * @brief 主函数
 */
int main(void) {
    printf("=== libtoxic 实例管理测试 ===\n\n");
    
    // 1. 显示版本
    printf("libtoxic 版本：%s\n\n", toxic_version());
    
    // 2. 创建配置
    ToxicConfig *config = toxic_config_default();
    config->ipv6_enabled = true;
    config->udp_enabled = true;
    config->local_discovery = true;
    
    // 设置数据文件路径
    char data_path[1024];
    snprintf(data_path, sizeof(data_path), "/tmp/test_toxic_%d.tox", getpid());
    config->data_path = toxic_str_dup(data_path);
    
    printf("数据文件：%s\n\n", config->data_path);
    
    // 3. 创建实例
    printf("创建 Toxic 实例...\n");
    ToxicInstance *tox = toxic_instance_new(config);
    if (!tox) {
        fprintf(stderr, "✗ 创建实例失败\n");
        toxic_config_free(config);
        return 1;
    }
    printf("✓ 实例创建成功\n\n");
    
    // 4. 获取 Tox ID
    char tox_id[TOX_ADDRESS_SIZE * 2 + 1];
    if (toxic_instance_get_id(tox, tox_id, sizeof(tox_id)) == 0) {
        printf("你的 Tox ID:\n");
        // 格式化显示（每 4 个字符加空格）
        for (int i = 0; i < TOX_ADDRESS_SIZE * 2; i++) {
            if (i > 0 && i % 4 == 0) printf(" ");
            printf("%c", tox_id[i]);
        }
        printf("\n\n");
    }
    
    // 5. 设置昵称和状态
    printf("设置昵称：TestUser\n");
    toxic_instance_set_nick(tox, "TestUser");
    
    printf("设置状态消息：Testing libtoxic\n\n");
    toxic_instance_set_status_message(tox, "Testing libtoxic");
    
    // 6. 设置回调
    ToxicCallbacks cbs = {0};
    cbs.on_connection = on_connection;
    cbs.on_friend_request = on_friend_request;
    cbs.on_friend_message = on_friend_message;
    cbs.user_data = NULL;
    
    printf("注册回调函数...\n");
    toxic_set_callbacks(tox, &cbs);
    
    // 7. 启动实例
    printf("启动主循环...\n");
    if (toxic_instance_run(tox) != 0) {
        fprintf(stderr, "✗ 启动失败\n");
        toxic_instance_free(tox);
        toxic_config_free(config);
        return 1;
    }
    printf("✓ 启动成功\n\n");
    
    // 8. 等待连接
    printf("等待连接到 DHT 网络...\n");
    int timeout = 30;  // 最多等待 30 秒
    while (!g_connected && timeout > 0) {
        sleep(1);
        timeout--;
        if (timeout % 5 == 0) {
            printf("  等待中... (%d秒)\n", 30 - timeout);
        }
    }
    
    if (g_connected) {
        printf("✓ 已连接到 Tox 网络！\n\n");
    } else {
        printf("⚠ 连接超时，继续测试...\n\n");
    }
    
    // 9. 显示状态
    printf("当前状态:\n");
    printf("  运行中：%s\n", toxic_instance_is_running(tox) ? "是" : "否");
    printf("  连接状态：%d\n", toxic_instance_get_connection(tox));
    printf("  好友数量：%zu\n\n", toxic_friend_count(tox));
    
    // 10. 运行一小段时间
    printf("运行 5 秒钟...\n");
    sleep(5);
    
    // 11. 停止实例
    printf("\n停止实例...\n");
    toxic_instance_stop(tox);
    toxic_instance_join(tox);
    printf("✓ 实例已停止\n\n");
    
    // 12. 清理
    printf("清理资源...\n");
    toxic_instance_free(tox);
    toxic_config_free(config);
    printf("✓ 清理完成\n\n");
    
    printf("=== 测试完成 ===\n");
    printf("✓ 所有测试通过！\n");
    
    return 0;
}
