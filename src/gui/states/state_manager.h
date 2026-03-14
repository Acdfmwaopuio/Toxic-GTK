#ifndef STATE_MANAGER_H
#define STATE_MANAGER_H

#include "state_definitions.h"

// 状态机结构体
typedef struct {
    AppState app_state;
    WindowType active_window_type;
    WindowActivity window_activity;
    InputMode input_mode;
    ConnectionState connection_state;
    CallState call_state;
    FileTransferState file_state;
    
    // 状态改变回调函数指针
    void (*on_state_changed)(void* user_data);
    void* callback_user_data;
} StateManager;

// 创建和销毁状态管理器
StateManager* state_manager_create(void);
void state_manager_destroy(StateManager* manager);

// 状态查询函数
const char* get_app_state_string(AppState state);
const char* get_window_type_string(WindowType type);
const char* get_window_activity_string(WindowActivity activity);
const char* get_input_mode_string(InputMode mode);
const char* get_connection_state_string(ConnectionState state);
const char* get_call_state_string(CallState state);
const char* get_file_state_string(FileTransferState state);

// 状态设置函数（模拟状态转移）
void state_set_app_state(StateManager* manager, AppState new_state);
void state_set_window_type(StateManager* manager, WindowType new_type);
void state_set_window_activity(StateManager* manager, WindowActivity new_activity);
void state_set_input_mode(StateManager* manager, InputMode new_mode);
void state_set_connection_state(StateManager* manager, ConnectionState new_state);
void state_set_call_state(StateManager* manager, CallState new_state);
void state_set_file_state(StateManager* manager, FileTransferState new_state);

// 状态转移函数（根据Toxic状态转移图）
void state_transition_startup(StateManager* manager);           // 启动初始化
void state_transition_shutdown(StateManager* manager);          // 关闭清理
void state_transition_switch_window(StateManager* manager, WindowType new_type); // 切换窗口
void state_transition_enter_command_mode(StateManager* manager); // 进入命令模式
void state_transition_exit_command_mode(StateManager* manager);  // 退出命令模式
void state_transition_start_call(StateManager* manager);        // 开始通话
void state_transition_end_call(StateManager* manager);          // 结束通话
void state_transition_file_request(StateManager* manager);      // 收到文件请求
void state_transition_file_accept(StateManager* manager);       // 接受文件传输
void state_transition_file_complete(StateManager* manager);     // 完成文件传输

// 注册状态改变回调
void state_manager_set_callback(StateManager* manager, 
                                void (*callback)(void* user_data), 
                                void* user_data);

#endif // STATE_MANAGER_H