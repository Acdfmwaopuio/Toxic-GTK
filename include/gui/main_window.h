/**
 * Toxic-GTK 主窗口模块
 * 
 * 这个模块定义了Toxic-GTK应用程序的主窗口。
 * 主窗口包含菜单栏、工具栏、好友列表和聊天区域。
 */

#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <gtk/gtk.h>

/**
 * 界面状态枚举
 */
typedef enum {
    UI_STATE_WELCOME,      // 欢迎界面
    UI_STATE_CHAT,         // 聊天界面
    UI_STATE_MANAGE        // 好友/群组管理界面
} UIState;

/**
 * 主窗口结构体
 * 
 * 包含主窗口的所有UI组件和状态。
 */
typedef struct {
    // 主窗口
    GtkWidget* window;
    
    // 主布局容器
    GtkWidget* main_box;
    
    // 菜单栏
    GtkWidget* menu_bar;
    GtkWidget* file_menu;
    GtkWidget* edit_menu;
    GtkWidget* view_menu;
    GtkWidget* friends_menu;
    GtkWidget* help_menu;
    
    // 工具栏
    GtkWidget* toolbar;
    GtkWidget* manage_friends_button;   // 原添加好友按钮，改为好友/群组管理
    GtkWidget* start_chat_button;
    GtkWidget* audio_call_button;
    GtkWidget* video_call_button;
    GtkWidget* home_button;             // 新增：返回欢迎界面按钮
    GtkWidget* settings_button;
    
    // 主内容区域（水平分割）
    GtkWidget* content_paned;
    
    // 左侧面板（好友列表）
    GtkWidget* left_panel;
    GtkWidget* friend_list_frame;
    GtkWidget* friend_list_scroll;
    GtkWidget* friend_list_view;
    
    // 右侧面板容器（动态内容）
    GtkWidget* right_panel;
    
    // 欢迎界面组件
    GtkWidget* welcome_container;
    GtkWidget* welcome_label;
    
    // 聊天界面组件
    GtkWidget* chat_container;
    GtkWidget* chat_history_scroll;
    GtkWidget* chat_history_view;
    GtkWidget* chat_input_container;
    GtkWidget* chat_input_entry;
    GtkWidget* chat_send_button;
    GtkWidget* chat_friend_label;       // 显示当前聊天好友
    
    GtkWidget* status_bar;
    
    // 网络状态显示框
    GtkWidget* network_status_box;
    GtkWidget* network_status_label;
    
    // 状态信息
    UIState current_ui_state;           // 当前界面状态
    gchar* current_status;
    gchar* current_chat_friend;
    gint friend_count;
    gboolean connected;
    
} MainWindow;

/**
 * 创建主窗口
 * 
 * 分配并初始化一个新的主窗口实例。
 * 
 * @return 新创建的主窗口指针，如果失败则返回NULL
 */
MainWindow* main_window_create(void);

/**
 * 销毁主窗口
 * 
 * 释放主窗口及其所有资源。
 * 
 * @param win 要销毁的主窗口指针
 */
void main_window_destroy(MainWindow* win);

/**
 * 显示主窗口
 * 
 * 显示主窗口及其所有子组件。
 * 
 * @param win 要显示的主窗口指针
 */
void main_window_show(MainWindow* win);

/**
 * 更新状态栏
 * 
 * 更新状态栏显示的消息。
 * 
 * @param win 主窗口指针
 * @param message 要显示的状态消息
 */
void main_window_update_status(MainWindow* win, const gchar* message);

/**
 * 设置连接状态
 * 
 * 更新UI以反映当前的连接状态。
 * 
 * @param win 主窗口指针
 * @param connected 连接状态（TRUE为已连接，FALSE为断开）
 */
void main_window_set_connection_status(MainWindow* win, gboolean connected);

/**
 * 更新好友计数
 * 
 * 更新UI中显示的好友数量。
 * 
 * @param win 主窗口指针
 * @param count 好友数量
 */
void main_window_update_friend_count(MainWindow* win, gint count);

#endif // MAIN_WINDOW_H