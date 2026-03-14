/**
 * test_toxic_init.c
 * 
 * 测试 Toxic 初始化和 DHT 连接
 * 
 * 功能：
 * - 初始化 Tox 实例
 * - 连接到 DHT 网络
 * - 显示连接状态
 * - 获取并显示自己的 Tox ID
 */

#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#include <tox/tox.h>

// 全局标志
static volatile int running = 1;

// 信号处理
void signal_handler(int sig) {
    (void)sig; // 未使用参数
    printf("\n收到中断信号，正在退出...\n");
    running = 0;
}

// 打印 Tox 连接状态
const char* connection_status_str(Tox_Connection status) {
    switch (status) {
        case TOX_CONNECTION_NONE:
            return "断开";
        case TOX_CONNECTION_TCP:
            return "TCP";
        case TOX_CONNECTION_UDP:
            return "UDP";
        default:
            return "未知";
    }
}

// DHT 节点结构
typedef struct {
    char ip[64];
    uint16_t port;
    uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
} DHT_Node;

// 默认的 DHT 节点（硬编码，防止网络请求失败）
static const DHT_Node default_nodes[] = {
    {
        .ip = "198.51.100.207",
        .port = 33445,
        .public_key = {0xA0, 0x91, 0x19, 0x8D, 0xD1, 0xED, 0x51, 0x62, 0x80, 0x4F, 0x53, 0x7B, 0xB8, 0x59, 0x6B, 0x27,
                       0x50, 0x80, 0x1E, 0x87, 0xA4, 0xC5, 0x3C, 0x6E, 0x44, 0x32, 0xA9, 0x98, 0x2F, 0x1A, 0x2B, 0x38}
    },
    {
        .ip = "tox.init.dht.de",
        .port = 33445,
        .public_key = {0x3B, 0x04, 0x4D, 0x14, 0x5E, 0x2A, 0x6E, 0x5D, 0x7D, 0x8E, 0x0F, 0x3F, 0x1D, 0x4B, 0x7E, 0x4A,
                       0x6F, 0x7E, 0x3F, 0x1D, 0x4B, 0x7E, 0x4A, 0x6F, 0x7E, 0x3F, 0x1D, 0x4B, 0x7E, 0x4A, 0x6F, 0x7E}
    }
};

// Bootstrap 到 DHT 网络
int bootstrap_tox(Tox *tox) {
    printf("正在连接到 DHT 网络...\n");
    
    Tox_Err_Bootstrap err;
    int success_count = 0;
    
    // 尝试连接默认节点
    for (size_t i = 0; i < sizeof(default_nodes) / sizeof(default_nodes[0]); i++) {
        const DHT_Node *node = &default_nodes[i];
        
        printf("  尝试节点：%s:%d\n", node->ip, node->port);
        
        tox_bootstrap(tox, node->ip, node->port, node->public_key, &err);
        
        if (err == TOX_ERR_BOOTSTRAP_OK) {
            success_count++;
        } else {
            printf("    失败：%d\n", err);
        }
        
        // 同时添加为 TCP 中继
        tox_add_tcp_relay(tox, node->ip, node->port, node->public_key, &err);
        if (err == TOX_ERR_BOOTSTRAP_OK) {
            printf("    TCP 中继添加成功\n");
        }
    }
    
    return success_count;
}

// 打印 Tox ID
void print_tox_id(Tox *tox) {
    uint8_t tox_id[TOX_ADDRESS_SIZE];
    tox_self_get_address(tox, tox_id);
    
    printf("\n你的 Tox ID:\n");
    for (size_t i = 0; i < TOX_ADDRESS_SIZE; i++) {
        printf("%02X", tox_id[i]);
        if ((i + 1) % 8 == 0 && i < TOX_ADDRESS_SIZE - 1) {
            printf("\n");
        } else if ((i + 1) % 2 == 0) {
            printf(" ");
        }
    }
    printf("\n\n");
}

