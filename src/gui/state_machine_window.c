#include "state_machine_window.h"
#include <stdio.h>

// 回调函数：状态改变时更新显示
static void on_state_changed_callback(void* user_data) {
    StateMachineWindow* win = (StateMachineWindow*)user_data;
    update_state_display(win);
}

// 按钮回调函数
static void on_startup_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_startup(win->state_manager);
}

static void on_shutdown_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_shutdown(win->state_manager);
}

static void on_window_switch_clicked(GtkWidget* widget, gpointer data) {
    StateMachineWindow* win = (StateMachineWindow*)data;
    const char* window_type = gtk_button_get_label(GTK_BUTTON(widget));
    
    WindowType type;
    if (g_strcmp0(window_type, "好友列表") == 0) type = WINDOW_TYPE_FRIEND_LIST;
    else if (g_strcmp0(window_type, "聊天窗口") == 0) type = WINDOW_TYPE_CHAT;
    else if (g_strcmp0(window_type, "会议窗口") == 0) type = WINDOW_TYPE_CONFERENCE;
    else if (g_strcmp0(window_type, "群聊窗口") == 0) type = WINDOW_TYPE_GROUPCHAT;
    else if (g_strcmp0(window_type, "提示窗口") == 0) type = WINDOW_TYPE_PROMPT;
    else type = WINDOW_TYPE_FRIEND_LIST;
    
    state_transition_switch_window(win->state_manager, type);
}

static void on_command_mode_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_enter_command_mode(win->state_manager);
}

static void on_normal_mode_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_exit_command_mode(win->state_manager);
}

static void on_start_call_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_start_call(win->state_manager);
}

static void on_end_call_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_end_call(win->state_manager);
}

static void on_file_request_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_file_request(win->state_manager);
}

static void on_file_accept_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_file_accept(win->state_manager);
}

static void on_file_complete_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    StateMachineWindow* win = (StateMachineWindow*)data;
    state_transition_file_complete(win->state_manager);
}

