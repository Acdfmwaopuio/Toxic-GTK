/**
 * test_toxic_api.c
 * 
 * 测试 Toxic 原生 C API
 * 
 * 功能：
 * - 完整初始化 Toxic 实例（包括 ncurses）
 * - 使用 Toxic API 获取好友列表
 * - 使用 Toxic API 发送消息
 * - 使用 Toxic API 执行命令
 */

#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <ncurses.h>

#include <tox/tox.h>

// Toxic 核心头文件
#include "toxic.h"
#include "api.h"
#include "bootstrap.h"
#include "friendlist.h"
#include "windows.h"
#include "settings.h"
#include "configdir.h"
#include "paths.h"
#include "init_queue.h"
#include "execute.h"

// 全局标志
static volatile int running = 1;

// 信号处理
void signal_handler(int sig) {
    (void)sig;
    printf("\n收到中断信号，正在退出...\n");
    running = 0;
}

// 打印连接状态
const char* connection_status_str(Tox_Connection status) {
    switch (status) {
        case TOX_CONNECTION_NONE: return "断开";
        case TOX_CONNECTION_TCP: return "TCP";
        case TOX_CONNECTION_UDP: return "UDP";
        default: return "未知";
    }
}

// 打印好友列表（使用 Toxic API）
void print_friends_list(void) {
    printf("\n=== 好友列表 ===\n");
    
    FriendsList friends = api_get_friendslist();
    
    if (friends.num_friends == 0) {
        printf("  暂无好友\n");
        return;
    }
    
    printf("好友总数：%zu (在线：%zu)\n\n", friends.num_friends, friends.num_online);
    
    for (size_t i = 0; i < friends.num_friends; i++) {
        uint32_t idx = friends.index[i];
        ToxicFriend *f = &friends.list[idx];
        
        const char *status_str = "离线";
        if (f->connection_status == TOX_CONNECTION_TCP) {
            status_str = "TCP";
        } else if (f->connection_status == TOX_CONNECTION_UDP) {
            status_str = "UDP";
        }
        
        const char *user_status = "在线";
        if (f->status == TOX_USER_STATUS_AWAY) {
            user_status = "离开";
        } else if (f->status == TOX_USER_STATUS_BUSY) {
            user_status = "忙碌";
        }
        
        printf("  [%zu] %s\n", i, f->name[0] ? f->name : "(无昵称)");
        printf("      状态：%s (%s)\n", user_status, status_str);
        printf("      签名：%s\n", f->statusmsg[0] ? f->statusmsg : "(无)");
        
        // 打印公钥（前 8 字节）
        printf("      公钥：");
        for (size_t j = 0; j < 8 && j < TOX_PUBLIC_KEY_SIZE; j++) {
            printf("%02X", f->pub_key[j] & 0xFF);
        }
        printf("...\n\n");
    }
}

// 打印自己的信息（使用 Toxic API）
void print_self_info(void) {
    printf("\n=== 自己的信息 ===\n");
    
    char *nick = api_get_nick();
    if (nick) {
        printf("昵称：%s\n", nick);
        free(nick);
    }
    
    char *status_msg = api_get_status_message();
    if (status_msg) {
        printf("状态消息：%s\n", status_msg);
        free(status_msg);
    }
    
    Tox_User_Status status = api_get_status();
    const char *status_str = "在线";
    if (status == TOX_USER_STATUS_AWAY) {
        status_str = "离开";
    } else if (status == TOX_USER_STATUS_BUSY) {
        status_str = "忙碌";
    }
    printf("用户状态：%s\n", status_str);
}