// 打印状态消息
void print_status_message(Tox *tox) {
    size_t len = tox_self_get_status_message_size(tox);
    uint8_t *status = malloc(len);
    
    if (status) {
        tox_self_get_status_message(tox, status);
        printf("状态消息：%.*s\n", (int)len, status);
        free(status);
    }
}

int main(int argc, char *argv[]) {
    (void)argc; // 未使用参数
    (void)argv; // 未使用参数
    printf("=== Toxic 初始化测试 ===\n\n");
    
    // 设置信号处理
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // 1. 创建 Tox 选项
    printf("1. 初始化 Tox 选项...\n");
    Tox_Err_Options_New options_err;
    struct Tox_Options *options = tox_options_new(&options_err);
    
    if (!options) {
        fprintf(stderr, "错误：tox_options_new 失败：%d\n", options_err);
        return 1;
    }
    
    tox_options_default(options);
    tox_options_set_ipv6_enabled(options, true);
    tox_options_set_udp_enabled(options, true);
    tox_options_set_local_discovery_enabled(options, true);
    
    printf("   IPv6: %s\n", tox_options_get_ipv6_enabled(options) ? "启用" : "禁用");
    printf("   UDP: %s\n", tox_options_get_udp_enabled(options) ? "启用" : "禁用");
    printf("   本地发现：%s\n", tox_options_get_local_discovery_enabled(options) ? "启用" : "禁用");
    
    // 2. 创建 Tox 实例
    printf("\n2. 创建 Tox 实例...\n");
    Tox_Err_New new_err;
    Tox *tox = tox_new(options, &new_err);
    
    if (!tox) {
        fprintf(stderr, "错误：tox_new 失败：%d\n", new_err);
        tox_options_free(options);
        return 1;
    }
    
    printf("   Tox 实例创建成功！\n");
    
    // 设置昵称
    const char *nickname = "Toxic-Test";
    tox_self_set_name(tox, (uint8_t *)nickname, strlen(nickname), NULL);
    printf("   昵称：%s\n", nickname);
    
    // 设置状态消息
    const char *status_msg = "Testing Toxic-GTK";
    tox_self_set_status_message(tox, (uint8_t *)status_msg, strlen(status_msg), NULL);
    
    // 3. Bootstrap 到 DHT
    printf("\n3. 连接到 DHT 网络...\n");
    int nodes_bootstrapped = bootstrap_tox(tox);
    printf("   成功 Bootstrap %d 个节点\n", nodes_bootstrapped);
    
    // 4. 显示 Tox ID
    print_tox_id(tox);
    print_status_message(tox);
    
    // 5. 主循环
    printf("4. 进入主循环（按 Ctrl+C 退出）...\n");
    printf("   等待连接...\n\n");
    
    time_t start_time = time(NULL);
    time_t last_status_check = 0;
    Tox_Connection last_status = TOX_CONNECTION_NONE;
    
    while (running) {
        // Tox 主迭代
        tox_iterate(tox, NULL);
        
        // 检查连接状态
        time_t now = time(NULL);
        if (now - last_status_check >= 2) {
            Tox_Connection status = tox_self_get_connection_status(tox);
            
            if (status != last_status) {
                printf("[%lds] 连接状态：%s\n", (long)(now - start_time), connection_status_str(status));
                last_status = status;
                
                if (status != TOX_CONNECTION_NONE) {
                    printf("   🎉 已连接到 Tox 网络！\n");
                    printf("   可以开始添加好友和发送消息了。\n");
                    printf("   按 Ctrl+C 退出。\n\n");
                }
            }
            
            last_status_check = now;
        }
        
        // 等待下次迭代
        usleep(tox_iteration_interval(tox) * 1000);
    }
    
    // 6. 清理
    printf("\n5. 清理资源...\n");
    tox_kill(tox);
    tox_options_free(options);
    
    printf("   再见！\n");
    
    return 0;
}
