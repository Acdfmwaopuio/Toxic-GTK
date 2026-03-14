/**
 * @file test_utils.c
 * @brief libtoxic 工具函数测试
 */

#include "libtoxic/toxic.h"
#include "libtoxic/misc_tools.h"
#include "libtoxic/paths.h"
#include "libtoxic/config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define TEST_PASSED(name) printf("✓ %s\n", name)
#define TEST_FAILED(name, msg) do { \
    fprintf(stderr, "✗ %s: %s\n", name, msg); \
    exit(1); \
} while(0)

/**
 * 测试版本信息
 */
void test_version(void) {
    const char *ver = toxic_version();
    assert(ver != NULL);
    assert(strlen(ver) > 0);
    
    int major, minor, patch;
    toxic_version_number(&major, &minor, &patch);
    assert(major == 0);
    assert(minor == 1);
    assert(patch == 0);
    
    TEST_PASSED("test_version");
}

/**
 * 测试字符串工具
 */
void test_string_tools(void) {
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
    
    // 测试 toxic_str_copy
    char dest[10];
    size_t len = toxic_str_copy(dest, "hello", sizeof(dest));
    assert(len == 5);
    assert(strcmp(dest, "hello") == 0);
    
    TEST_PASSED("test_string_tools");
}

/**
 * 测试路径工具
 */
void test_paths(void) {
    char buffer[1024];
    
    // 测试获取目录
    assert(toxic_paths_get_data_dir(buffer, sizeof(buffer)) == 0);
    assert(strlen(buffer) > 0);
    
    assert(toxic_paths_get_config_dir(buffer, sizeof(buffer)) == 0);
    assert(strlen(buffer) > 0);
    
    assert(toxic_paths_get_cache_dir(buffer, sizeof(buffer)) == 0);
    assert(strlen(buffer) > 0);
    
    // 测试路径连接
    assert(toxic_paths_join("/home/user", "test.txt", buffer, sizeof(buffer)) == 0);
    assert(strstr(buffer, "test.txt") != NULL);
    
    // 测试获取文件名
    const char *filename = toxic_paths_get_filename("/home/user/test.txt");
    assert(strcmp(filename, "test.txt") == 0);
    
    // 测试获取扩展名
    const char *ext = toxic_paths_get_extension("/home/user/test.txt");
    assert(strcmp(ext, ".txt") == 0);
    
    TEST_PASSED("test_paths");
}

/**
 * 测试配置管理
 */
void test_config(void) {
    // 测试创建默认配置
    ToxicConfig *config = toxic_config_default();
    assert(config != NULL);
    assert(config->ipv6_enabled == true);
    assert(config->udp_enabled == true);
    assert(config->proxy_type == TOXIC_PROXY_NONE);
    
    // 测试验证配置
    assert(toxic_config_validate(config) == 0);
    
    // 测试保存配置
    const char *test_path = "/tmp/test_toxic_config.ini";
    assert(toxic_config_save(config, test_path) == 0);
    
    // 测试加载配置
    ToxicConfig *loaded = toxic_config_load(test_path);
    assert(loaded != NULL);
    assert(loaded->ipv6_enabled == config->ipv6_enabled);
    
    toxic_config_free(loaded);
    toxic_config_free(config);
    
    TEST_PASSED("test_config");
}

/**
 * 测试时间工具
 */
void test_time(void) {
    time_t now = toxic_get_time();
    assert(now > 0);
    
    uint64_t now_ms = toxic_get_time_ms();
    assert(now_ms > 0);
    
    char buffer[64];
    assert(toxic_format_time(now, buffer, sizeof(buffer), NULL) == 0);
    assert(strlen(buffer) > 0);
    
    TEST_PASSED("test_time");
}

/**
 * 测试随机数生成
 */
void test_random(void) {
    uint32_t r = toxic_random_uint32(100);
    assert(r < 100);
    
    uint8_t bytes[16];
    assert(toxic_random_bytes(bytes, sizeof(bytes)) == 0);
    
    // 检查是否不全为零
    bool all_zero = true;
    for (size_t i = 0; i < sizeof(bytes); i++) {
        if (bytes[i] != 0) {
            all_zero = false;
            break;
        }
    }
    assert(all_zero == false);
    
    TEST_PASSED("test_random");
}

/**
 * 主函数
 */
int main(void) {
    printf("=== libtoxic 工具函数测试 ===\n\n");
    
    test_version();
    test_string_tools();
    test_paths();
    test_config();
    test_time();
    test_random();
    
    printf("\n✓ 所有测试通过！\n");
    return 0;
}
