/**
 * @file test_all.c
 * @brief libtoxic 综合测试套件
 * 
 * 测试所有模块的功能
 */

#include "libtoxic/toxic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <unistd.h>

#define TEST_PASSED(name) printf("✓ %s\n", name)
#define TEST_FAILED(name, msg) do { \
    fprintf(stderr, "✗ %s: %s\n", name, msg); \
    exit(1); \
} while(0)

// 全局测试状态
static int g_tests_run = 0;
static int g_tests_passed = 0;
static int g_connection_established = 0;

// ==================== 工具函数测试 ====================

void test_version(void) {
    g_tests_run++;
    
    const char *ver = toxic_version();
    assert(ver != NULL);
    assert(strlen(ver) > 0);
    
    int major, minor, patch;
    toxic_version_number(&major, &minor, &patch);
    assert(major == 0);
    assert(minor == 1);
    assert(patch == 0);
    
    g_tests_passed++;
    TEST_PASSED("test_version");
}

void test_string_tools(void) {
    g_tests_run++;
    
    // 测试 toxic_str_is_empty
    assert(toxic_str_is_empty(NULL) == true);
    assert(toxic_str_is_empty("") == true);
    assert(toxic_str_is_empty("   ") == true);
    assert(toxic_str_is_empty("hello") == false);
    
    // 测试 toxic_str_trim
    char str1[] = "  hello world  ";
    char *trimmed = toxic_str_trim(str1);
    assert(strcmp(trimmed, "hello world") == 0);
    
    // 测试 toxic_str_dup
    char *dup = toxic_str_dup("test");
    assert(dup != NULL);
    assert(strcmp(dup, "test") == 0);
    free(dup);
    
    g_tests_passed++;
    TEST_PASSED("test_string_tools");
}

void test_paths(void) {
    g_tests_run++;
    
    char buffer[1024];
    
    // 测试获取目录
    assert(toxic_paths_get_data_dir(buffer, sizeof(buffer)) == 0);
    assert(strlen(buffer) > 0);
    
    assert(toxic_paths_get_config_dir(buffer, sizeof(buffer)) == 0);
    assert(strlen(buffer) > 0);
    
    // 测试路径连接
    assert(toxic_paths_join("/home/user", "test.txt", buffer, sizeof(buffer)) == 0);
    assert(strstr(buffer, "test.txt") != NULL);
    
    // 测试获取文件名
    const char *filename = toxic_paths_get_filename("/home/user/test.txt");
    assert(strcmp(filename, "test.txt") == 0);
    
    g_tests_passed++;
    TEST_PASSED("test_paths");
}

void test_config(void) {
    g_tests_run++;
    
    // 测试创建默认配置
    ToxicConfig *config = toxic_config_default();
    assert(config != NULL);
    assert(config->ipv6_enabled == true);
    assert(config->udp_enabled == true);
    
    // 测试验证配置
    assert(toxic_config_validate(config) == 0);
    
    // 测试保存和加载
    const char *test_path = "/tmp/test_toxic_config.ini";
    assert(toxic_config_save(config, test_path) == 0);
    
    ToxicConfig *loaded = toxic_config_load(test_path);
    assert(loaded != NULL);
    
    toxic_config_free(loaded);
    toxic_config_free(config);
    
    g_tests_passed++;
    TEST_PASSED("test_config");
}

// ==================== 好友列表测试 ====================

void test_friendlist(void) {
    g_tests_run++;
    
    // 创建好友列表
    FriendList *list = friendlist_new(16);
    assert(list != NULL);
    assert(friendlist_count(list) == 0);
    
    // 添加好友
    uint8_t test_pk[TOX_PUBLIC_KEY_SIZE] = {0};
    test_pk[0] = 0x12;  // 设置一个非零值
    assert(friendlist_add(list, 0, test_pk) == 0);
    assert(friendlist_count(list) == 1);
    
    // 获取好友
    ToxicFriend *friend = friendlist_get(list, 0);
    assert(friend != NULL);
    assert(friend->friend_number == 0);
    assert(memcmp(friend->public_key, test_pk, TOX_PUBLIC_KEY_SIZE) == 0);
    
    // 更新好友状态
    friendlist_update_connection(list, 0, TOX_CONNECTION_UDP);
    friend = friendlist_get(list, 0);
    assert(friend->connection_status == TOX_CONNECTION_UDP);
    
    // 删除好友
    assert(friendlist_remove(list, 0) == 0);
    assert(friendlist_count(list) == 0);
    
    friendlist_free(list);
    
    g_tests_passed++;
    TEST_PASSED("test_friendlist");
}

