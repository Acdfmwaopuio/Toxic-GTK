#include "state_manager.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// 创建状态管理器
StateManager* state_manager_create(void) {
    StateManager* manager = malloc(sizeof(StateManager));
    if (!manager) return NULL;
    
    // 初始状态（对应Toxic启动状态）
    manager->app_state = APP_STATE_INITIALIZING;
    manager->active_window_type = WINDOW_TYPE_FRIEND_LIST;
    manager->window_activity = WINDOW_ACTIVE;
    manager->input_mode = INPUT_MODE_NORMAL;
    manager->connection_state = CONNECTION_NONE;
    manager->call_state = CALL_STATE_NONE;
    manager->file_state = FILE_STATE_NONE;
    
    manager->on_state_changed = NULL;
    manager->callback_user_data = NULL;
    
    return manager;
}

// 销毁状态管理器
void state_manager_destroy(StateManager* manager) {
    if (manager) free(manager);
}

// 状态字符串转换函数
const char* get_app_state_string(AppState state) {
    switch (state) {
        case APP_STATE_INITIALIZING: return "初始化中";
        case APP_STATE_RUNNING: return "运行中";
        case APP_STATE_SHUTTING_DOWN: return "关闭中";
        default: return "未知";
    }
}

const char* get_window_type_string(WindowType type) {
    switch (type) {
        case WINDOW_TYPE_PROMPT: return "提示窗口";
        case WINDOW_TYPE_CHAT: return "聊天窗口";
        case WINDOW_TYPE_CONFERENCE: return "会议窗口";
        case WINDOW_TYPE_GROUPCHAT: return "群聊窗口";
        case WINDOW_TYPE_FRIEND_LIST: return "好友列表窗口";
        case WINDOW_TYPE_GAME: return "游戏窗口";
        default: return "未知窗口";
    }
}

const char* get_window_activity_string(WindowActivity activity) {
    switch (activity) {
        case WINDOW_ACTIVE: return "活动";
        case WINDOW_INACTIVE: return "非活动";
        case WINDOW_MINIMIZED: return "最小化";
        default: return "未知";
    }
}

const char* get_input_mode_string(InputMode mode) {
    switch (mode) {
        case INPUT_MODE_NORMAL: return "正常输入";
        case INPUT_MODE_COMMAND: return "命令模式";
        case INPUT_MODE_AUTOCOMPLETE: return "自动补全";
        case INPUT_MODE_PASTE: return "粘贴模式";
        default: return "未知";
    }
}

const char* get_connection_state_string(ConnectionState state) {
    switch (state) {
        case CONNECTION_NONE: return "无连接";
        case CONNECTION_TCP: return "TCP连接";
        case CONNECTION_UDP: return "UDP连接";
        default: return "未知";
    }
}

const char* get_call_state_string(CallState state) {
    switch (state) {
        case CALL_STATE_NONE: return "无通话";
        case CALL_STATE_ERROR: return "错误";
        case CALL_STATE_FINISHED: return "结束";
        case CALL_STATE_SENDING_A: return "发送音频";
        case CALL_STATE_SENDING_V: return "发送视频";
        case CALL_STATE_ACCEPTING_A: return "接收音频";
        case CALL_STATE_ACCEPTING_V: return "接收视频";
        case CALL_STATE_INVITING: return "邀请中";
        case CALL_STATE_RECEIVING_INVITE: return "收到邀请";
        default: return "未知";
    }
}

const char* get_file_state_string(FileTransferState state) {
    switch (state) {
        case FILE_STATE_NONE: return "无传输";
        case FILE_STATE_REQUESTED: return "收到请求";
        case FILE_STATE_TRANSFERRING: return "传输中";
        case FILE_STATE_COMPLETED: return "完成";
        case FILE_STATE_ERROR: return "错误";
        default: return "未知";
    }
}

// 辅助函数：触发回调
static void trigger_callback(StateManager* manager) {
    if (manager && manager->on_state_changed) {
        manager->on_state_changed(manager->callback_user_data);
    }
}

// 状态设置函数
void state_set_app_state(StateManager* manager, AppState new_state) {
    if (manager && manager->app_state != new_state) {
        manager->app_state = new_state;
        trigger_callback(manager);
    }
}

void state_set_window_type(StateManager* manager, WindowType new_type) {
    if (manager && manager->active_window_type != new_type) {
        manager->active_window_type = new_type;
        trigger_callback(manager);
    }
}

