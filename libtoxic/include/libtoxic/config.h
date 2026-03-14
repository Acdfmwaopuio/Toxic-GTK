/**
 * @file config.h
 * @brief libtoxic 配置管理
 */

#ifndef TOXIC_CONFIG_H
#define TOXIC_CONFIG_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 代理类型
 */
typedef enum {
    TOXIC_PROXY_NONE = 0,
    TOXIC_PROXY_SOCKS5 = 1,
    TOXIC_PROXY_HTTP = 2
} ToxicProxyType;

/**
 * @brief 日志级别
 */
typedef enum {
    TOXIC_LOG_ERROR = 0,
    TOXIC_LOG_WARN = 1,
    TOXIC_LOG_INFO = 2,
    TOXIC_LOG_DEBUG = 3
} ToxicLogLevel;

/**
 * @brief 配置结构体
 */
typedef struct ToxicConfig {
    // === 网络配置 ===
    
    /// 启用 IPv6
    bool ipv6_enabled;
    
    /// 启用 UDP
    bool udp_enabled;
    
    /// 强制使用 TCP
    bool tcp_only;
    
    /// 本地发现（LAN）
    bool local_discovery;
    
    /// TCP 端口（0 表示禁用）
    uint16_t tcp_port;
    
    // === 代理配置 ===
    
    /// 代理类型
    ToxicProxyType proxy_type;
    
    /// 代理主机
    char proxy_host[256];
    
    /// 代理端口
    uint16_t proxy_port;
    
    // === 数据文件 ===
    
    /// 数据文件路径
    char *data_path;
    
    /// 数据文件密码（可选）
    char *data_password;
    
    // === 日志 ===
    
    /// 启用日志
    bool logging_enabled;
    
    /// 日志文件路径
    char *log_path;
    
    /// 日志级别
    ToxicLogLevel log_level;
    
    // === 其他 ===
    
    /// 自动接受好友请求
    bool auto_accept_friends;
    
    /// 自动接受文件传输
    bool auto_accept_files;
    
    /// 最大好友数（0 表示无限制）
    size_t max_friends;
    
} ToxicConfig;

/**
 * @brief 创建默认配置
 * 
 * @return 新配置（需要 toxic_config_free 释放）
 */
ToxicConfig *toxic_config_default(void);

/**
 * @brief 释放配置
 * 
 * @param config 配置指针
 */
void toxic_config_free(ToxicConfig *config);

/**
 * @brief 从文件加载配置
 * 
 * @param path 配置文件路径
 * @return 配置指针，失败返回 NULL
 */
ToxicConfig *toxic_config_load(const char *path);

/**
 * @brief 保存配置到文件
 * 
 * @param config 配置指针
 * @param path 保存路径
 * @return 0 成功，-1 失败
 */
int toxic_config_save(const ToxicConfig *config, const char *path);

/**
 * @brief 验证配置
 * 
 * @param config 配置指针
 * @return 0 有效，错误码 > 0
 */
int toxic_config_validate(const ToxicConfig *config);

/**
 * @brief 复制配置
 * 
 * @param dest 目标配置
 * @param src 源配置
 * @return 0 成功，-1 失败
 */
int toxic_config_copy(ToxicConfig *dest, const ToxicConfig *src);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_CONFIG_H
