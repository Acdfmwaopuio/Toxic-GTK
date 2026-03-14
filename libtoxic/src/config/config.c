/**
 * @file config.c
 * @brief libtoxic 配置管理实现
 */

#include "libtoxic/config.h"
#include "libtoxic/misc_tools.h"
#include "libtoxic/paths.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief 创建默认配置
 */
ToxicConfig *toxic_config_default(void) {
    ToxicConfig *config = (ToxicConfig *)calloc(1, sizeof(ToxicConfig));
    if (!config) {
        return NULL;
    }

    // 网络默认值
    config->ipv6_enabled = true;
    config->udp_enabled = true;
    config->tcp_only = false;
    config->local_discovery = true;
    config->tcp_port = 0;  // 禁用

    // 代理默认值
    config->proxy_type = TOXIC_PROXY_NONE;
    config->proxy_host[0] = '\0';
    config->proxy_port = 0;

    // 数据文件
    config->data_path = NULL;
    config->data_password = NULL;

    // 日志
    config->logging_enabled = true;
    config->log_path = NULL;
    config->log_level = TOXIC_LOG_INFO;

    // 其他
    config->auto_accept_friends = false;
    config->auto_accept_files = false;
    config->max_friends = 0;  // 无限制

    return config;
}

/**
 * @brief 释放配置
 */
void toxic_config_free(ToxicConfig *config) {
    if (!config) {
        return;
    }

    if (config->data_path) {
        free(config->data_path);
    }
    if (config->data_password) {
        free(config->data_password);
    }
    if (config->log_path) {
        free(config->log_path);
    }

    free(config);
}

/**
 * @brief 验证配置
 */
int toxic_config_validate(const ToxicConfig *config) {
    if (!config) {
        return 1;  // 空指针
    }

    // 检查代理配置
    if (config->proxy_type != TOXIC_PROXY_NONE) {
        if (config->proxy_host[0] == '\0') {
            return 2;  // 代理类型设置但未指定主机
        }
        if (config->proxy_port == 0) {
            return 3;  // 代理类型设置但未指定端口
        }
    }

    // 检查 TCP 端口
    if (config->tcp_port != 0 && config->tcp_port < 1024) {
        return 4;  // TCP 端口太小
    }

    return 0;  // 有效
}

/**
 * @brief 复制配置
 */
int toxic_config_copy(ToxicConfig *dest, const ToxicConfig *src) {
    if (!dest || !src) {
        return -1;
    }

    // 复制基本字段
    memcpy(dest, src, sizeof(ToxicConfig));

    // 深拷贝字符串
    dest->data_path = src->data_path ? toxic_str_dup(src->data_path) : NULL;
    dest->data_password = src->data_password ? toxic_str_dup(src->data_password) : NULL;
    dest->log_path = src->log_path ? toxic_str_dup(src->log_path) : NULL;

    return 0;
}

/**
 * @brief 简单的配置文件解析器
 */
