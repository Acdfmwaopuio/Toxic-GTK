/**
 * Toxic-GTK 主头文件
 * 
 * 这个文件定义了Toxic-GTK应用程序的公共API和常量。
 */

#ifndef TOXIC_GTK_H
#define TOXIC_GTK_H

// 版本信息
#define TOXIC_GTK_VERSION_MAJOR 0
#define TOXIC_GTK_VERSION_MINOR 1
#define TOXIC_GTK_VERSION_PATCH 0
#define TOXIC_GTK_VERSION_STRING "0.1.0"

// 应用程序信息
#define TOXIC_GTK_NAME "Toxic-GTK"
#define TOXIC_GTK_DESCRIPTION "GTK-based Tox client written in pure C"
#define TOXIC_GTK_AUTHOR "Toxic-GTK Development Team"
#define TOXIC_GTK_COPYRIGHT "Copyright (C) 2026 Toxic-GTK Developers"

// 编译时常量
#ifndef DEBUG
#define DEBUG 0
#endif

// 日志级别
typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_CRITICAL
} LogLevel;

// 应用程序状态
typedef enum {
    APP_STATE_STARTING,
    APP_STATE_RUNNING,
    APP_STATE_SHUTTING_DOWN,
    APP_STATE_ERROR
} AppState;

// 连接状态
typedef enum {
    CONNECTION_DISCONNECTED,
    CONNECTION_CONNECTING,
    CONNECTION_CONNECTED,
    CONNECTION_ERROR
} ConnectionState;

// 错误代码
typedef enum {
    TOXIC_GTK_SUCCESS = 0,
    TOXIC_GTK_ERROR_INIT,
    TOXIC_GTK_ERROR_MEMORY,
    TOXIC_GTK_ERROR_IO,
    TOXIC_GTK_ERROR_NETWORK,
    TOXIC_GTK_ERROR_TOX,
    TOXIC_GTK_ERROR_GTK,
    TOXIC_GTK_ERROR_CONFIG
} ToxicGtkError;

// 函数声明
#ifdef __cplusplus
extern "C" {
#endif

/**
 * 初始化应用程序
 * 
 * @param argc 命令行参数数量
 * @param argv 命令行参数数组
 * @return 错误代码
 */
ToxicGtkError toxic_gtk_init(int argc, char** argv);

/**
 * 运行应用程序主循环
 * 
 * @return 错误代码
 */
ToxicGtkError toxic_gtk_run(void);

/**
 * 清理应用程序资源
 * 
 * @return 错误代码
 */
ToxicGtkError toxic_gtk_cleanup(void);

/**
 * 获取应用程序版本字符串
 * 
 * @return 版本字符串
 */
const char* toxic_gtk_get_version(void);

/**
 * 获取应用程序状态
 * 
 * @return 当前应用程序状态
 */
AppState toxic_gtk_get_app_state(void);

/**
 * 设置日志级别
 * 
 * @param level 日志级别
 */
void toxic_gtk_set_log_level(LogLevel level);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_GTK_H