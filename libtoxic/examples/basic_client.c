/**
 * @file basic_client.c
 * @brief libtoxic 基础使用示例
 */

#include "libtoxic/toxic.h"
#include "libtoxic/config.h"
#include "libtoxic/paths.h"
#include "libtoxic/misc_tools.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    printf("=== libtoxic 基础示例 ===\n\n");
    
    // 1. 显示版本信息
    printf("libtoxic 版本：%s\n", toxic_version());
    
    int major, minor, patch;
    toxic_version_number(&major, &minor, &patch);
    printf("版本号：%d.%d.%d\n\n", major, minor, patch);
    
    // 2. 获取配置目录
    char config_dir[1024];
    if (toxic_paths_get_config_dir(config_dir, sizeof(config_dir)) == 0) {
        printf("配置目录：%s\n", config_dir);
    }
    
    // 3. 获取数据目录
    char data_dir[1024];
    if (toxic_paths_get_data_dir(data_dir, sizeof(data_dir)) == 0) {
        printf("数据目录：%s\n", data_dir);
    }
    
    // 4. 创建默认配置
    ToxicConfig *config = toxic_config_default();
    if (!config) {
        fprintf(stderr, "创建配置失败\n");
        return 1;
    }
    
    printf("\n默认配置:\n");
    printf("  IPv6: %s\n", config->ipv6_enabled ? "启用" : "禁用");
    printf("  UDP: %s\n", config->udp_enabled ? "启用" : "禁用");
    printf("  TCP Only: %s\n", config->tcp_only ? "是" : "否");
    printf("  本地发现：%s\n", config->local_discovery ? "启用" : "禁用");
    
    // 5. 设置数据文件路径
    char data_path[1024];
    toxic_paths_join(data_dir, "profile.tox", data_path, sizeof(data_path));
    config->data_path = toxic_str_dup(data_path);
    printf("\n数据文件：%s\n", config->data_path);
    
    // 6. 保存配置
    char config_path[1024];
    toxic_paths_join(config_dir, "toxic.conf", config_path, sizeof(config_path));
    
    printf("保存配置到：%s\n", config_path);
    if (toxic_config_save(config, config_path) == 0) {
        printf("✓ 配置保存成功\n");
    } else {
        fprintf(stderr, "✗ 配置保存失败\n");
    }
    
    // 7. 重新加载配置
    printf("\n重新加载配置...\n");
    ToxicConfig *loaded = toxic_config_load(config_path);
    if (loaded) {
        printf("✓ 配置加载成功\n");
        printf("  IPv6: %s\n", loaded->ipv6_enabled ? "启用" : "禁用");
        toxic_config_free(loaded);
    } else {
        fprintf(stderr, "✗ 配置加载失败\n");
    }
    
    // 8. 测试字符串工具
    printf("\n测试字符串工具:\n");
    char test_str[] = "  Hello, libtoxic!  ";
    printf("  原始：'%s'\n", test_str);
    printf("  修剪：'%s'\n", toxic_str_trim(test_str));
    
    // 9. 测试时间工具
    printf("\n当前时间:\n");
    char time_buf[64];
    time_t now = toxic_get_time();
    toxic_format_time(now, time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S");
    printf("  %s\n", time_buf);
    
    // 10. 清理
    toxic_config_free(config);
    
    printf("\n=== 示例完成 ===\n");
    return 0;
}
