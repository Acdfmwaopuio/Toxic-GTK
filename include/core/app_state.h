/**
 * 应用程序状态管理头文件
 */

#ifndef APP_STATE_H
#define APP_STATE_H

#include <glib.h>

/**
 * 应用程序状态枚举
 */
typedef enum {
    APP_STATE_STARTING,       // 启动中
    APP_STATE_RUNNING,        // 运行中
    APP_STATE_SHUTTING_DOWN,  // 关闭中
    APP_STATE_ERROR           // 错误状态
} AppStateEnum;

/**
 * 应用程序状态结构体（不透明类型）
 */
typedef struct AppState AppState;

/**
 * 创建应用程序状态实例
 */
AppState* app_state_create(void);

/**
 * 销毁应用程序状态实例
 */
void app_state_destroy(AppState* state);

/**
 * 获取当前应用程序状态
 */
AppStateEnum app_state_get(AppState* state);

/**
 * 设置应用程序状态
 */
void app_state_set(AppState* state, AppStateEnum new_state);

/**
 * 检查应用程序是否正在运行
 */
gboolean app_state_is_running(AppState* state);

/**
 * 检查应用程序是否已初始化
 */
gboolean app_state_is_initialized(AppState* state);

/**
 * 设置错误消息
 */
void app_state_set_error(AppState* state, const gchar* error_message);

/**
 * 获取错误消息
 */
const gchar* app_state_get_error(AppState* state);

#endif // APP_STATE_H