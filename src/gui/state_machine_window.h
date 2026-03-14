#ifndef STATE_MACHINE_WINDOW_H
#define STATE_MACHINE_WINDOW_H

#include <gtk/gtk.h>
#include "../states/state_manager.h"

// 状态机窗口结构
typedef struct {
    GtkWidget* window;
    GtkWidget* main_box;
    
    // 状态显示标签
    GtkWidget* app_state_label;
    GtkWidget* window_type_label;
    GtkWidget* window_activity_label;
    GtkWidget* input_mode_label;
    GtkWidget* connection_label;
    GtkWidget* call_state_label;
    GtkWidget* file_state_label;
    
    // 状态转移按钮
    GtkWidget* startup_button;
    GtkWidget* shutdown_button;
    GtkWidget* window_buttons_box;
    GtkWidget* command_mode_button;
    GtkWidget* normal_mode_button;
    GtkWidget* start_call_button;
    GtkWidget* end_call_button;
    GtkWidget* file_request_button;
    GtkWidget* file_accept_button;
    GtkWidget* file_complete_button;
    
    // 状态管理器
    StateManager* state_manager;
} StateMachineWindow;

// 创建状态机窗口
StateMachineWindow* state_machine_window_create(void);
void state_machine_window_destroy(StateMachineWindow* win);

// 显示窗口
void state_machine_window_show(StateMachineWindow* win);

// 更新状态显示
void update_state_display(StateMachineWindow* win);

#endif // STATE_MACHINE_WINDOW_H