void state_set_window_activity(StateManager* manager, WindowActivity new_activity) {
    if (manager && manager->window_activity != new_activity) {
        manager->window_activity = new_activity;
        trigger_callback(manager);
    }
}

void state_set_input_mode(StateManager* manager, InputMode new_mode) {
    if (manager && manager->input_mode != new_mode) {
        manager->input_mode = new_mode;
        trigger_callback(manager);
    }
}

void state_set_connection_state(StateManager* manager, ConnectionState new_state) {
    if (manager && manager->connection_state != new_state) {
        manager->connection_state = new_state;
        trigger_callback(manager);
    }
}

void state_set_call_state(StateManager* manager, CallState new_state) {
    if (manager && manager->call_state != new_state) {
        manager->call_state = new_state;
        trigger_callback(manager);
    }
}

void state_set_file_state(StateManager* manager, FileTransferState new_state) {
    if (manager && manager->file_state != new_state) {
        manager->file_state = new_state;
        trigger_callback(manager);
    }
}

// 状态转移函数
void state_transition_startup(StateManager* manager) {
    if (manager) {
        // 启动过程：初始化 → 运行
        state_set_app_state(manager, APP_STATE_RUNNING);
        state_set_window_type(manager, WINDOW_TYPE_FRIEND_LIST);
        state_set_window_activity(manager, WINDOW_ACTIVE);
        state_set_input_mode(manager, INPUT_MODE_NORMAL);
        // 模拟连接建立
        state_set_connection_state(manager, CONNECTION_UDP);
    }
}

void state_transition_shutdown(StateManager* manager) {
    if (manager) {
        // 关闭过程：运行 → 关闭中
        state_set_app_state(manager, APP_STATE_SHUTTING_DOWN);
        // 结束所有活动
        state_set_call_state(manager, CALL_STATE_FINISHED);
        state_set_file_state(manager, FILE_STATE_COMPLETED);
        state_set_connection_state(manager, CONNECTION_NONE);
    }
}

void state_transition_switch_window(StateManager* manager, WindowType new_type) {
    if (manager) {
        // 切换窗口：原窗口变为非活动，新窗口变为活动
        state_set_window_type(manager, new_type);
        state_set_window_activity(manager, WINDOW_ACTIVE);
        // 切换到新窗口时重置输入模式
        state_set_input_mode(manager, INPUT_MODE_NORMAL);
    }
}

void state_transition_enter_command_mode(StateManager* manager) {
    if (manager) {
        // 进入命令模式
        state_set_input_mode(manager, INPUT_MODE_COMMAND);
    }
}

void state_transition_exit_command_mode(StateManager* manager) {
    if (manager) {
        // 退出命令模式，返回正常输入
        state_set_input_mode(manager, INPUT_MODE_NORMAL);
    }
}

void state_transition_start_call(StateManager* manager) {
    if (manager) {
        // 开始通话：发送邀请
        state_set_call_state(manager, CALL_STATE_INVITING);
        // 模拟对方接受
        state_set_call_state(manager, CALL_STATE_SENDING_A);
    }
}

void state_transition_end_call(StateManager* manager) {
    if (manager) {
        // 结束通话
        state_set_call_state(manager, CALL_STATE_FINISHED);
        state_set_call_state(manager, CALL_STATE_NONE);
    }
}

void state_transition_file_request(StateManager* manager) {
    if (manager) {
        // 收到文件请求
        state_set_file_state(manager, FILE_STATE_REQUESTED);
    }
}

void state_transition_file_accept(StateManager* manager) {
    if (manager && manager->file_state == FILE_STATE_REQUESTED) {
        // 接受文件传输
        state_set_file_state(manager, FILE_STATE_TRANSFERRING);
    }
}

void state_transition_file_complete(StateManager* manager) {
    if (manager && manager->file_state == FILE_STATE_TRANSFERRING) {
        // 完成文件传输
        state_set_file_state(manager, FILE_STATE_COMPLETED);
        state_set_file_state(manager, FILE_STATE_NONE);
    }
}

// 注册回调函数
void state_manager_set_callback(StateManager* manager, 
                                void (*callback)(void* user_data), 
                                void* user_data) {
    if (manager) {
        manager->on_state_changed = callback;
        manager->callback_user_data = user_data;
    }
}