// 创建窗口
StateMachineWindow* state_machine_window_create(void) {
    StateMachineWindow* win = malloc(sizeof(StateMachineWindow));
    if (!win) return NULL;
    
    // 创建状态管理器
    win->state_manager = state_manager_create();
    if (!win->state_manager) {
        free(win);
        return NULL;
    }
    
    // 设置回调
    state_manager_set_callback(win->state_manager, on_state_changed_callback, win);
    
    // 创建GTK窗口
    win->window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win->window), "Toxic UI 状态机演示");
    gtk_window_set_default_size(GTK_WINDOW(win->window), 800, 600);
    
    // 主垂直布局
    win->main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(win->window), win->main_box);
    gtk_container_set_border_width(GTK_CONTAINER(win->main_box), 10);
    
    // 标题
    GtkWidget* title_label = gtk_label_new("Toxic UI 状态机演示");
    PangoAttrList* attrs = pango_attr_list_new();
    pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
    pango_attr_list_insert(attrs, pango_attr_scale_new(1.5));
    gtk_label_set_attributes(GTK_LABEL(title_label), attrs);
    gtk_box_pack_start(GTK_BOX(win->main_box), title_label, FALSE, FALSE, 0);
    
    // 分隔线
    GtkWidget* separator1 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->main_box), separator1, FALSE, FALSE, 5);
    
    // 状态显示区域
    GtkWidget* state_frame = gtk_frame_new("当前状态");
    gtk_box_pack_start(GTK_BOX(win->main_box), state_frame, FALSE, FALSE, 0);
    
    GtkWidget* state_grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(state_frame), state_grid);
    gtk_grid_set_row_spacing(GTK_GRID(state_grid), 5);
    gtk_grid_set_column_spacing(GTK_GRID(state_grid), 10);
    gtk_container_set_border_width(GTK_CONTAINER(state_grid), 10);
    
    // 创建状态标签
    gtk_grid_attach(GTK_GRID(state_grid), gtk_label_new("应用状态:"), 0, 0, 1, 1);
    win->app_state_label = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(state_grid), win->app_state_label, 1, 0, 1, 1);
    
    gtk_grid_attach(GTK_GRID(state_grid), gtk_label_new("窗口类型:"), 0, 1, 1, 1);
    win->window_type_label = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(state_grid), win->window_type_label, 1, 1, 1, 1);
    
    gtk_grid_attach(GTK_GRID(state_grid), gtk_label_new("窗口活动:"), 0, 2, 1, 1);
    win->window_activity_label = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(state_grid), win->window_activity_label, 1, 2, 1, 1);
    
    gtk_grid_attach(GTK_GRID(state_grid), gtk_label_new("输入模式:"), 0, 3, 1, 1);
    win->input_mode_label = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(state_grid), win->input_mode_label, 1, 3, 1, 1);
    
    gtk_grid_attach(GTK_GRID(state_grid), gtk_label_new("连接状态:"), 0, 4, 1, 1);
    win->connection_label = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(state_grid), win->connection_label, 1, 4, 1, 1);
    
    gtk_grid_attach(GTK_GRID(state_grid), gtk_label_new("通话状态:"), 0, 5, 1, 1);
    win->call_state_label = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(state_grid), win->call_state_label, 1, 5, 1, 1);
    
    gtk_grid_attach(GTK_GRID(state_grid), gtk_label_new("文件传输:"), 0, 6, 1, 1);
    win->file_state_label = gtk_label_new("");
    gtk_grid_attach(GTK_GRID(state_grid), win->file_state_label, 1, 6, 1, 1);
    
    // 分隔线
    GtkWidget* separator2 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->main_box), separator2, FALSE, FALSE, 5);
    
    // 状态转移按钮区域
    GtkWidget* buttons_frame = gtk_frame_new("状态转移操作");
    gtk_box_pack_start(GTK_BOX(win->main_box), buttons_frame, TRUE, TRUE, 0);
    
    GtkWidget* buttons_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(buttons_frame), buttons_box);
    gtk_container_set_border_width(GTK_CONTAINER(buttons_box), 10);
    
    // 应用级状态转移
    GtkWidget* app_buttons_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(buttons_box), app_buttons_box, FALSE, FALSE, 0);
    
    win->startup_button = gtk_button_new_with_label("启动应用");
    g_signal_connect(win->startup_button, "clicked", G_CALLBACK(on_startup_clicked), win);
    gtk_box_pack_start(GTK_BOX(app_buttons_box), win->startup_button, FALSE, FALSE, 0);
    
    win->shutdown_button = gtk_button_new_with_label("关闭应用");
    g_signal_connect(win->shutdown_button, "clicked", G_CALLBACK(on_shutdown_clicked), win);
    gtk_box_pack_start(GTK_BOX(app_buttons_box), win->shutdown_button, FALSE, FALSE, 0);
    
    // 窗口切换按钮
    GtkWidget* window_label = gtk_label_new("切换窗口类型:");
    gtk_box_pack_start(GTK_BOX(buttons_box), window_label, FALSE, FALSE, 0);
    
    win->window_buttons_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(buttons_box), win->window_buttons_box, FALSE, FALSE, 0);
    
    const char* window_types[] = {"好友列表", "聊天窗口", "会议窗口", "群聊窗口", "提示窗口"};
    for (int i = 0; i < 5; i++) {
        GtkWidget* btn = gtk_button_new_with_label(window_types[i]);
        g_signal_connect(btn, "clicked", G_CALLBACK(on_window_switch_clicked), win);
        gtk_box_pack_start(GTK_BOX(win->window_buttons_box), btn, FALSE, FALSE, 0);
    }
    
    // 输入模式按钮
    GtkWidget* input_buttons_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(buttons_box), input_buttons_box, FALSE, FALSE, 0);
    
    win->command_mode_button = gtk_button_new_with_label("进入命令模式 (/)");
    g_signal_connect(win->command_mode_button, "clicked", G_CALLBACK(on_command_mode_clicked), win);
    gtk_box_pack_start(GTK_BOX(input_buttons_box), win->command_mode_button, FALSE, FALSE, 0);
    
    win->normal_mode_button = gtk_button_new_with_label("返回正常模式 (Esc)");
    g_signal_connect(win->normal_mode_button, "clicked", G_CALLBACK(on_normal_mode_clicked), win);
    gtk_box_pack_start(GTK_BOX(input_buttons_box), win->normal_mode_button, FALSE, FALSE, 0);
    
    // 通话状态按钮
    GtkWidget* call_buttons_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(buttons_box), call_buttons_box, FALSE, FALSE, 0);
    
    win->start_call_button = gtk_button_new_with_label("发起通话");
    g_signal_connect(win->start_call_button, "clicked", G_CALLBACK(on_start_call_clicked), win);
    gtk_box_pack_start(GTK_BOX(call_buttons_box), win->start_call_button, FALSE, FALSE, 0);
    
    win->end_call_button = gtk_button_new_with_label("结束通话");
    g_signal_connect(win->end_call_button, "clicked", G_CALLBACK(on_end_call_clicked), win);
    gtk_box_pack_start(GTK_BOX(call_buttons_box), win->end_call_button, FALSE, FALSE, 0);
    
    // 文件传输按钮
    GtkWidget* file_buttons_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(buttons_box), file_buttons_box, FALSE, FALSE, 0);
    
    win->file_request_button = gtk_button_new_with_label("收到文件请求");
    g_signal_connect(win->file_request_button, "clicked", G_CALLBACK(on_file_request_clicked), win);
    gtk_box_pack_start(GTK_BOX(file_buttons_box), win->file_request_button, FALSE, FALSE, 0);
    
    win->file_accept_button = gtk_button_new_with_label("接受文件");
    g_signal_connect(win->file_accept_button, "clicked", G_CALLBACK(on_file_accept_clicked), win);
    gtk_box_pack_start(GTK_BOX(file_buttons_box), win->file_accept_button, FALSE, FALSE, 0);
    
    win->file_complete_button = gtk_button_new_with_label("完成传输");
    g_signal_connect(win->file_complete_button, "clicked", G_CALLBACK(on_file_complete_clicked), win);
    gtk_box_pack_start(GTK_BOX(file_buttons_box), win->file_complete_button, FALSE, FALSE, 0);
    
    // 分隔线
    GtkWidget* separator3 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->main_box), separator3, FALSE, FALSE, 5);
    
    // 说明文字
    GtkWidget* help_label = gtk_label_new(
        "说明：这是一个Toxic UI状态机的演示程序。\n"
        "点击按钮可以触发状态转移，模拟Toxic应用的行为。\n"
        "状态转移逻辑基于《Toxic UI状态机分析.md》文档。"
    );
    gtk_label_set_line_wrap(GTK_LABEL(help_label), TRUE);
    gtk_box_pack_start(GTK_BOX(win->main_box), help_label, FALSE, FALSE, 0);
    
    // 连接窗口关闭事件
    g_signal_connect(win->window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    
    // 初始更新显示
    update_state_display(win);
    
    return win;
}