// ==================== 消息队列测试 ====================

void test_message_queue(void) {
    g_tests_run++;
    
    // 创建消息队列
    MessageQueue *queue = message_queue_new(100);
    assert(queue != NULL);
    assert(message_queue_count(queue) == 0);
    
    // 添加消息
    assert(message_queue_push(queue, 0, "Hello", 5, MESSAGE_TYPE_NORMAL) == 0);
    assert(message_queue_count(queue) == 1);
    
    assert(message_queue_push(queue, 0, "World", 5, MESSAGE_TYPE_NORMAL) == 0);
    assert(message_queue_count(queue) == 2);
    
    // 查看头部消息
    QueuedMessage *msg = message_queue_peek(queue);
    assert(msg != NULL);
    assert(strcmp(msg->message, "Hello") == 0);
    
    // 弹出消息
    msg = message_queue_pop(queue);
    assert(msg != NULL);
    assert(strcmp(msg->message, "Hello") == 0);
    free(msg->message);
    free(msg);
    assert(message_queue_count(queue) == 1);
    
    // 清空队列
    message_queue_clear(queue);
    assert(message_queue_count(queue) == 0);
    
    message_queue_free(queue);
    
    g_tests_passed++;
    TEST_PASSED("test_message_queue");
}

// ==================== 文件传输测试 ====================

void test_file_transfer(void) {
    g_tests_run++;
    
    // 创建文件传输管理器
    FileTransferManager *manager = file_transfer_manager_new(32);
    assert(manager != NULL);
    
    // 测试创建测试文件
    const char *test_file = "/tmp/test_transfer.txt";
    FILE *f = fopen(test_file, "w");
    assert(f != NULL);
    fprintf(f, "Test file content for file transfer test\n");
    fclose(f);
    
    // 添加文件传输
    int idx = file_transfer_send(manager, 0, test_file, FILE_TYPE_NORMAL);
    assert(idx >= 0);
    
    // 获取文件传输状态
    FileTransfer *ft = file_transfer_get(manager, 0, 0, FILE_TRANSFER_SEND);
    // 注意：file_number 可能不是 0，因为我们没有实际发送到 Tox
    
    // 测试进度（应该是 0，因为还没开始）
    if (ft) {
        double progress = file_transfer_get_progress(ft);
        assert(progress >= 0.0 && progress <= 1.0);
    }
    
    // 清理测试文件
    remove(test_file);
    
    file_transfer_manager_free(manager);
    
    g_tests_passed++;
    TEST_PASSED("test_file_transfer");
}

// ==================== 群组聊天测试 ====================

void test_group_chat(void) {
    g_tests_run++;
    
    // 创建群组管理器
    GroupChatManager *manager = group_chat_manager_new(16);
    assert(manager != NULL);
    assert(group_chat_count(manager) == 0);
    
    // 注意：没有 Tox 实例无法创建真实群组
    // 这里只测试管理器的基本功能
    
    group_chat_manager_free(manager);
    
    g_tests_passed++;
    TEST_PASSED("test_group_chat");
}

// ==================== 实例管理测试 ====================

// 连接状态回调
static void on_connection(ToxicInstance *instance, int status, void *user_data) {
    (void)instance;
    (void)user_data;
    
    if (status == TOXIC_CONN_UDP) {
        g_connection_established = 1;
        printf("  📡 已连接到 Tox 网络 (UDP)\n");
    }
}

