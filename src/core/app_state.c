/**
 * 应用程序状态管理模块
 * 
 * 这个模块管理Toxic-GTK应用程序的全局状态。
 */

#include "core/app_state.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * 应用程序状态结构体
 */
struct AppState {
    AppStateEnum current_state;
    gboolean initialized;
    gboolean running;
    gchar* error_message;
};

/**
 * 创建应用程序状态实例
 */
AppState* app_state_create(void) {
    AppState* state = malloc(sizeof(AppState));
    if (!state) return NULL;
    
    state->current_state = APP_STATE_STARTING;
    state->initialized = FALSE;
    state->running = FALSE;
    state->error_message = NULL;
    
    return state;
}

/**
 * 销毁应用程序状态实例
 */
void app_state_destroy(AppState* state) {
    if (state) {
        if (state->error_message) {
            g_free(state->error_message);
        }
        free(state);
    }
}

/**
 * 获取当前应用程序状态
 */
AppStateEnum app_state_get(AppState* state) {
    return state ? state->current_state : APP_STATE_ERROR;
}

/**
 * 设置应用程序状态
 */
void app_state_set(AppState* state, AppStateEnum new_state) {
    if (!state) return;
    
    state->current_state = new_state;
    
    switch (new_state) {
        case APP_STATE_STARTING:
            state->initialized = FALSE;
            state->running = FALSE;
            break;
        case APP_STATE_RUNNING:
            state->initialized = TRUE;
            state->running = TRUE;
            break;
        case APP_STATE_SHUTTING_DOWN:
            state->running = FALSE;
            break;
        case APP_STATE_ERROR:
            state->initialized = FALSE;
            state->running = FALSE;
            break;
    }
}

/**
 * 检查应用程序是否正在运行
 */
gboolean app_state_is_running(AppState* state) {
    return state ? state->running : FALSE;
}

/**
 * 检查应用程序是否已初始化
 */
gboolean app_state_is_initialized(AppState* state) {
    return state ? state->initialized : FALSE;
}

/**
 * 设置错误消息
 */
void app_state_set_error(AppState* state, const gchar* error_message) {
    if (!state) return;
    
    app_state_set(state, APP_STATE_ERROR);
    
    if (state->error_message) {
        g_free(state->error_message);
    }
    
    state->error_message = g_strdup(error_message);
}

/**
 * 获取错误消息
 */
const gchar* app_state_get_error(AppState* state) {
    return state ? state->error_message : "无效的状态实例";
}