// 执行 Toxic 命令
void execute_toxic_command(const char *cmd) {
    printf("\n执行命令：%s\n", cmd);
    api_execute(cmd, GLOBAL_COMMAND_MODE);
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    
    printf("=== Toxic API 测试 ===\n\n");
    
    // 设置信号处理
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // 1. 初始化 ncurses
    printf("1. 初始化 ncurses...\n");
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    timeout(0);
    
    // 2. 初始化 Toxic 数据结构
    printf("2. 初始化 Toxic 实例...\n");
    
    Toxic *toxic = (Toxic *)calloc(1, sizeof(Toxic));
    if (!toxic) {
        fprintf(stderr, "错误：无法分配 Toxic 结构体\n");
        endwin();
        return 1;
    }
    
    // 初始化配置
    toxic->c_config = (Client_Config *)calloc(1, sizeof(Client_Config));
    if (!toxic->c_config) {
        fprintf(stderr, "错误：无法分配配置\n");
        free(toxic);
        endwin();
        return 1;
    }
    
    // 配置已由 calloc 初始化为零
    
    // 初始化路径
    toxic->paths = paths_init();
    if (!toxic->paths) {
        fprintf(stderr, "错误：paths_init 失败\n");
        free(toxic->c_config);
        free(toxic);
        endwin();
        return 1;
    }
    
    // 初始化窗口系统
    toxic->windows = (Windows *)calloc(1, sizeof(Windows));
    if (!toxic->windows) {
        fprintf(stderr, "错误：无法分配窗口\n");
        paths_free(toxic->paths);
        free(toxic->c_config);
        free(toxic);
        endwin();
        return 1;
    }
    
    // 初始化好友列表
    init_friendlist(toxic);
    
    // 3. 初始化 Tox 选项
    printf("3. 初始化 Tox 选项...\n");
    Tox_Err_Options_New options_err;
    struct Tox_Options *options = tox_options_new(&options_err);
    
    if (!options) {
        fprintf(stderr, "错误：tox_options_new 失败：%d\n", options_err);
        endwin();
        return 1;
    }
    
    tox_options_default(options);
    tox_options_set_ipv6_enabled(options, true);
    tox_options_set_udp_enabled(options, true);
    tox_options_set_local_discovery_enabled(options, true);
    
    // 4. 创建 Tox 实例
    printf("4. 创建 Tox 实例...\n");
    Tox_Err_New new_err;
    toxic->tox = tox_new(options, &new_err);
    
    if (!toxic->tox) {
        fprintf(stderr, "错误：tox_new 失败：%d\n", new_err);
        tox_options_free(options);
        endwin();
        return 1;
    }
    
    printf("   Tox 实例创建成功！\n");
    
    // 设置默认昵称
    tox_self_set_name(toxic->tox, (uint8_t*)"Toxic-API-Test", strlen("Toxic-API-Test"), NULL);
    tox_self_set_status_message(toxic->tox, (uint8_t*)"Testing Toxic API", strlen("Testing Toxic API"), NULL);
    
    // 5. 设置全局变量（Toxic API 需要）
    printf("5. 设置 API 全局变量...\n");
    extern Toxic *user_toxic;
    user_toxic = toxic;
    
    // 6. Bootstrap 到 DHT
    printf("6. 连接到 DHT 网络...\n");
    load_DHT_nodeslist(toxic);
    
    // 7. 显示自己的信息
    print_self_info();
    
    // 8. 主循环
    printf("\n7. 进入主循环（按 'q' 退出，'p' 打印好友列表，'h' 显示帮助）...\n\n");
    
    time_t last_status_check = 0;
    Tox_Connection last_status = TOX_CONNECTION_NONE;
    
    while (running) {
        // Tox 主迭代
        tox_iterate(toxic->tox, toxic);
        
        // DHT 连接管理
        do_tox_connection(toxic);
        
        // 检查连接状态
        time_t now = time(NULL);
        if (now - last_status_check >= 2) {
            Tox_Connection status = tox_self_get_connection_status(toxic->tox);
            
            if (status != last_status) {
                printf("连接状态：%s\n", connection_status_str(status));
                last_status = status;
                
                if (status != TOX_CONNECTION_NONE) {
                    printf("🎉 已连接到 Tox 网络！\n");
                    print_friends_list();
                }
            }
            
            last_status_check = now;
        }
        
        // 检查键盘输入
        int ch = getch();
        if (ch != ERR) {
            switch (ch) {
                case 'q':
                case 'Q':
                    running = 0;
                    break;
                    
                case 'p':
                case 'P':
                    print_friends_list();
                    break;
                    
                case 'h':
                case 'H':
                    printf("\n=== 帮助 ===\n");
                    printf("  p - 打印好友列表\n");
                    printf("  h - 显示帮助\n");
                    printf("  q - 退出\n");
                    printf("  \n");
                    printf("API 测试命令:\n");
                    printf("  1 - 执行 /nick 命令修改昵称\n");
                    printf("  2 - 执行 /status 命令修改状态\n");
                    printf("\n");
                    break;
                    
                case '1':
                    execute_toxic_command("/nick API-Tester");
                    print_self_info();
                    break;
                    
                case '2':
                    execute_toxic_command("/status away");
                    print_self_info();
                    break;
            }
        }
        
        // 等待下次迭代
        usleep(tox_iteration_interval(toxic->tox) * 1000);
    }
    
    // 9. 清理
    printf("\n8. 清理资源...\n");
    
    tox_kill(toxic->tox);
    tox_options_free(options);
    
    // 释放 Toxic 结构
    if (toxic->friends) {
        free(toxic->friends);
    }
    if (toxic->windows) {
        free(toxic->windows);
    }
    paths_free(toxic->paths);
    free(toxic->c_config);
    free(toxic);
    
    endwin();
    
    printf("再见！\n");
    
    return 0;
}