static int parse_config_line(ToxicConfig *config, const char *line) {
    char key[64], value[512];
    
    // 跳过空行和注释
    if (line[0] == '#' || line[0] == '\n' || line[0] == '\0') {
        return 0;
    }

    if (sscanf(line, "%63[^=]=%511[^\n]", key, value) != 2) {
        return -1;
    }

    // 去除空白
    toxic_str_trim(key);
    toxic_str_trim(value);

    // 解析配置项
    if (strcmp(key, "ipv6_enabled") == 0) {
        config->ipv6_enabled = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    }
    else if (strcmp(key, "udp_enabled") == 0) {
        config->udp_enabled = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    }
    else if (strcmp(key, "tcp_only") == 0) {
        config->tcp_only = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    }
    else if (strcmp(key, "local_discovery") == 0) {
        config->local_discovery = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    }
    else if (strcmp(key, "tcp_port") == 0) {
        config->tcp_port = (uint16_t)atoi(value);
    }
    else if (strcmp(key, "proxy_type") == 0) {
        config->proxy_type = (ToxicProxyType)atoi(value);
    }
    else if (strcmp(key, "proxy_host") == 0) {
        toxic_str_copy(config->proxy_host, value, sizeof(config->proxy_host));
    }
    else if (strcmp(key, "proxy_port") == 0) {
        config->proxy_port = (uint16_t)atoi(value);
    }
    else if (strcmp(key, "data_path") == 0) {
        if (config->data_path) free(config->data_path);
        config->data_path = toxic_str_dup(value);
    }
    else if (strcmp(key, "logging_enabled") == 0) {
        config->logging_enabled = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    }
    else if (strcmp(key, "log_level") == 0) {
        config->log_level = (ToxicLogLevel)atoi(value);
    }
    else if (strcmp(key, "auto_accept_friends") == 0) {
        config->auto_accept_friends = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    }
    else if (strcmp(key, "auto_accept_files") == 0) {
        config->auto_accept_files = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
    }
    else if (strcmp(key, "max_friends") == 0) {
        config->max_friends = (size_t)atol(value);
    }

    return 0;
}

/**
 * @brief 从文件加载配置
 */
ToxicConfig *toxic_config_load(const char *path) {
    if (!path) {
        return NULL;
    }

    FILE *f = fopen(path, "r");
    if (!f) {
        return NULL;
    }

    ToxicConfig *config = toxic_config_default();
    if (!config) {
        fclose(f);
        return NULL;
    }

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        parse_config_line(config, line);
    }

    fclose(f);
    return config;
}

/**
 * @brief 保存配置到文件
 */
int toxic_config_save(const ToxicConfig *config, const char *path) {
    if (!config || !path) {
        return -1;
    }

    // 创建父目录
    char parent[1024];
    if (toxic_paths_get_parent(path, parent, sizeof(parent)) == 0) {
        toxic_paths_mkdir_recursive(parent, 0755);
    }

    FILE *f = fopen(path, "w");
    if (!f) {
        return -1;
    }

    fprintf(f, "# libtoxic 配置文件\n");
    fprintf(f, "# 生成时间：%ld\n\n", toxic_get_time());

    fprintf(f, "# 网络配置\n");
    fprintf(f, "ipv6_enabled=%s\n", config->ipv6_enabled ? "true" : "false");
    fprintf(f, "udp_enabled=%s\n", config->udp_enabled ? "true" : "false");
    fprintf(f, "tcp_only=%s\n", config->tcp_only ? "true" : "false");
    fprintf(f, "local_discovery=%s\n", config->local_discovery ? "true" : "false");
    fprintf(f, "tcp_port=%u\n\n", config->tcp_port);

    fprintf(f, "# 代理配置\n");
    fprintf(f, "proxy_type=%d\n", config->proxy_type);
    fprintf(f, "proxy_host=%s\n", config->proxy_host);
    fprintf(f, "proxy_port=%u\n\n", config->proxy_port);

    fprintf(f, "# 数据文件\n");
    if (config->data_path) {
        fprintf(f, "data_path=%s\n", config->data_path);
    }
    if (config->data_password) {
        fprintf(f, "data_password=%s\n", config->data_password);
    }
    fprintf(f, "\n");

    fprintf(f, "# 日志\n");
    fprintf(f, "logging_enabled=%s\n", config->logging_enabled ? "true" : "false");
    fprintf(f, "log_level=%d\n\n", config->log_level);
    if (config->log_path) {
        fprintf(f, "log_path=%s\n\n", config->log_path);
    }

    fprintf(f, "# 其他\n");
    fprintf(f, "auto_accept_friends=%s\n", config->auto_accept_friends ? "true" : "false");
    fprintf(f, "auto_accept_files=%s\n", config->auto_accept_files ? "true" : "false");
    fprintf(f, "max_friends=%zu\n", config->max_friends);

    fclose(f);
    return 0;
}