// 销毁窗口
void state_machine_window_destroy(StateMachineWindow* win) {
    if (win) {
        if (win->state_manager) {
            state_manager_destroy(win->state_manager);
        }
        free(win);
    }
}

// 显示窗口
void state_machine_window_show(StateMachineWindow* win) {
    if (win && win->window) {
        gtk_widget_show_all(win->window);
    }
}

// 更新状态显示
void update_state_display(StateMachineWindow* win) {
    if (!win || !win->state_manager) return;
    
    StateManager* sm = win->state_manager;
    
    // 更新所有标签
    gtk_label_set_text(GTK_LABEL(win->app_state_label), 
                      get_app_state_string(sm->app_state));
    gtk_label_set_text(GTK_LABEL(win->window_type_label), 
                      get_window_type_string(sm->active_window_type));
    gtk_label_set_text(GTK_LABEL(win->window_activity_label), 
                      get_window_activity_string(sm->window_activity));
    gtk_label_set_text(GTK_LABEL(win->input_mode_label), 
                      get_input_mode_string(sm->input_mode));
    gtk_label_set_text(GTK_LABEL(win->connection_label), 
                      get_connection_state_string(sm->connection_state));
    gtk_label_set_text(GTK_LABEL(win->call_state_label), 
                      get_call_state_string(sm->call_state));
    gtk_label_set_text(GTK_LABEL(win->file_state_label), 
                      get_file_state_string(sm->file_state));
}