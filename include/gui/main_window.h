/**
 * Toxic-GTK 主窗口模块
 * 
 * 这个模块定义了Toxic-GTK应用程序的主窗口。
 * 主窗口包含菜单栏、工具栏、好友列表和聊天区域。
 */

#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <gtk/gtk.h>

// 如果 libtoxic 可用，包含集成模块
#ifdef HAVE_LIBTOXIC
#include "toxic_integration.h"
#endif

/**
 * 界面状态枚举
 */
typedef enum {
    UI_STATE_WELCOME,      // 欢迎界面
    UI_STATE_CHAT,         // 好友聊天界面
    UI_STATE_GROUP_CHAT,   // 群聊界面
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
    
    // 菜单栏已移除，功能移到工具栏
    
    // 工具栏
    GtkWidget* toolbar;
    GtkWidget* home_button;             // 返回欢迎界面按钮
    GtkWidget* settings_button;
    GtkWidget* connect_button;          // 连接按钮
    GtkWidget* user_info_button;        // 本用户的信息按钮
    
    // 主内容区域（水平分割）
    GtkWidget* content_paned;
    
    // 左侧面板（垂直分割为三个区域）
    GtkWidget* left_panel;
    
    // 好友列表区域
    GtkWidget* friend_list_frame;
    GtkWidget* friend_list_scroll;
    GtkWidget* friend_list_view;
    
    // 好友列表右键菜单
    GtkWidget* friend_context_menu;
    GtkWidget* start_chat_menu_item;
    GtkWidget* delete_friend_menu_item;
    
    // 群组列表右键菜单
    GtkWidget* group_context_menu;
    GtkWidget* join_group_menu_item;
    GtkWidget* leave_group_menu_item;
    
    // 消息列表右键菜单
    GtkWidget* message_context_menu;
    GtkWidget* delete_message_menu_item;
    GtkWidget* accept_req_item;
    GtkWidget* reject_req_item;
    
    // 群组列表区域（新增）
    GtkWidget* group_list_frame;
    GtkWidget* group_list_scroll;
    GtkWidget* group_list_view;
    
    // 消息列表区域（新增）
    GtkWidget* message_list_frame;
    GtkWidget* message_list_scroll;
    GtkWidget* message_list_view;
    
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
    GtkWidget* chat_input_view;         // 多行文本输入框
    GtkWidget* chat_input_scroll;       // 输入框滚动容器
    GtkWidget* chat_send_button;
    GtkWidget* chat_upload_button;      // 上传按钮
    GtkWidget* chat_friend_label;       // 显示当前聊天好友
    GtkWidget* audio_call_button;       // 聊天界面中的音频通话按钮
    GtkWidget* video_call_button;       // 聊天界面中的视频通话按钮
    
    // 群聊界面组件
    GtkWidget* group_chat_container;
    GtkWidget* group_chat_label;        // 显示当前群聊名称
    GtkWidget* group_chat_history_scroll;
    GtkWidget* group_chat_history_view;
    GtkWidget* group_chat_input_container;
    GtkWidget* group_chat_input_view;   // 多行文本输入框
    GtkWidget* group_chat_input_scroll; // 输入框滚动容器
    GtkWidget* group_chat_send_button;
    GtkWidget* group_chat_upload_button; // 上传按钮
    
    // 状态栏（重新设计为水平布局）
    GtkWidget* status_bar;
    GtkWidget* status_box;              // 水平布局容器
    
    // 状态提示标签（左侧）
    GtkWidget* status_label;
    
    // 网络状态显示框（右侧）
    GtkWidget* network_status_box;
    GtkWidget* network_status_label;
    
    // 状态信息
    UIState current_ui_state;           // 当前界面状态
    gchar* current_status;
    gchar* current_chat_friend;
    gint friend_count;
    gboolean connected;
    
    // 用户信息
    gchar* tox_id;                      // Tox ID
    
    // 消息列表存储
    GArray* message_records;          // 消息记录数组
    GtkListStore* message_list_store; // GTK 列表存储
    gchar* username;                    // 用户名
    gchar* status_message;              // 个性签名
    gchar* avatar_path;                 // 头像路径
    gchar* data_file_path;              // Tox 数据文件路径
    
    // libtoxic 集成（如果可用）
#ifdef HAVE_LIBTOXIC
    ToxicIntegration *toxic_ctx;        // Toxic 集成上下文
#endif
    
    // 定时刷新任务
    guint refresh_timer_id;             // 5 秒定时刷新任务 ID
    gboolean is_refreshing;             // 防止重入标志
    
    // 好友本地数据存储（公钥 → FriendData）
    GHashTable* friend_storage;         // 好友持久化存储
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


/**
 * 消息类型
 */
typedef enum {
    TOXIC_GTK_MSG_TYPE_CHAT,        /**< 普通聊天消息 */
    TOXIC_GTK_MSG_TYPE_FRIEND_REQ,  /**< 好友请求 */
    TOXIC_GTK_MSG_TYPE_SYSTEM       /**< 系统消息 */
} ToxicGtkMsgType;

/**
 * 消息记录
 */
typedef struct {
    ToxicGtkMsgType type;         /**< 消息类型 */
    char sender[128];         /**< 发送者（公钥或昵称） */
    char content[1024];       /**< 消息内容 */
    char timestamp[32];       /**< 时间戳 */
    gpointer data;            /**< 附加数据（如公钥） */
    GDestroyNotify data_free; /**< 附加数据释放函数 */
} MessageRecord;

#endif // MAIN_WINDOW_H