void test_instance_creation(void) {
    g_tests_run++;
    
    // 创建配置
    ToxicConfig *config = toxic_config_default();
    char data_path[1024];
    snprintf(data_path, sizeof(data_path), "/tmp/test_toxic_%d.tox", getpid());
    config->data_path = toxic_str_dup(data_path);
    
    // 创建实例
    ToxicInstance *tox = toxic_instance_new(config);
    assert(tox != NULL);
    
    // 检查 Tox ID
    char tox_id[TOX_ADDRESS_SIZE * 2 + 1];
    assert(toxic_instance_get_id(tox, tox_id, sizeof(tox_id)) == 0);
    assert(strlen(tox_id) == TOX_ADDRESS_SIZE * 2);
    
    // 检查昵称
    assert(toxic_instance_set_nick(tox, "TestUser") == 0);
    char nick[TOX_MAX_NAME_LENGTH + 1];
    assert(toxic_instance_get_nick(tox, nick, sizeof(nick)) == 0);
    assert(strcmp(nick, "TestUser") == 0);
    
    // 检查状态消息
    assert(toxic_instance_set_status_message(tox, "Testing") == 0);
    char status[TOX_MAX_STATUS_MESSAGE_LENGTH + 1];
    assert(toxic_instance_get_status_message(tox, status, sizeof(status)) == 0);
    assert(strcmp(status, "Testing") == 0);
    
    toxic_instance_free(tox);
    toxic_config_free(config);
    
    g_tests_passed++;
    TEST_PASSED("test_instance_creation");
}

void test_instance_run(void) {
    g_tests_run++;
    
    // 创建配置
    ToxicConfig *config = toxic_config_default();
    config->ipv6_enabled = true;
    config->udp_enabled = true;
    
    char data_path[1024];
    snprintf(data_path, sizeof(data_path), "/tmp/test_toxic_run_%d.tox", getpid());
    config->data_path = toxic_str_dup(data_path);
    
    // 创建实例
    ToxicInstance *tox = toxic_instance_new(config);
    assert(tox != NULL);
    
    // 设置回调
    ToxicCallbacks cbs = {0};
    cbs.on_connection = on_connection;
    toxic_set_callbacks(tox, &cbs);
    
    // 启动实例
    assert(toxic_instance_run(tox) == 0);
    assert(toxic_instance_is_running(tox) == true);
    
    // 等待连接（最多 30 秒）
    printf("  等待连接...\n");
    int timeout = 30;
    while (!g_connection_established && timeout > 0) {
        sleep(1);
        timeout--;
    }
    
    // 检查连接状态
    ToxicConnectionStatus status = toxic_instance_get_connection(tox);
    printf("  连接状态：%d\n", status);
    
    // 停止实例
    toxic_instance_stop(tox);
    toxic_instance_join(tox);
    assert(toxic_instance_is_running(tox) == false);
    
    toxic_instance_free(tox);
    toxic_config_free(config);
    
    g_tests_passed++;
    TEST_PASSED("test_instance_run");
}

// ==================== 主函数 ====================

int main(void) {
    printf("╔════════════════════════════════════════╗\n");
    printf("║     libtoxic 综合测试套件 v0.1.0      ║\n");
    printf("╚════════════════════════════════════════╝\n\n");
    
    printf("=== 基础模块测试 ===\n");
    test_version();
    test_string_tools();
    test_paths();
    test_config();
    
    printf("\n=== 数据结构测试 ===\n");
    test_friendlist();
    test_message_queue();
    test_file_transfer();
    test_group_chat();
    
    printf("\n=== 实例管理测试 ===\n");
    test_instance_creation();
    test_instance_run();
    
    printf("\n╔════════════════════════════════════════╗\n");
    printf("║           测试结果汇总                 ║\n");
    printf("╠════════════════════════════════════════╣\n");
    printf("║ 运行测试：%2d 个\n", g_tests_run);
    printf("║ 通过测试：%2d 个\n", g_tests_passed);
    printf("║ 失败测试：%2d 个\n", g_tests_run - g_tests_passed);
    printf("╚════════════════════════════════════════╝\n");
    
    if (g_tests_passed == g_tests_run) {
        printf("\n🎉 所有测试通过！\n");
        return 0;
    } else {
        printf("\n❌ 有测试失败！\n");
        return 1;
    }
}
