/**
 * Toxic-GTK 主窗口实现
 * 
 * 这个文件实现了Toxic-GTK应用程序的主窗口。
 */

#include "gui/main_window.h"
#include "friend_storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib/gstdio.h>
#include <sys/stat.h>

// 回调函数声明
static void on_window_destroy(GtkWidget* widget, gpointer data);
static void on_audio_call_clicked(GtkWidget* widget, gpointer data);
static void on_video_call_clicked(GtkWidget* widget, gpointer data);
static void on_home_clicked(GtkWidget* widget, gpointer data);
static void on_settings_clicked(GtkWidget* widget, gpointer data);
static void on_about_clicked(GtkWidget* widget, gpointer data);
static void on_quit_clicked(GtkWidget* widget, gpointer data);
static void on_connect_clicked(GtkWidget* widget, gpointer data);
static void on_user_info_clicked(GtkWidget* widget, gpointer data);
static void copy_to_clipboard(GtkWidget* widget, gpointer data);
static void edit_user_info_field(GtkWidget* widget, gpointer data);
static void upload_avatar_clicked(GtkWidget* widget, gpointer data);
static void download_avatar_clicked(GtkWidget* widget, gpointer data);
static void browse_datafile_clicked(GtkWidget* widget, gpointer data);
static void check_datafile_clicked(GtkWidget* widget, gpointer data);
static void create_datafile_clicked(GtkWidget* widget, gpointer data);
static void save_datafile_clicked(GtkWidget* widget, gpointer data);
static void on_send_message_clicked(GtkWidget* widget, gpointer data);
static void on_add_friend_clicked(GtkWidget* widget, gpointer data);
static void on_add_group_clicked(GtkWidget* widget, gpointer data);
static void on_friend_selected(GtkTreeView* tree_view, GtkTreePath* path, GtkTreeViewColumn* column, gpointer data);
static void on_friend_request_received(ToxicIntegration *ctx, 
                                        const char *public_key_hex,
                                        const char *message,
                                        void *user_data);
static gboolean show_friend_request_notification(gpointer user_data);
static void create_message_list_v2(MainWindow* win);
static void message_list_add(MainWindow* win, ToxicGtkMsgType type, 
                              const char* sender, const char* content,
                              gpointer data, GDestroyNotify data_free);
static MessageRecord* message_list_get_selected(MainWindow* win);
static void message_list_delete_selected(MainWindow* win);
static gboolean on_message_list_right_click(GtkWidget *widget, GdkEventButton *event, gpointer user_data);
static void on_message_double_click(GtkTreeView *tree_view, GtkTreePath *path, 
                                     GtkTreeViewColumn *column, gpointer user_data);
static void show_friend_request_detail(MainWindow* win, MessageRecord *msg);
static gboolean on_periodic_refresh(MainWindow* win);
static void show_message_detail(MainWindow* win, MessageRecord *msg);
static void on_accept_friend_request(GtkMenuItem *menuitem, gpointer user_data);
static void on_reject_friend_request(GtkMenuItem *menuitem, gpointer user_data);
static void on_delete_message(GtkMenuItem *menuitem, gpointer user_data);
static void update_friend_list(MainWindow* win);
static void friend_list_add(MainWindow* win, const char* name, const char* public_key, gboolean online);
static gboolean update_friend_list_delayed(gpointer user_data);
static gboolean delete_selected_message_delayed(gpointer user_data);
static void on_refresh_message_list(GtkWidget *widget, gpointer user_data);
static void on_view_friend_info(GtkMenuItem *menuitem, gpointer user_data);
static void show_friend_info_dialog(MainWindow* win);
static void on_save_friend_nick(GtkWidget *widget, gpointer user_data);
static void on_sync_friend_nick(GtkWidget *widget, gpointer user_data);
static void on_save_friend_avatar_clicked(GtkWidget *widget, gpointer data);
static gboolean on_friend_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data);
static void on_start_chat_from_menu(GtkWidget* widget, gpointer data);
static void on_delete_friend_clicked(GtkWidget* widget, gpointer data);
static void create_group_context_menu(MainWindow* win);
static gboolean on_group_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data);
static void on_join_group_clicked(GtkWidget* widget, gpointer data);
static void on_leave_group_clicked(GtkWidget* widget, gpointer data);
static void create_message_context_menu(MainWindow* win);
static gboolean on_message_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data);
static void on_goto_chat_clicked(GtkWidget* widget, gpointer data);
static void on_delete_message_clicked(GtkWidget* widget, gpointer data);
static void on_group_double_clicked(GtkTreeView* tree_view, GtkTreePath* path, GtkTreeViewColumn* column, gpointer data);
static void on_message_double_clicked(GtkTreeView* tree_view, GtkTreePath* path, GtkTreeViewColumn* column, gpointer data);
static void on_upload_clicked(GtkWidget* widget, gpointer data);
static gboolean on_chat_input_key_pressed(GtkWidget* widget, GdkEventKey* event, gpointer data);
static void on_chat_input_changed(GtkTextBuffer* buffer, gpointer data);
static void adjust_input_height(MainWindow* win, GtkWidget* input_view);

// UI创建函数声明
static void create_toolbar(MainWindow* win);
static void create_left_panel(MainWindow* win);
static void create_group_list(MainWindow* win);
static void create_message_list(MainWindow* win);
static void create_friend_context_menu(MainWindow* win);
static void create_group_context_menu(MainWindow* win);
static void create_message_context_menu(MainWindow* win);
static void create_right_panel(MainWindow* win);
static void create_status_bar(MainWindow* win);
static void create_network_status_box(MainWindow* win);
static void show_user_info_dialog(MainWindow* win);
static void create_welcome_interface(MainWindow* win);
static void create_chat_interface(MainWindow* win);
static void create_group_chat_interface(MainWindow* win);
static void switch_to_welcome_interface(MainWindow* win);
static void switch_to_chat_interface(MainWindow* win, const gchar* friend_name);
static void switch_to_group_chat_interface(MainWindow* win, const gchar* group_name);

/**
 * 创建主窗口
 */
MainWindow* main_window_create(void) {
    MainWindow* win = malloc(sizeof(MainWindow));
    if (!win) {
        fprintf(stderr, "错误: 内存分配失败\n");
        return NULL;
    }
    
    // 初始化所有指针为NULL
    memset(win, 0, sizeof(MainWindow));
    
    // 初始化默认值
    win->current_ui_state = UI_STATE_WELCOME;  // 初始为欢迎界面
    win->current_status = g_strdup("就绪");
    win->current_chat_friend = NULL;
    win->friend_count = 0;
    win->connected = FALSE;
    
    // 初始化用户信息
    win->tox_id = g_strdup("未连接");
    win->username = g_strdup("OpenClaw-Bot");
    win->status_message = g_strdup("在线");
    win->avatar_path = NULL;
    win->data_file_path = g_build_filename(g_get_user_data_dir(), "toxic-gtk", "profile.tox", NULL);
    
    // 初始化 libtoxic 集成（如果可用）
#ifdef HAVE_LIBTOXIC
    win->toxic_ctx = NULL;  // 稍后在 show 时初始化
#endif
    
    // 加载好友持久化存储
    win->friend_storage = friend_storage_load();
    
    // 创建主窗口
    win->window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win->window), "Toxic-GTK");
    gtk_window_set_default_size(GTK_WINDOW(win->window), 1000, 700);
    gtk_window_set_position(GTK_WINDOW(win->window), GTK_WIN_POS_CENTER);
    
    // 连接窗口销毁事件
    g_signal_connect(win->window, "destroy", G_CALLBACK(on_window_destroy), win);
    
    // 创建主垂直布局容器
    win->main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(win->window), win->main_box);
    
    // 创建工具栏（包含Home、设置、关于、退出按钮）
    create_toolbar(win);
    
    // 创建分隔线
    GtkWidget* separator1 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->main_box), separator1, FALSE, FALSE, 0);
    
    // 创建主内容区域（水平分割面板）
    win->content_paned = gtk_paned_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->main_box), win->content_paned, TRUE, TRUE, 0);
    gtk_paned_set_position(GTK_PANED(win->content_paned), 250); // 左侧面板宽度250像素
    
    // 创建左侧面板（好友列表）
    create_left_panel(win);
    
    // 创建右侧面板（聊天/欢迎区域）
    create_right_panel(win);
    
    // 创建分隔线
    GtkWidget* separator2 = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->main_box), separator2, FALSE, FALSE, 0);
    
    // 创建状态栏（包含网络状态显示框）
    create_status_bar(win);
    
    // 初始化定时刷新任务
    win->refresh_timer_id = 0;
    win->is_refreshing = FALSE;
    
    return win;
}



/**
 * 创建工具栏
 */
static void create_toolbar(MainWindow* win) {
    win->toolbar = gtk_toolbar_new();
    gtk_toolbar_set_style(GTK_TOOLBAR(win->toolbar), GTK_TOOLBAR_ICONS);
    gtk_box_pack_start(GTK_BOX(win->main_box), win->toolbar, FALSE, FALSE, 0);
    
    // Home按钮（返回欢迎界面）
    GtkToolItem* home_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("go-home", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "返回首页"
    );
    win->home_button = GTK_WIDGET(home_item);
    g_signal_connect(win->home_button, "clicked", G_CALLBACK(on_home_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), home_item, -1);
    
    // 设置按钮
    GtkToolItem* settings_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("preferences-system", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "设置"
    );
    win->settings_button = GTK_WIDGET(settings_item);
    g_signal_connect(win->settings_button, "clicked", G_CALLBACK(on_settings_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), settings_item, -1);
    
    // 分隔符
    GtkToolItem* separator = gtk_separator_tool_item_new();
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), separator, -1);
    
    // 关于按钮
    GtkToolItem* about_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("help-about", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "关于"
    );
    GtkWidget* about_button = GTK_WIDGET(about_item);
    g_signal_connect(about_button, "clicked", G_CALLBACK(on_about_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), about_item, -1);
    
    // 连接按钮
    GtkToolItem* connect_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("network-wireless", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "连接"
    );
    win->connect_button = GTK_WIDGET(connect_item);
    g_signal_connect(win->connect_button, "clicked", G_CALLBACK(on_connect_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), connect_item, -1);
    
    // 本用户的信息按钮（显示弹窗）
    GtkToolItem* user_info_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("avatar-default", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "本用户的信息"
    );
    win->user_info_button = GTK_WIDGET(user_info_item);
    
    // 连接按钮点击事件
    g_signal_connect(win->user_info_button, "clicked", G_CALLBACK(on_user_info_clicked), win);
    
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), user_info_item, -1);
    
    // 可伸缩分隔符（将退出按钮推到右侧）
    GtkToolItem* flex_separator = gtk_separator_tool_item_new();
    gtk_separator_tool_item_set_draw(GTK_SEPARATOR_TOOL_ITEM(flex_separator), FALSE); // 不绘制分隔线
    gtk_tool_item_set_expand(GTK_TOOL_ITEM(flex_separator), TRUE); // 可伸缩
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), flex_separator, -1);
    
    // 退出按钮（现在在右侧）
    GtkToolItem* quit_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("application-exit", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "退出"
    );
    GtkWidget* quit_button = GTK_WIDGET(quit_item);
    g_signal_connect(quit_button, "clicked", G_CALLBACK(on_quit_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), quit_item, -1);
}

/**
 * 创建群组列表
 */
static void create_group_list(MainWindow* win) {
    // 群组列表框架
    win->group_list_frame = gtk_frame_new("群组列表");
    gtk_box_pack_start(GTK_BOX(win->left_panel), win->group_list_frame, TRUE, TRUE, 0);
    
    // 滚动窗口
    win->group_list_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->group_list_scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->group_list_scroll), 100);
    gtk_container_add(GTK_CONTAINER(win->group_list_frame), win->group_list_scroll);
    
    // 群组列表视图（树状视图）
    win->group_list_view = gtk_tree_view_new();
    gtk_container_add(GTK_CONTAINER(win->group_list_scroll), win->group_list_view);
    
    // 设置树状视图列
    GtkTreeViewColumn* column;
    GtkCellRenderer* renderer;
    
    // 状态列
    renderer = gtk_cell_renderer_pixbuf_new();
    column = gtk_tree_view_column_new_with_attributes("状态", renderer, "icon-name", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->group_list_view), column);
    
    // 名称列
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("名称", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->group_list_view), column);
    
    // 成员数列
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("成员", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->group_list_view), column);
    
    // 创建模型并设置数据
    GtkListStore* store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    gtk_tree_view_set_model(GTK_TREE_VIEW(win->group_list_view), GTK_TREE_MODEL(store));
    g_object_unref(store);
    
    // 添加示例数据
    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                      0, "system-users",
                      1, "开发团队",
                      2, "5人", -1);
    
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                      0, "system-users",
                      1, "游戏群组",
                      2, "12人", -1);
    
    // 在群组列表底部添加"添加群组"按钮
    GtkWidget* add_group_button = gtk_button_new_with_label("添加群组");
    g_signal_connect(add_group_button, "clicked", G_CALLBACK(on_add_group_clicked), win);
    gtk_box_pack_start(GTK_BOX(win->left_panel), add_group_button, FALSE, FALSE, 5);
    
    // 为群组列表添加上下文菜单
    create_group_context_menu(win);
    
    // 连接右键点击事件
    g_signal_connect(win->group_list_view, "button-press-event", 
                    G_CALLBACK(on_group_button_press), win);
    
    // 连接双击事件（进入群聊）
    g_signal_connect(win->group_list_view, "row-activated", 
                    G_CALLBACK(on_group_double_clicked), win);
}

/**
 * 创建消息列表
 */
static void create_message_list(MainWindow* win) {
    // 消息列表框架
    win->message_list_frame = gtk_frame_new("消息列表");
    gtk_box_pack_start(GTK_BOX(win->left_panel), win->message_list_frame, TRUE, TRUE, 0);
    
    // 滚动窗口
    win->message_list_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->message_list_scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->message_list_scroll), 100);
    gtk_container_add(GTK_CONTAINER(win->message_list_frame), win->message_list_scroll);
    
    // 消息列表视图（树状视图）
    win->message_list_view = gtk_tree_view_new();
    gtk_container_add(GTK_CONTAINER(win->message_list_scroll), win->message_list_view);
    
    // 设置树状视图列
    GtkTreeViewColumn* column;
    GtkCellRenderer* renderer;
    
    // 类型列
    renderer = gtk_cell_renderer_pixbuf_new();
    column = gtk_tree_view_column_new_with_attributes("类型", renderer, "icon-name", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->message_list_view), column);
    
    // 发送者列
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("发送者", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->message_list_view), column);
    
    // 预览列
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("预览", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->message_list_view), column);
    
    // 创建模型并设置数据
    GtkListStore* store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    gtk_tree_view_set_model(GTK_TREE_VIEW(win->message_list_view), GTK_TREE_MODEL(store));
    g_object_unref(store);
    
    // 添加示例数据
    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                      0, "mail-unread",
                      1, "示例好友",
                      2, "你好！", -1);
    
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                      0, "mail-unread",
                      1, "开发团队",
                      2, "会议通知", -1);
    
    // 为消息列表添加上下文菜单
    create_message_context_menu(win);
    
    // 连接右键点击事件
    g_signal_connect(win->message_list_view, "button-press-event", 
                    G_CALLBACK(on_message_button_press), win);
    
    // 连接双击事件（转到对应聊天）
    g_signal_connect(win->message_list_view, "row-activated", 
                    G_CALLBACK(on_message_double_clicked), win);
}

/**
 * 创建左侧面板（分为三个区域：好友列表、群组列表、消息列表）
 */
static void create_left_panel(MainWindow* win) {
    win->left_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(win->left_panel), 5);
    gtk_paned_add1(GTK_PANED(win->content_paned), win->left_panel);
    
    // 好友列表框架
    win->friend_list_frame = gtk_frame_new("好友列表");
    gtk_box_pack_start(GTK_BOX(win->left_panel), win->friend_list_frame, TRUE, TRUE, 0);
    
    // 滚动窗口
    win->friend_list_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->friend_list_scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->friend_list_scroll), 150);
    gtk_container_add(GTK_CONTAINER(win->friend_list_frame), win->friend_list_scroll);
    
    // 好友列表视图（树状视图）
    win->friend_list_view = gtk_tree_view_new();
    gtk_container_add(GTK_CONTAINER(win->friend_list_scroll), win->friend_list_view);
    
    // 设置树状视图列
    GtkTreeViewColumn* column;
    GtkCellRenderer* renderer;
    
    // 状态列
    renderer = gtk_cell_renderer_pixbuf_new();
    column = gtk_tree_view_column_new_with_attributes("状态", renderer, "icon-name", 0, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->friend_list_view), column);
    
    // 名称列
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("名称", renderer, "text", 1, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->friend_list_view), column);
    
    // 状态消息列
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("状态消息", renderer, "text", 2, NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->friend_list_view), column);
    
    // 创建模型并设置数据（添加公钥列，隐藏）
    // 列：0=状态图标，1=名称，2=状态文字，3=公钥（隐藏）
    GtkListStore* store = gtk_list_store_new(4, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
    gtk_tree_view_set_model(GTK_TREE_VIEW(win->friend_list_view), GTK_TREE_MODEL(store));
    g_object_unref(store);
    
    // 添加示例数据
    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                      0, "user-available",
                      1, "示例好友",
                      2, "在线", -1);
    
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                      0, "user-offline",
                      1, "另一个好友",
                      2, "离线", -1);
    
    // 连接好友选择事件
    g_signal_connect(win->friend_list_view, "row-activated", 
                    G_CALLBACK(on_friend_selected), win);
    
    // 添加上下文菜单（右键菜单）
    create_friend_context_menu(win);
    
    // 连接右键点击事件
    g_signal_connect(win->friend_list_view, "button-press-event", 
                    G_CALLBACK(on_friend_button_press), win);
    
    // 在好友列表底部添加"添加好友"按钮
    GtkWidget* add_friend_button = gtk_button_new_with_label("添加好友");
    g_signal_connect(add_friend_button, "clicked", G_CALLBACK(on_add_friend_clicked), win);
    gtk_box_pack_start(GTK_BOX(win->left_panel), add_friend_button, FALSE, FALSE, 5);
    
    // 创建群组列表
    create_group_list(win);
    
    // 创建消息列表
    create_message_list_v2(win);
}

/**
 * 创建右侧面板容器
 */
static void create_right_panel(MainWindow* win) {
    // 使用GtkStack作为右侧面板，专门用于界面切换
    win->right_panel = gtk_stack_new();
    gtk_container_set_border_width(GTK_CONTAINER(win->right_panel), 5);
    gtk_paned_add2(GTK_PANED(win->content_paned), win->right_panel);
    
    // 设置切换动画
    gtk_stack_set_transition_type(GTK_STACK(win->right_panel), GTK_STACK_TRANSITION_TYPE_SLIDE_LEFT_RIGHT);
    gtk_stack_set_transition_duration(GTK_STACK(win->right_panel), 200);
    
    // 创建所有界面
    create_welcome_interface(win);
    create_chat_interface(win);
    create_group_chat_interface(win);
    
    // 将所有界面添加到GtkStack中
    // GtkStack会自动管理显示/隐藏，一次只显示一个页面，隐藏页面不占据空间
    
    // 欢迎界面
    gtk_stack_add_titled(GTK_STACK(win->right_panel), 
                        win->welcome_container,
                        "welcome",
                        "欢迎");
    
    // 聊天界面
    gtk_stack_add_titled(GTK_STACK(win->right_panel), 
                        win->chat_container,
                        "chat",
                        "聊天");
    
    // 群聊界面
    gtk_stack_add_titled(GTK_STACK(win->right_panel), 
                        win->group_chat_container,
                        "group_chat",
                        "群聊");
    
    // 初始显示欢迎界面
    gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "welcome");
    
    // 设置初始状态
    win->current_ui_state = UI_STATE_WELCOME;
    main_window_update_status(win, "欢迎界面");
}

/**
 * 创建欢迎界面
 */
static void create_welcome_interface(MainWindow* win) {
    win->welcome_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(win->welcome_container), 10);
    
    // 欢迎标签
    win->welcome_label = gtk_label_new(
        "欢迎使用 Toxic-GTK!\n\n"
        "这是一个基于 Toxic 和 GTK 3 的即时通讯客户端。\n\n"
        "功能包括:\n"
        "- 安全的端到端加密通信\n"
        "- 好友列表管理\n"
        "- 一对一文本聊天\n"
        "- 群组聊天\n"
        "- 音频和视频通话\n"
        "- 文件传输\n\n"
        "从左侧的好友列表中选择一个好友/群组开始使用\n"
    );
    gtk_label_set_justify(GTK_LABEL(win->welcome_label), GTK_JUSTIFY_CENTER);
    gtk_label_set_line_wrap(GTK_LABEL(win->welcome_label), TRUE);
    gtk_box_pack_start(GTK_BOX(win->welcome_container), win->welcome_label, TRUE, TRUE, 0);
    
    // 设置标签样式
    PangoAttrList* attrs = pango_attr_list_new();
    pango_attr_list_insert(attrs, pango_attr_scale_new(1.2));
    pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
    gtk_label_set_attributes(GTK_LABEL(win->welcome_label), attrs);
}

/**
 * 创建聊天界面
 */
static void create_chat_interface(MainWindow* win) {
    win->chat_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    
    // 聊天标题容器（水平布局：左侧标签，右侧按钮）
    GtkWidget* chat_title_container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(win->chat_container), chat_title_container, FALSE, FALSE, 0);
    
    // 当前聊天好友标签（左侧）
    win->chat_friend_label = gtk_label_new("与 未选择好友 的聊天");
    gtk_label_set_xalign(GTK_LABEL(win->chat_friend_label), 0.0); // 左对齐
    PangoAttrList* attrs = pango_attr_list_new();
    pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
    gtk_label_set_attributes(GTK_LABEL(win->chat_friend_label), attrs);
    gtk_box_pack_start(GTK_BOX(chat_title_container), win->chat_friend_label, TRUE, TRUE, 0);
    
    // 音频通话按钮（右侧）
    win->audio_call_button = gtk_button_new();
    GtkWidget* audio_icon = gtk_image_new_from_icon_name("audio-headset", GTK_ICON_SIZE_BUTTON);
    gtk_button_set_image(GTK_BUTTON(win->audio_call_button), audio_icon);
    gtk_widget_set_tooltip_text(win->audio_call_button, "音频通话");
    g_signal_connect(win->audio_call_button, "clicked", G_CALLBACK(on_audio_call_clicked), win);
    gtk_box_pack_end(GTK_BOX(chat_title_container), win->audio_call_button, FALSE, FALSE, 0);
    
    // 视频通话按钮（右侧）
    win->video_call_button = gtk_button_new();
    GtkWidget* video_icon = gtk_image_new_from_icon_name("camera-web", GTK_ICON_SIZE_BUTTON);
    gtk_button_set_image(GTK_BUTTON(win->video_call_button), video_icon);
    gtk_widget_set_tooltip_text(win->video_call_button, "视频通话");
    g_signal_connect(win->video_call_button, "clicked", G_CALLBACK(on_video_call_clicked), win);
    gtk_box_pack_end(GTK_BOX(chat_title_container), win->video_call_button, FALSE, FALSE, 0);
    
    // 分隔线
    GtkWidget* separator = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->chat_container), separator, FALSE, FALSE, 5);
    
    // 聊天历史标签
    GtkWidget* chat_history_label = gtk_label_new("聊天历史");
    gtk_label_set_xalign(GTK_LABEL(chat_history_label), 0.0); // 左对齐
    gtk_box_pack_start(GTK_BOX(win->chat_container), chat_history_label, FALSE, FALSE, 0);
    
    // 聊天历史滚动窗口
    win->chat_history_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->chat_history_scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->chat_history_scroll), 300);
    gtk_box_pack_start(GTK_BOX(win->chat_container), win->chat_history_scroll, TRUE, TRUE, 0);
    
    // 聊天历史文本视图
    win->chat_history_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(win->chat_history_view), FALSE); // 只读
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(win->chat_history_view), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(win->chat_history_view), GTK_WRAP_WORD_CHAR);
    gtk_container_add(GTK_CONTAINER(win->chat_history_scroll), win->chat_history_view);
    
    // 初始聊天历史为空
    GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(win->chat_history_view));
    gtk_text_buffer_set_text(buffer, "选择好友后，聊天历史将显示在这里。\n", -1);
    
    // 输入区域容器（垂直布局：输入框在上，按钮区域在下）
    win->chat_input_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(win->chat_container), win->chat_input_container, FALSE, FALSE, 0);
    
    // 消息输入框滚动容器
    win->chat_input_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->chat_input_scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_NEVER);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->chat_input_scroll), 80);
    gtk_scrolled_window_set_max_content_height(GTK_SCROLLED_WINDOW(win->chat_input_scroll), 200);
    gtk_box_pack_start(GTK_BOX(win->chat_input_container), win->chat_input_scroll, TRUE, TRUE, 0);
    
    // 消息输入框（多行文本视图）
    win->chat_input_view = gtk_text_view_new();
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(win->chat_input_view), GTK_WRAP_WORD_CHAR);
    gtk_text_view_set_editable(GTK_TEXT_VIEW(win->chat_input_view), TRUE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(win->chat_input_view), TRUE);
    gtk_container_add(GTK_CONTAINER(win->chat_input_scroll), win->chat_input_view);
    
    // 设置占位符文本（通过文本缓冲区实现）
    GtkTextBuffer* input_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(win->chat_input_view));
    gtk_text_buffer_set_text(input_buffer, "", -1);
    
    // 连接键盘事件（处理 Shift+Enter）
    g_signal_connect(win->chat_input_view, "key-press-event", G_CALLBACK(on_chat_input_key_pressed), win);
    
    // 连接文本变化事件（自动调整高度）
    g_signal_connect(input_buffer, "changed", G_CALLBACK(on_chat_input_changed), win);
    
    // 按钮区域（水平布局：发送按钮和上传按钮）
    GtkWidget* chat_button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(win->chat_input_container), chat_button_box, FALSE, FALSE, 0);
    
    // 发送按钮
    win->chat_send_button = gtk_button_new_with_label("发送");
    gtk_box_pack_start(GTK_BOX(chat_button_box), win->chat_send_button, TRUE, TRUE, 0);
    
    // 上传按钮
    win->chat_upload_button = gtk_button_new_with_label("上传");
    gtk_box_pack_start(GTK_BOX(chat_button_box), win->chat_upload_button, TRUE, TRUE, 0);
    
    // 连接发送按钮的回调函数
    g_signal_connect(win->chat_send_button, "clicked", G_CALLBACK(on_send_message_clicked), win);
    
    // 连接上传按钮的回调函数（空壳）
    g_signal_connect(win->chat_upload_button, "clicked", G_CALLBACK(on_upload_clicked), win);
}

/**
 * 创建群聊界面
 */
static void create_group_chat_interface(MainWindow* win) {
    win->group_chat_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    
    // 群聊标题容器
    GtkWidget* group_chat_title_container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(win->group_chat_container), group_chat_title_container, FALSE, FALSE, 0);
    
    // 当前群聊标签
    win->group_chat_label = gtk_label_new("群聊: 未选择群组");
    gtk_label_set_xalign(GTK_LABEL(win->group_chat_label), 0.0); // 左对齐
    PangoAttrList* attrs = pango_attr_list_new();
    pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
    gtk_label_set_attributes(GTK_LABEL(win->group_chat_label), attrs);
    gtk_box_pack_start(GTK_BOX(group_chat_title_container), win->group_chat_label, TRUE, TRUE, 0);
    
    // 分隔线
    GtkWidget* separator = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_pack_start(GTK_BOX(win->group_chat_container), separator, FALSE, FALSE, 5);
    
    // 群聊历史标签
    GtkWidget* group_chat_history_label = gtk_label_new("群聊历史");
    gtk_label_set_xalign(GTK_LABEL(group_chat_history_label), 0.0); // 左对齐
    gtk_box_pack_start(GTK_BOX(win->group_chat_container), group_chat_history_label, FALSE, FALSE, 0);
    
    // 群聊历史滚动窗口
    win->group_chat_history_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->group_chat_history_scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->group_chat_history_scroll), 300);
    gtk_box_pack_start(GTK_BOX(win->group_chat_container), win->group_chat_history_scroll, TRUE, TRUE, 0);
    
    // 群聊历史文本视图
    win->group_chat_history_view = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(win->group_chat_history_view), FALSE); // 只读
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(win->group_chat_history_view), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(win->group_chat_history_view), GTK_WRAP_WORD_CHAR);
    gtk_container_add(GTK_CONTAINER(win->group_chat_history_scroll), win->group_chat_history_view);
    
    // 初始群聊历史为空
    GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(win->group_chat_history_view));
    gtk_text_buffer_set_text(buffer, "选择群组后，群聊历史将显示在这里。\n", -1);
    
    // 输入区域容器（垂直布局：输入框在上，按钮区域在下）
    win->group_chat_input_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(win->group_chat_container), win->group_chat_input_container, FALSE, FALSE, 0);
    
    // 消息输入框滚动容器
    win->group_chat_input_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->group_chat_input_scroll),
                                  GTK_POLICY_AUTOMATIC, GTK_POLICY_NEVER);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->group_chat_input_scroll), 80);
    gtk_scrolled_window_set_max_content_height(GTK_SCROLLED_WINDOW(win->group_chat_input_scroll), 200);
    gtk_box_pack_start(GTK_BOX(win->group_chat_input_container), win->group_chat_input_scroll, TRUE, TRUE, 0);
    
    // 消息输入框（多行文本视图）
    win->group_chat_input_view = gtk_text_view_new();
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(win->group_chat_input_view), GTK_WRAP_WORD_CHAR);
    gtk_text_view_set_editable(GTK_TEXT_VIEW(win->group_chat_input_view), TRUE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(win->group_chat_input_view), TRUE);
    gtk_container_add(GTK_CONTAINER(win->group_chat_input_scroll), win->group_chat_input_view);
    
    // 设置占位符文本（通过文本缓冲区实现）
    GtkTextBuffer* group_input_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(win->group_chat_input_view));
    gtk_text_buffer_set_text(group_input_buffer, "", -1);
    
    // 连接键盘事件（处理 Shift+Enter）
    g_signal_connect(win->group_chat_input_view, "key-press-event", G_CALLBACK(on_chat_input_key_pressed), win);
    
    // 连接文本变化事件（自动调整高度）
    g_signal_connect(group_input_buffer, "changed", G_CALLBACK(on_chat_input_changed), win);
    
    // 按钮区域（水平布局：发送按钮和上传按钮）
    GtkWidget* group_chat_button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(win->group_chat_input_container), group_chat_button_box, FALSE, FALSE, 0);
    
    // 发送按钮
    win->group_chat_send_button = gtk_button_new_with_label("发送");
    gtk_box_pack_start(GTK_BOX(group_chat_button_box), win->group_chat_send_button, TRUE, TRUE, 0);
    
    // 上传按钮
    win->group_chat_upload_button = gtk_button_new_with_label("上传");
    gtk_box_pack_start(GTK_BOX(group_chat_button_box), win->group_chat_upload_button, TRUE, TRUE, 0);
    
    // 连接发送按钮的回调函数（暂时使用相同的回调函数）
    g_signal_connect(win->group_chat_send_button, "clicked", G_CALLBACK(on_send_message_clicked), win);
    
    // 连接上传按钮的回调函数（空壳）
    g_signal_connect(win->group_chat_upload_button, "clicked", G_CALLBACK(on_upload_clicked), win);
}

/**
 * 切换到欢迎界面
 */
static void switch_to_welcome_interface(MainWindow* win) {
    if (!win) {
        printf("ERROR: switch_to_welcome_interface: win指针为NULL\n");
        return;
    }
    
    printf("DEBUG: 切换到欢迎界面\n");
    win->current_ui_state = UI_STATE_WELCOME;
    
    if (!win->right_panel) {
        printf("ERROR: switch_to_welcome_interface: right_panel为NULL\n");
        return;
    }
    
    // 使用GtkStack切换到欢迎界面
    gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "welcome");
    
    // 更新状态
    main_window_update_status(win, "欢迎界面");
    printf("DEBUG: 欢迎界面切换完成\n");
}

/**
 * 切换到聊天界面
 */
static void switch_to_chat_interface(MainWindow* win, const gchar* friend_name) {
    printf("DEBUG: 切换到聊天界面，好友: %s\n", friend_name);
    win->current_ui_state = UI_STATE_CHAT;
    
    // 更新当前聊天好友
    if (win->current_chat_friend) {
        g_free(win->current_chat_friend);
    }
    win->current_chat_friend = g_strdup(friend_name);
    
    if (win->chat_friend_label) {
        // 更新聊天好友标签
        gchar* label_text = g_strdup_printf("与 %s 的聊天", friend_name);
        gtk_label_set_text(GTK_LABEL(win->chat_friend_label), label_text);
        g_free(label_text);
    }
    
    if (!win->right_panel) {
        printf("ERROR: switch_to_chat_interface: right_panel为NULL\n");
        return;
    }
    
    // 使用GtkStack切换到聊天界面
    gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "chat");
    
    // 更新聊天历史（这里可以加载实际的聊天历史）
    GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(win->chat_history_view));
    
    // 不清空历史，而是显示示例历史
    // 在实际应用中，这里应该加载与friend_name对应的聊天历史
    gtk_text_buffer_set_text(buffer, "", -1); // 清空历史
    
    // 添加示例聊天历史
    GtkTextIter buffer_iter;
    gtk_text_buffer_get_end_iter(buffer, &buffer_iter);
    
    gchar* welcome_msg = g_strdup_printf("你已开始与 %s 聊天。\n", friend_name);
    gtk_text_buffer_insert(buffer, &buffer_iter, welcome_msg, -1);
    g_free(welcome_msg);
    
    // 更新状态
    gchar* status = g_strdup_printf("正在与 %s 聊天", friend_name);
    main_window_update_status(win, status);
    g_free(status);
    printf("DEBUG: 聊天界面切换完成\n");
}

/**
 * 切换到群聊界面
 */
static void switch_to_group_chat_interface(MainWindow* win, const gchar* group_name) {
    printf("DEBUG: 切换到群聊界面，群组: %s\n", group_name);
    win->current_ui_state = UI_STATE_GROUP_CHAT;
    
    if (win->group_chat_label) {
        // 更新群聊标签
        gchar* label_text = g_strdup_printf("群聊: %s", group_name);
        gtk_label_set_text(GTK_LABEL(win->group_chat_label), label_text);
        g_free(label_text);
    }
    
    if (!win->right_panel) {
        printf("ERROR: switch_to_group_chat_interface: right_panel为NULL\n");
        return;
    }
    
    // 使用GtkStack切换到群聊界面
    gtk_stack_set_visible_child_name(GTK_STACK(win->right_panel), "group_chat");
    
    // 更新群聊历史（这里可以加载实际的群聊历史）
    GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(win->group_chat_history_view));
    
    // 不清空历史，而是显示示例历史
    // 在实际应用中，这里应该加载与group_name对应的群聊历史
    gtk_text_buffer_set_text(buffer, "", -1); // 清空历史
    
    // 添加示例群聊历史
    GtkTextIter buffer_iter;
    gtk_text_buffer_get_end_iter(buffer, &buffer_iter);
    
    gchar* welcome_msg = g_strdup_printf("你已加入群组 %s 的聊天。\n", group_name);
    gtk_text_buffer_insert(buffer, &buffer_iter, welcome_msg, -1);
    g_free(welcome_msg);
    
    // 更新状态
    gchar* status = g_strdup_printf("正在参与群组 %s 的聊天", group_name);
    main_window_update_status(win, status);
    g_free(status);
    printf("DEBUG: 群聊界面切换完成\n");
}

/**
 * 创建状态栏（重新设计为水平布局，左侧状态提示，右侧网络状态）
 */
static void create_status_bar(MainWindow* win) {
    // 创建水平布局容器
    win->status_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_container_set_border_width(GTK_CONTAINER(win->status_box), 5);
    
    // 使用CSS设置背景颜色（浅灰色）
    GtkCssProvider* css_provider = gtk_css_provider_new();
    const gchar* css_data = 
        "box {"
        "  background-color: #f0f0f0;"
        "}";
    gtk_css_provider_load_from_data(css_provider, css_data, -1, NULL);
    gtk_style_context_add_provider(gtk_widget_get_style_context(win->status_box),
                                  GTK_STYLE_PROVIDER(css_provider),
                                  GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css_provider);
    
    // 左侧：状态提示标签
    win->status_label = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(win->status_label), 0.0); // 左对齐
    gtk_label_set_ellipsize(GTK_LABEL(win->status_label), PANGO_ELLIPSIZE_END); // 文本过长时显示省略号
    gtk_box_pack_start(GTK_BOX(win->status_box), win->status_label, TRUE, TRUE, 0);
    
    // 右侧：网络状态显示框
    create_network_status_box(win);
    
    // 将状态框添加到主布局
    gtk_box_pack_start(GTK_BOX(win->main_box), win->status_box, FALSE, FALSE, 0);
    
    // 设置初始状态
    if (win->current_status) {
        gtk_label_set_text(GTK_LABEL(win->status_label), win->current_status);
    }
}

/**
 * 创建网络状态显示框（现在作为状态栏的一部分，位于右侧）
 */
static void create_network_status_box(MainWindow* win) {
    // 创建水平布局容器
    win->network_status_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    
    // 网络状态标签
    GtkWidget* network_label = gtk_label_new("网络状态:");
    gtk_label_set_xalign(GTK_LABEL(network_label), 0.0);
    gtk_box_pack_start(GTK_BOX(win->network_status_box), network_label, FALSE, FALSE, 0);
    
    // 网络状态值标签
    win->network_status_label = gtk_label_new("断开");
    gtk_label_set_xalign(GTK_LABEL(win->network_status_label), 0.0);
    
    // 使用CSS设置断开状态的颜色（红色）
    GtkCssProvider* css_provider = gtk_css_provider_new();
    const gchar* css_data = 
        "label {"
        "  color: #ff0000;"
        "}";
    gtk_css_provider_load_from_data(css_provider, css_data, -1, NULL);
    gtk_style_context_add_provider(gtk_widget_get_style_context(win->network_status_label),
                                  GTK_STYLE_PROVIDER(css_provider),
                                  GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    g_object_unref(css_provider);
    
    gtk_box_pack_start(GTK_BOX(win->network_status_box), win->network_status_label, FALSE, FALSE, 0);
    
    // 添加到状态框的右侧
    gtk_box_pack_end(GTK_BOX(win->status_box), win->network_status_box, FALSE, FALSE, 0);
}

/**
 * 创建用户信息菜单
 */
/**
 * 显示用户信息对话框
 */
static void show_user_info_dialog(MainWindow* win) {
    printf("显示用户信息对话框\n");
    
    // 创建对话框
    GtkWidget* dialog = gtk_dialog_new_with_buttons(
        "本用户的信息",
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        "_关闭", GTK_RESPONSE_CLOSE,
        NULL
    );
    
    // 设置对话框大小
    gtk_window_set_default_size(GTK_WINDOW(dialog), 500, 350);
    
    // 获取对话框内容区域
    GtkWidget* content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    // 创建垂直布局容器
    GtkWidget* vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(vbox), 10);
    gtk_container_add(GTK_CONTAINER(content_area), vbox);
    
    // 创建头像区域
    GtkWidget* avatar_frame = gtk_frame_new("头像");
    gtk_box_pack_start(GTK_BOX(vbox), avatar_frame, FALSE, FALSE, 0);
    
    GtkWidget* avatar_main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(avatar_main_box), 10);
    gtk_container_add(GTK_CONTAINER(avatar_frame), avatar_main_box);
    
    // 头像图片显示区域（垂直布局：图片在上，路径和按钮在下）
    GtkWidget* avatar_image_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_box_pack_start(GTK_BOX(avatar_main_box), avatar_image_container, FALSE, FALSE, 0);
    
    // 头像图片
    GtkWidget* avatar_image = NULL;
    if (win->avatar_path && win->avatar_path[0] != '\0') {
        // 尝试加载实际头像图片
        GdkPixbuf* pixbuf = gdk_pixbuf_new_from_file(win->avatar_path, NULL);
        if (pixbuf) {
            avatar_image = gtk_image_new_from_pixbuf(pixbuf);
            g_object_unref(pixbuf);
        } else {
            avatar_image = gtk_image_new_from_icon_name("avatar-default", GTK_ICON_SIZE_DIALOG);
        }
    } else {
        avatar_image = gtk_image_new_from_icon_name("avatar-default", GTK_ICON_SIZE_DIALOG);
    }
    gtk_widget_set_halign(avatar_image, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(avatar_image_container), avatar_image, FALSE, FALSE, 0);
    
    // 头像路径标签
    gchar* path_text = win->avatar_path ? g_strdup_printf("当前头像：%s", win->avatar_path) : g_strdup("当前头像：未设置");
    GtkWidget* avatar_path_label = gtk_label_new(path_text);
    gtk_label_set_xalign(GTK_LABEL(avatar_path_label), 0.0);
    gtk_label_set_ellipsize(GTK_LABEL(avatar_path_label), PANGO_ELLIPSIZE_MIDDLE);
    gtk_box_pack_start(GTK_BOX(avatar_image_container), avatar_path_label, FALSE, FALSE, 0);
    g_free(path_text);
    
    // 按钮区域
    GtkWidget* avatar_button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(avatar_main_box), avatar_button_box, FALSE, FALSE, 0);
    
    GtkWidget* upload_btn = gtk_button_new_with_label("上传头像");
    gtk_box_pack_start(GTK_BOX(avatar_button_box), upload_btn, FALSE, FALSE, 0);
    
    GtkWidget* download_btn = gtk_button_new_with_label("下载头像");
    gtk_box_pack_start(GTK_BOX(avatar_button_box), download_btn, FALSE, FALSE, 0);
    
    g_signal_connect(upload_btn, "clicked", G_CALLBACK(upload_avatar_clicked), win);
    g_signal_connect(download_btn, "clicked", G_CALLBACK(download_avatar_clicked), win);
    
    // 创建Tox ID区域
    GtkWidget* toxid_frame = gtk_frame_new("Tox ID");
    gtk_box_pack_start(GTK_BOX(vbox), toxid_frame, FALSE, FALSE, 0);
    
    GtkWidget* toxid_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(toxid_box), 10);
    gtk_container_add(GTK_CONTAINER(toxid_frame), toxid_box);
    
    GtkWidget* toxid_label = gtk_label_new(win->tox_id ? win->tox_id : "未知");
    gtk_label_set_selectable(GTK_LABEL(toxid_label), TRUE); // 允许选择文本
    gtk_label_set_line_wrap(GTK_LABEL(toxid_label), TRUE);  // 允许换行
    gtk_box_pack_start(GTK_BOX(toxid_box), toxid_label, TRUE, TRUE, 0);
    
    // 复制Tox ID按钮
    GtkWidget* copy_toxid_button = gtk_button_new_with_label("复制");
    gtk_box_pack_start(GTK_BOX(toxid_box), copy_toxid_button, FALSE, FALSE, 0);
    
    // 创建用户名区域
    GtkWidget* username_frame = gtk_frame_new("用户名");
    gtk_box_pack_start(GTK_BOX(vbox), username_frame, FALSE, FALSE, 0);
    
    GtkWidget* username_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(username_box), 10);
    gtk_container_add(GTK_CONTAINER(username_frame), username_box);
    
    GtkWidget* username_label = gtk_label_new(win->username ? win->username : "未知");
    gtk_label_set_selectable(GTK_LABEL(username_label), TRUE);
    gtk_box_pack_start(GTK_BOX(username_box), username_label, TRUE, TRUE, 0);
    
    // 修改用户名按钮
    GtkWidget* edit_username_button = gtk_button_new_with_label("修改");
    gtk_box_pack_start(GTK_BOX(username_box), edit_username_button, FALSE, FALSE, 0);
    
    // 复制用户名按钮
    GtkWidget* copy_username_button = gtk_button_new_with_label("复制");
    gtk_box_pack_start(GTK_BOX(username_box), copy_username_button, FALSE, FALSE, 0);
    
    // 创建个性签名区域
    GtkWidget* status_frame = gtk_frame_new("个性签名");
    gtk_box_pack_start(GTK_BOX(vbox), status_frame, FALSE, FALSE, 0);
    
    GtkWidget* status_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(status_box), 10);
    gtk_container_add(GTK_CONTAINER(status_frame), status_box);
    
    GtkWidget* status_label = gtk_label_new(win->status_message ? win->status_message : "未知");
    gtk_label_set_selectable(GTK_LABEL(status_label), TRUE);
    gtk_box_pack_start(GTK_BOX(status_box), status_label, TRUE, TRUE, 0);
    
    // 修改个性签名按钮
    GtkWidget* edit_status_button = gtk_button_new_with_label("修改");
    gtk_box_pack_start(GTK_BOX(status_box), edit_status_button, FALSE, FALSE, 0);
    
    // 复制个性签名按钮
    GtkWidget* copy_status_button = gtk_button_new_with_label("复制");
    gtk_box_pack_start(GTK_BOX(status_box), copy_status_button, FALSE, FALSE, 0);
    
    // 创建数据文件路径区域
    GtkWidget* datafile_frame = gtk_frame_new("Tox 数据文件路径");
    gtk_box_pack_start(GTK_BOX(vbox), datafile_frame, FALSE, FALSE, 0);
    
    GtkWidget* datafile_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(datafile_box), 10);
    gtk_container_add(GTK_CONTAINER(datafile_frame), datafile_box);
    
    // 路径说明标签
    GtkWidget* datafile_desc_label = gtk_label_new("持久化文件用于保存 Tox 身份和好友数据：");
    gtk_label_set_xalign(GTK_LABEL(datafile_desc_label), 0.0);
    gtk_label_set_line_wrap(GTK_LABEL(datafile_desc_label), TRUE);
    gtk_box_pack_start(GTK_BOX(datafile_box), datafile_desc_label, FALSE, FALSE, 0);
    
    // 路径输入框
    GtkWidget* datafile_entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(datafile_entry), win->data_file_path ? win->data_file_path : "");
    gtk_entry_set_width_chars(GTK_ENTRY(datafile_entry), 50);
    gtk_box_pack_start(GTK_BOX(datafile_box), datafile_entry, FALSE, FALSE, 0);
    
    // 将 entry 关联到对话框，方便回调函数访问
    g_object_set_data(G_OBJECT(dialog), "datafile_entry", datafile_entry);
    
    // 路径操作按钮
    GtkWidget* datafile_button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_box_pack_start(GTK_BOX(datafile_box), datafile_button_box, FALSE, FALSE, 0);
    
    GtkWidget* browse_btn = gtk_button_new_with_label("浏览...");
    gtk_box_pack_start(GTK_BOX(datafile_button_box), browse_btn, FALSE, FALSE, 0);
    
    GtkWidget* check_btn = gtk_button_new_with_label("验证");
    gtk_box_pack_start(GTK_BOX(datafile_button_box), check_btn, FALSE, FALSE, 0);
    
    GtkWidget* create_btn = gtk_button_new_with_label("创建新文件");
    gtk_box_pack_start(GTK_BOX(datafile_button_box), create_btn, FALSE, FALSE, 0);
    
    GtkWidget* save_btn = gtk_button_new_with_label("💾 立即持久化");
    gtk_box_pack_start(GTK_BOX(datafile_button_box), save_btn, FALSE, FALSE, 0);
    
    // 状态标签
    GtkWidget* datafile_status_label = gtk_label_new("");
    gtk_label_set_xalign(GTK_LABEL(datafile_status_label), 0.0);
    gtk_label_set_line_wrap(GTK_LABEL(datafile_status_label), TRUE);
    gtk_box_pack_start(GTK_BOX(datafile_box), datafile_status_label, FALSE, FALSE, 0);
    g_object_set_data(G_OBJECT(dialog), "datafile_status_label", datafile_status_label);
    
    // 显示所有部件
    gtk_widget_show_all(content_area);
    
    // 连接按钮信号
    // 复制Tox ID按钮
    g_signal_connect(copy_toxid_button, "clicked", G_CALLBACK(copy_to_clipboard), 
                     win->tox_id ? win->tox_id : "");
    
    // 修改用户名按钮
    g_signal_connect_data(edit_username_button, "clicked", G_CALLBACK(edit_user_info_field), 
                         win, 0, 0);
    g_object_set_data(G_OBJECT(edit_username_button), "field", "username");
    
    // 复制用户名按钮
    g_signal_connect(copy_username_button, "clicked", G_CALLBACK(copy_to_clipboard), 
                     win->username ? win->username : "");
    
    // 修改个性签名按钮
    g_signal_connect_data(edit_status_button, "clicked", G_CALLBACK(edit_user_info_field), 
                         win, 0, 0);
    g_object_set_data(G_OBJECT(edit_status_button), "field", "status_message");
    
    // 复制个性签名按钮
    g_signal_connect(copy_status_button, "clicked", G_CALLBACK(copy_to_clipboard), 
                     win->status_message ? win->status_message : "");
    
    // 数据文件路径操作按钮
    g_signal_connect(browse_btn, "clicked", G_CALLBACK(browse_datafile_clicked), win);
    g_signal_connect_data(check_btn, "clicked", G_CALLBACK(check_datafile_clicked), 
                         datafile_status_label, 0, 0);
    g_signal_connect_data(create_btn, "clicked", G_CALLBACK(create_datafile_clicked), 
                         datafile_status_label, 0, 0);
    g_signal_connect(save_btn, "clicked", G_CALLBACK(save_datafile_clicked), win);
    
    // 运行对话框
    gtk_dialog_run(GTK_DIALOG(dialog));
    
    // 保存配置（如果路径改变了）
    const gchar* new_path = gtk_entry_get_text(GTK_ENTRY(datafile_entry));
    if (new_path && win->data_file_path && g_strcmp0(new_path, win->data_file_path) != 0) {
        g_free(win->data_file_path);
        win->data_file_path = g_strdup(new_path);
        printf("💾 数据文件路径已更新：%s\n", new_path);
        
        // 如果已连接，需要重新初始化 toxic_ctx
#ifdef HAVE_LIBTOXIC
        if (win->toxic_ctx) {
            printf("🔄 需要重启连接以应用新路径\n");
            // 这里可以提示用户重新连接
        }
#endif
    }
    
    // 销毁对话框
    gtk_widget_destroy(dialog);
    
    printf("用户信息对话框关闭\n");
}

/**
 * 复制文本到剪贴板
 */
static void copy_to_clipboard(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    const gchar* text = (const gchar*)data;
    
    if (!text || g_strcmp0(text, "") == 0) {
        printf("复制到剪贴板：文本为空\n");
        return;
    }
    
    printf("复制到剪贴板：%s\n", text);
    
    // 获取默认剪贴板
    GtkClipboard* clipboard = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
    
    // 设置剪贴板文本
    gtk_clipboard_set_text(clipboard, text, -1);
    
    // 注意：这里无法直接更新状态栏，因为缺少MainWindow指针
    // 可以在调用时传递额外数据，但为了简单起见，只记录日志
}

/**
 * 编辑用户信息字段
 */
static void edit_user_info_field(GtkWidget* widget, gpointer data) {
    MainWindow* win = (MainWindow*)data;
    const gchar* field = g_object_get_data(G_OBJECT(widget), "field");
    
    if (!field) {
        printf("错误：未指定要编辑的字段\n");
        return;
    }
    
    printf("编辑用户信息字段：%s\n", field);
    
    // 获取当前值
    const gchar* current_value = NULL;
    gchar* field_label = NULL;
    
    if (g_strcmp0(field, "username") == 0) {
        current_value = win->username;
        field_label = "用户名";
    } else if (g_strcmp0(field, "status_message") == 0) {
        current_value = win->status_message;
        field_label = "个性签名";
    } else {
        printf("错误：未知字段 %s\n", field);
        return;
    }
    
    // 创建编辑对话框
    GtkWidget* dialog = gtk_dialog_new_with_buttons(
        field_label,
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        "_保存", GTK_RESPONSE_OK,
        "_取消", GTK_RESPONSE_CANCEL,
        NULL
    );
    
    // 设置对话框大小
    gtk_window_set_default_size(GTK_WINDOW(dialog), 400, 150);
    
    // 获取对话框内容区域
    GtkWidget* content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    // 创建标签
    gchar* label_text = g_strdup_printf("请输入新的%s：", field_label);
    GtkWidget* label = gtk_label_new(label_text);
    gtk_label_set_xalign(GTK_LABEL(label), 0.0); // 左对齐
    gtk_container_add(GTK_CONTAINER(content_area), label);
    g_free(label_text);
    
    // 创建输入框
    GtkWidget* entry = gtk_entry_new();
    if (current_value) {
        gtk_entry_set_text(GTK_ENTRY(entry), current_value);
    }
    gtk_container_add(GTK_CONTAINER(content_area), entry);
    
    // 显示所有部件
    gtk_widget_show_all(content_area);
    
    // 运行对话框
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        // 用户点击了保存按钮
        const gchar* new_value = gtk_entry_get_text(GTK_ENTRY(entry));
        
        if (new_value && g_strcmp0(new_value, "") != 0) {
            printf("新的%s值：%s\n", field_label, new_value);
            
            // 更新内存中的值
            if (g_strcmp0(field, "username") == 0) {
                if (win->username) {
                    g_free(win->username);
                }
                win->username = g_strdup(new_value);
                
                // 更新状态栏
                main_window_update_status(win, "用户名已更新");
            } else if (g_strcmp0(field, "status_message") == 0) {
                if (win->status_message) {
                    g_free(win->status_message);
                }
                win->status_message = g_strdup(new_value);
                
                // 更新状态栏
                main_window_update_status(win, "个性签名已更新");
            }
        } else {
            printf("新值不能为空\n");
            main_window_update_status(win, "新值不能为空");
        }
    } else {
        // 用户点击了取消按钮或关闭对话框
        printf("编辑%s操作已取消。\n", field_label);
    }
    
    // 销毁对话框
    gtk_widget_destroy(dialog);
}

static void upload_avatar_clicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    MainWindow* win = (MainWindow*)data;
    GtkWidget* dialog = gtk_file_chooser_dialog_new("选择头像图片", GTK_WINDOW(win->window),
        GTK_FILE_CHOOSER_ACTION_OPEN, "_取消", GTK_RESPONSE_CANCEL, "_打开", GTK_RESPONSE_ACCEPT, NULL);
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    if (response == GTK_RESPONSE_ACCEPT) {
        gchar* filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        if (filename) {
            if (win->avatar_path) g_free(win->avatar_path);
            win->avatar_path = g_strdup(filename);
            main_window_update_status(win, "头像已更新");
            g_free(filename);
        }
    }
    gtk_widget_destroy(dialog);
}

static void download_avatar_clicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    MainWindow* win = (MainWindow*)data;
    if (!win->avatar_path) {
        main_window_update_status(win, "未设置头像");
        return;
    }
    GtkWidget* dialog = gtk_file_chooser_dialog_new("保存头像", GTK_WINDOW(win->window),
        GTK_FILE_CHOOSER_ACTION_SAVE, "_取消", GTK_RESPONSE_CANCEL, "_保存", GTK_RESPONSE_ACCEPT, NULL);
    gtk_file_chooser_set_current_name(GTK_FILE_CHOOSER(dialog), "avatar.png");
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    if (response == GTK_RESPONSE_ACCEPT) {
        gchar* save_path = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        if (save_path) {
            FILE* src = fopen(win->avatar_path, "rb");
            if (src) {
                FILE* dst = fopen(save_path, "wb");
                if (dst) {
                    char buf[4096]; size_t n;
                    while ((n = fread(buf, 1, sizeof(buf), src)) > 0) fwrite(buf, 1, n, dst);
                    fclose(dst);
                    main_window_update_status(win, "头像已保存");
                }
                fclose(src);
            }
            g_free(save_path);
        }
    }
    gtk_widget_destroy(dialog);
}

/**
 * 销毁主窗口
 */
void main_window_destroy(MainWindow* win) {
    if (win) {
        // 释放字符串
        if (win->current_status) {
            g_free(win->current_status);
            win->current_status = NULL;
        }
        if (win->current_chat_friend) {
            g_free(win->current_chat_friend);
            win->current_chat_friend = NULL;
        }
        
        // 释放用户信息
        if (win->tox_id) {
            g_free(win->tox_id);
            win->tox_id = NULL;
        }
        if (win->username) {
            g_free(win->username);
            win->username = NULL;
        }
        if (win->status_message) {
            g_free(win->status_message);
            win->status_message = NULL;
        }
        if (win->avatar_path) {
            g_free(win->avatar_path);
            win->avatar_path = NULL;
        }
        
        // 注意：我们不需要手动销毁GTK容器，GTK会自动处理
        // 停止定时刷新任务
        if (win->refresh_timer_id > 0) {
            g_source_remove(win->refresh_timer_id);
            win->refresh_timer_id = 0;
        }
        
        // 释放 libtoxic 集成上下文
#ifdef HAVE_LIBTOXIC
        if (win->toxic_ctx) {
            toxic_integration_free(win->toxic_ctx);
            win->toxic_ctx = NULL;
        }
#endif
        
        // 释放数据文件路径
        if (win->data_file_path) {
            g_free(win->data_file_path);
            win->data_file_path = NULL;
        }
        
        // 保存并释放好友存储
        if (win->friend_storage) {
            friend_storage_save(win->friend_storage);
            g_hash_table_destroy(win->friend_storage);
            win->friend_storage = NULL;
        }
        
        // 容器在窗口销毁时会自动销毁
        
        // 释放主结构体
        free(win);
    }
}

/**
 * 显示主窗口
 */
void main_window_show(MainWindow* win) {
    if (win && win->window) {
        // 显示主窗口（所有组件的初始可见性已在create_right_panel中设置）
        // 初始化 libtoxic 集成（如果可用）
#ifdef HAVE_LIBTOXIC
        if (!win->toxic_ctx && win->network_status_label && win->connect_button) {
            printf("🚀 初始化 libtoxic 集成...\n");
            win->toxic_ctx = toxic_integration_new(win->network_status_label, win->connect_button);
            if (win->toxic_ctx) {
                printf("✅ libtoxic 集成初始化成功\n");
                printf("📡 Tox ID: %s\n", toxic_integration_get_id(win->toxic_ctx));
                
                // 注册好友请求回调
                toxic_integration_on_friend_request(win->toxic_ctx, 
                                                     on_friend_request_received,
                                                     win);
                
                // 启动定时刷新任务（每 5 秒刷新一次好友、群组、消息列表）
                if (win->refresh_timer_id == 0) {
                    win->refresh_timer_id = g_timeout_add(5000, 
                                                          (GSourceFunc)on_periodic_refresh, 
                                                          win);
                    printf("⏰ 已启动定时刷新任务（每 5 秒）\n");
                }
            } else {
                fprintf(stderr, "❌ libtoxic 集成初始化失败\n");
            }
        }
#endif

        gtk_widget_show_all(win->window);
    }
}

/**
 * 更新状态栏（现在更新状态标签）
 */
void main_window_update_status(MainWindow* win, const gchar* message) {
    if (!win) return;
    
    if (win->current_status) {
        g_free(win->current_status);
    }
    win->current_status = g_strdup(message);
    
    if (win->current_status && win->status_label) {
        gtk_label_set_text(GTK_LABEL(win->status_label), win->current_status);
    }
}

/**
 * 设置连接状态
 */
void main_window_set_connection_status(MainWindow* win, gboolean connected) {
    if (!win) return;
    
    win->connected = connected;
    
    // 更新网络状态显示框
    if (win->network_status_label) {
        if (connected) {
            gtk_label_set_text(GTK_LABEL(win->network_status_label), "连接");
            
            // 使用CSS设置连接状态的颜色（绿色）
            GtkCssProvider* css_provider = gtk_css_provider_new();
            const gchar* css_data = 
                "label {"
                "  color: #00aa00;"
                "}";
            gtk_css_provider_load_from_data(css_provider, css_data, -1, NULL);
            
            // 移除旧的样式提供者（通过添加新的提供者，旧的会被覆盖）
            GtkStyleContext* context = gtk_widget_get_style_context(win->network_status_label);
            gtk_style_context_add_provider(context,
                                          GTK_STYLE_PROVIDER(css_provider),
                                          GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
            g_object_unref(css_provider);
        } else {
            gtk_label_set_text(GTK_LABEL(win->network_status_label), "断开");
            
            // 使用CSS设置断开状态的颜色（红色）
            GtkCssProvider* css_provider = gtk_css_provider_new();
            const gchar* css_data = 
                "label {"
                "  color: #ff0000;"
                "}";
            gtk_css_provider_load_from_data(css_provider, css_data, -1, NULL);
            
            // 移除旧的样式提供者（通过添加新的提供者，旧的会被覆盖）
            GtkStyleContext* context = gtk_widget_get_style_context(win->network_status_label);
            gtk_style_context_add_provider(context,
                                          GTK_STYLE_PROVIDER(css_provider),
                                          GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
            g_object_unref(css_provider);
        }
    }
}

/**
 * 更新好友计数
 */
void main_window_update_friend_count(MainWindow* win, gint count) {
    if (!win) return;
    
    win->friend_count = count;
    gchar* status = g_strdup_printf("就绪 | 好友: %d | %s", 
                                   count, 
                                   win->connected ? "已连接" : "未连接");
    main_window_update_status(win, status);
    g_free(status);
}

/**
 * 回调函数：窗口销毁
 */
static void on_window_destroy(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    (void)win;
    printf("主窗口关闭。\n");
    
    // 注意：我们不应该在这里调用main_window_destroy(win)
    // 因为GTK窗口销毁时会自动销毁所有子组件
    // 我们只需要退出GTK主循环
    
    gtk_main_quit();
}



/**
 * 回调函数：开始聊天按钮点击（已移除，保留函数定义但不再使用）
 */
/*
static void on_start_chat_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("开始聊天按钮点击。\n");
    main_window_update_status(win, "开始聊天功能尚未实现");
}
*/

/**
 * 回调函数：音频通话按钮点击
 */
static void on_audio_call_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("音频通话按钮点击。\n");
    main_window_update_status(win, "音频通话功能尚未实现");
}

/**
 * 回调函数：视频通话按钮点击
 */
static void on_video_call_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("视频通话按钮点击。\n");
    main_window_update_status(win, "视频通话功能尚未实现");
}

/**
 * 回调函数：设置按钮点击
 */
static void on_settings_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("设置按钮点击。\n");
    main_window_update_status(win, "设置功能尚未实现");
}

/**
 * 回调函数：关于按钮点击
 */
static void on_about_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("关于按钮点击。\n");
    
    GtkWidget* dialog = gtk_message_dialog_new(
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "Toxic-GTK\n版本 0.1.0 (开发版)\n\n"
        "基于 Toxic 和 GTK 3 的即时通讯客户端。\n"
        "这是一个开发中的应用程序。"
    );
    
    gtk_window_set_title(GTK_WINDOW(dialog), "关于 Toxic-GTK");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

/**
 * 回调函数：退出按钮点击
 */
static void on_quit_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("退出按钮点击。\n");
    gtk_widget_destroy(win->window);
}

/**
 * 回调函数：连接按钮点击
 */
static void on_connect_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("连接按钮点击。\n");
    
#ifdef HAVE_LIBTOXIC
    // 使用 libtoxic 实现真实的 Tox 连接
    if (!win->toxic_ctx) {
        fprintf(stderr, "错误：Toxic 上下文未初始化\n");
        return;
    }
    
    if (toxic_integration_is_connected(win->toxic_ctx)) {
        // 断开连接
        printf("🔌 正在断开 Tox 网络...\n");
        toxic_integration_disconnect(win->toxic_ctx);
        main_window_update_status(win, "已断开 Tox 网络");
        main_window_set_connection_status(win, FALSE);
    } else {
        // 连接网络
        printf("🚀 正在连接 Tox 网络...\n");
        main_window_update_status(win, "正在连接 Tox 网络...");
        
        int ret = toxic_integration_connect(win->toxic_ctx);
        if (ret == 0) {
            // 连接成功（或正在连接）
            const char *tox_id = toxic_integration_get_id(win->toxic_ctx);
            char status_msg[256];
            snprintf(status_msg, sizeof(status_msg), "Tox ID: %.20s...", tox_id);
            main_window_update_status(win, status_msg);
            
            // 更新 Tox ID
            if (win->tox_id) g_free(win->tox_id);
            win->tox_id = g_strdup(tox_id);
            
            // ✅ 更新连接状态 UI
            main_window_set_connection_status(win, TRUE);
        } else {
            main_window_update_status(win, "连接失败");
            main_window_set_connection_status(win, FALSE);
        }
    }
#else
    // 旧版模拟实现（无 libtoxic）
    gboolean new_status = !win->connected;
    main_window_set_connection_status(win, new_status);
    
    if (new_status) {
        main_window_update_status(win, "已连接到网络");
    } else {
        main_window_update_status(win, "已断开网络连接");
    }
#endif
}

/**
 * 回调函数：用户信息按钮点击
 */
static void on_user_info_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("用户信息按钮点击。\n");
    
    // 显示用户信息对话框
    show_user_info_dialog(win);
}

/**
 * 回调函数：发送消息按钮点击
/**
 * 回调函数：发送消息按钮点击
 */
static void on_send_message_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 根据当前界面获取输入框
    GtkTextView* input_view = NULL;
    if (win->current_ui_state == UI_STATE_CHAT) {
        input_view = GTK_TEXT_VIEW(win->chat_input_view);
    } else if (win->current_ui_state == UI_STATE_GROUP_CHAT) {
        input_view = GTK_TEXT_VIEW(win->group_chat_input_view);
    }
    
    if (!input_view) {
        main_window_update_status(win, "错误：未找到输入框");
        return;
    }
    
    // 获取输入框文本
    GtkTextBuffer* input_buffer = gtk_text_view_get_buffer(input_view);
    GtkTextIter start, end;
    gtk_text_buffer_get_bounds(input_buffer, &start, &end);
    gchar* message_text = gtk_text_buffer_get_text(input_buffer, &start, &end, FALSE);
    
    // 检查消息是否为空
    if (!message_text || g_strcmp0(message_text, "") == 0) {
        main_window_update_status(win, "消息不能为空");
        g_free(message_text);
        return;
    }
    
    printf("发送消息：%s\n", message_text);
    
    // 获取聊天历史缓冲区
    GtkTextBuffer* history_buffer = NULL;
    GtkTextView* history_view = NULL;
    if (win->current_ui_state == UI_STATE_CHAT) {
        history_view = GTK_TEXT_VIEW(win->chat_history_view);
    } else if (win->current_ui_state == UI_STATE_GROUP_CHAT) {
        history_view = GTK_TEXT_VIEW(win->group_chat_history_view);
    }
    
    if (!history_view) {
        main_window_update_status(win, "错误：未找到历史视图");
        g_free(message_text);
        return;
    }
    
    history_buffer = gtk_text_view_get_buffer(history_view);
    
    // 获取当前时间
    GDateTime* now = g_date_time_new_now_local();
    gchar* time_str = g_date_time_format(now, "%Y-%m-%d %H:%M:%S");
    g_date_time_unref(now);
    
    // 在聊天历史中添加消息
    GtkTextIter iter;
    gtk_text_buffer_get_end_iter(history_buffer, &iter);
    
    // 添加时间戳和消息
    gchar* formatted_message = g_strdup_printf("%s 我：%s\n", time_str, message_text);
    gtk_text_buffer_insert(history_buffer, &iter, formatted_message, -1);
    
    // 清理
    g_free(time_str);
    g_free(formatted_message);
    
    // 清空输入框
    gtk_text_buffer_set_text(input_buffer, "", -1);
    
    // 滚动到聊天历史底部
    gtk_text_buffer_get_end_iter(history_buffer, &iter);
    gtk_text_view_scroll_to_iter(history_view, &iter, 0.0, FALSE, 0.0, 0.0);
    
    // 更新状态
    main_window_update_status(win, "消息已发送到聊天历史");
    
    g_free(message_text);
}


/**
 * 回调函数：好友/群组管理按钮点击（已移除，保留函数定义但不再使用）
 */
/*
static void on_manage_friends_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("好友/群组管理按钮点击。\n");
    
    // 显示管理对话框
    GtkWidget* dialog = gtk_message_dialog_new(
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "好友/群组管理\n\n"
        "功能包括:\n"
        "• 添加/删除好友\n"
        "• 创建/加入群组\n"
        "• 管理联系人列表\n\n"
        "此功能正在开发中。"
    );
    
    gtk_window_set_title(GTK_WINDOW(dialog), "好友/群组管理");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    
    main_window_update_status(win, "好友/群组管理功能正在开发中");
}
*/

/**
 * 回调函数：Home按钮点击（返回欢迎界面）
 */
static void on_home_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("Home按钮点击，返回欢迎界面。\n");
    
    if (!win) {
        printf("ERROR: win指针为NULL\n");
        return;
    }
    
    printf("DEBUG: 当前UI状态: %d\n", win->current_ui_state);
    printf("DEBUG: right_panel: %p, welcome_container: %p\n", 
           (void*)win->right_panel, (void*)win->welcome_container);
    
    // 取消所有列表中的选择状态
    if (win->friend_list_view) {
        GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->friend_list_view));
        if (selection) {
            gtk_tree_selection_unselect_all(selection);
            printf("取消好友列表选择状态\n");
        }
    }
    
    if (win->group_list_view) {
        GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->group_list_view));
        if (selection) {
            gtk_tree_selection_unselect_all(selection);
            printf("取消群组列表选择状态\n");
        }
    }
    
    if (win->message_list_view) {
        GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->message_list_view));
        if (selection) {
            gtk_tree_selection_unselect_all(selection);
            printf("取消消息列表选择状态\n");
        }
    }
    
    // 切换到欢迎界面
    switch_to_welcome_interface(win);
    printf("DEBUG: 切换完成\n");
}

/**
 * 回调函数：好友选择事件
 */
static void on_friend_selected(GtkTreeView* tree_view, GtkTreePath* path, 
                              GtkTreeViewColumn* column, gpointer data) {
    (void)tree_view; (void)path; (void)column; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取选中的行
    GtkTreeSelection* selection = gtk_tree_view_get_selection(tree_view);
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取好友名称
        gchar* friend_name = NULL;
        gtk_tree_model_get(model, &iter, 1, &friend_name, -1);
        
        if (friend_name) {
            printf("选择好友: %s\n", friend_name);
            
            // 切换到聊天界面（switch_to_chat_interface会处理聊天历史）
            switch_to_chat_interface(win, friend_name);
            
            g_free(friend_name);
        }
    }
}

/**
 * 创建好友列表右键菜单
 */
static void create_friend_context_menu(MainWindow* win) {
    // 创建菜单
    win->friend_context_menu = gtk_menu_new();
    
    // 开始聊天菜单项
    win->start_chat_menu_item = gtk_menu_item_new_with_label("开始聊天");
    g_signal_connect(win->start_chat_menu_item, "activate", 
                    G_CALLBACK(on_start_chat_from_menu), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->friend_context_menu), win->start_chat_menu_item);
    
    // 查看好友信息菜单项（空壳）
    GtkWidget* view_info_item = gtk_menu_item_new_with_label("查看好友信息");
    g_signal_connect(view_info_item, "activate", 
                    G_CALLBACK(on_view_friend_info), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->friend_context_menu), view_info_item);
    
    // 删除好友菜单项
    win->delete_friend_menu_item = gtk_menu_item_new_with_label("删除好友");
    g_signal_connect(win->delete_friend_menu_item, "activate", 
                    G_CALLBACK(on_delete_friend_clicked), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->friend_context_menu), win->delete_friend_menu_item);
    
    // 显示菜单
    gtk_widget_show_all(win->friend_context_menu);
}

/**
 * 回调函数：好友列表右键点击事件
 */
static gboolean on_friend_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data) {
    MainWindow* win = (MainWindow*)data;
    
    // 检查是否是右键点击（按钮3）
    if (event->button == 3) {
        // 获取点击位置
        GtkTreePath* path;
        if (gtk_tree_view_get_path_at_pos(GTK_TREE_VIEW(widget), 
                                         (gint)event->x, (gint)event->y, 
                                         &path, NULL, NULL, NULL)) {
            // 选择该行
            GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(widget));
            gtk_tree_selection_select_path(selection, path);
            gtk_tree_path_free(path);
            
            // 显示上下文菜单
            gtk_menu_popup_at_pointer(GTK_MENU(win->friend_context_menu), (GdkEvent*)event);
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * 回调函数：从菜单开始聊天
 */
static void on_start_chat_from_menu(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取当前选中的好友
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->friend_list_view));
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取好友名称
        gchar* friend_name = NULL;
        gtk_tree_model_get(model, &iter, 1, &friend_name, -1);
        
        if (friend_name) {
            printf("从菜单开始与 %s 聊天\n", friend_name);
            
            // 切换到聊天界面（switch_to_chat_interface会处理聊天历史）
            switch_to_chat_interface(win, friend_name);
            
            g_free(friend_name);
        }
    }
}

/**
 * 回调函数：删除好友（显示确认对话框）
 */
static void on_delete_friend_clicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    MainWindow* win = (MainWindow*)data;
    
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->friend_list_view));
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gchar *friend_name = NULL, *public_key = NULL;
        gtk_tree_model_get(model, &iter, 1, &friend_name, 3, &public_key, -1);
        
        if (friend_name && public_key && win->toxic_ctx && win->toxic_ctx->tox) {
            GtkWidget* dialog = gtk_message_dialog_new(
                GTK_WINDOW(win->window), GTK_DIALOG_MODAL,
                GTK_MESSAGE_QUESTION, GTK_BUTTONS_YES_NO,
                "确认删除好友 '%s'?", friend_name);
            
            gint response = gtk_dialog_run(GTK_DIALOG(dialog));
            gtk_widget_destroy(dialog);
            
            if (response == GTK_RESPONSE_YES) {
                uint8_t pk[TOX_PUBLIC_KEY_SIZE];
                for (int i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
                    unsigned int byte;
                    if (sscanf(&public_key[i*2], "%2x", &byte) == 1)
                        pk[i] = (uint8_t)byte;
                }
                
                Tox_Err_Friend_By_Public_Key err;
                uint32_t friend_num = tox_friend_by_public_key(win->toxic_ctx->tox->tox, pk, &err);
                
                if (err == TOX_ERR_FRIEND_BY_PUBLIC_KEY_OK) {
                    Tox_Err_Friend_Delete del_err;
                    if (tox_friend_delete(win->toxic_ctx->tox->tox, friend_num, &del_err)) {
                        gtk_list_store_remove(GTK_LIST_STORE(model), &iter);
                        gtk_label_set_text(GTK_LABEL(win->status_label), "✅ 已删除好友");
                        update_friend_list(win);
                    } else {
                        gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 删除失败");
                    }
                } else {
                    gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 未找到好友");
                }
            }
        }
        
        if (friend_name) g_free(friend_name);
        if (public_key) g_free(public_key);
    }
}


/**
 * 回调函数：添加好友按钮点击
 */
static void on_add_friend_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("添加好友按钮点击。\n");
    
    // 创建自定义对话框
    GtkWidget* dialog = gtk_dialog_new_with_buttons(
        "添加好友",
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        "_确定", GTK_RESPONSE_OK,
        "_取消", GTK_RESPONSE_CANCEL,
        NULL
    );
    
    // 设置对话框大小
    gtk_window_set_default_size(GTK_WINDOW(dialog), 400, 150);
    
    // 获取对话框内容区域
    GtkWidget* content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    // 创建标签
    GtkWidget* label = gtk_label_new("请输入好友的Tox ID:");
    gtk_label_set_xalign(GTK_LABEL(label), 0.0); // 左对齐
    gtk_container_add(GTK_CONTAINER(content_area), label);
    
    // 创建输入框
    GtkWidget* entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "例如: 5EA682EA8B31041CE37F2A3D...");
    gtk_container_add(GTK_CONTAINER(content_area), entry);
    
    // 显示所有部件
    gtk_widget_show_all(content_area);
    
    // 运行对话框
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        // 用户点击了确定按钮
        const gchar* friend_id = gtk_entry_get_text(GTK_ENTRY(entry));
        printf("用户输入的好友ID: %s\n", friend_id);
        
        // 在这里可以添加实际的好友添加逻辑
        // 暂时只更新状态
        gchar* status_msg = g_strdup_printf("尝试添加好友: %s", friend_id);
        main_window_update_status(win, status_msg);
        g_free(status_msg);
    } else {
        // 用户点击了取消按钮或关闭对话框
        printf("添加好友操作已取消。\n");
        main_window_update_status(win, "添加好友操作已取消");
    }
    
    // 销毁对话框
    gtk_widget_destroy(dialog);
}

/**
 * 回调函数：添加群组按钮点击
 */
static void on_add_group_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("添加群组按钮点击。\n");
    
    // 创建自定义对话框
    GtkWidget* dialog = gtk_dialog_new_with_buttons(
        "添加群组",
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        "_确定", GTK_RESPONSE_OK,
        "_取消", GTK_RESPONSE_CANCEL,
        NULL
    );
    
    // 设置对话框大小
    gtk_window_set_default_size(GTK_WINDOW(dialog), 450, 250);
    
    // 获取对话框内容区域
    GtkWidget* content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    
    // 创建笔记本（标签页）
    GtkWidget* notebook = gtk_notebook_new();
    gtk_container_add(GTK_CONTAINER(content_area), notebook);
    
    // 第一页：加入群组
    GtkWidget* join_page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(join_page), 10);
    
    GtkWidget* join_label = gtk_label_new("加入现有群组");
    gtk_label_set_xalign(GTK_LABEL(join_label), 0.0);
    gtk_box_pack_start(GTK_BOX(join_page), join_label, FALSE, FALSE, 0);
    
    GtkWidget* join_id_label = gtk_label_new("请输入群组ID:");
    gtk_label_set_xalign(GTK_LABEL(join_id_label), 0.0);
    gtk_box_pack_start(GTK_BOX(join_page), join_id_label, FALSE, FALSE, 0);
    
    GtkWidget* join_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(join_entry), "例如: 1234567890ABCDEF...");
    gtk_box_pack_start(GTK_BOX(join_page), join_entry, FALSE, FALSE, 0);
    
    // 第二页：创建群组
    GtkWidget* create_page = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(create_page), 10);
    
    GtkWidget* create_label = gtk_label_new("创建新群组");
    gtk_label_set_xalign(GTK_LABEL(create_label), 0.0);
    gtk_box_pack_start(GTK_BOX(create_page), create_label, FALSE, FALSE, 0);
    
    GtkWidget* create_name_label = gtk_label_new("请输入群组名称:");
    gtk_label_set_xalign(GTK_LABEL(create_name_label), 0.0);
    gtk_box_pack_start(GTK_BOX(create_page), create_name_label, FALSE, FALSE, 0);
    
    GtkWidget* create_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(create_entry), "例如: 我的群组");
    gtk_box_pack_start(GTK_BOX(create_page), create_entry, FALSE, FALSE, 0);
    
    // 将页面添加到笔记本
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), join_page, gtk_label_new("加入群组"));
    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), create_page, gtk_label_new("创建群组"));
    
    // 显示所有部件
    gtk_widget_show_all(content_area);
    
    // 运行对话框
    gint response = gtk_dialog_run(GTK_DIALOG(dialog));
    
    if (response == GTK_RESPONSE_OK) {
        // 用户点击了确定按钮
        gint current_page = gtk_notebook_get_current_page(GTK_NOTEBOOK(notebook));
        
        if (current_page == 0) {
            // 加入群组页面
            const gchar* group_id = gtk_entry_get_text(GTK_ENTRY(join_entry));
            printf("用户输入的群组ID: %s\n", group_id);
            
            gchar* status_msg = g_strdup_printf("尝试加入群组: %s", group_id);
            main_window_update_status(win, status_msg);
            g_free(status_msg);
        } else {
            // 创建群组页面
            const gchar* group_name = gtk_entry_get_text(GTK_ENTRY(create_entry));
            printf("用户输入的群组名称: %s\n", group_name);
            
            gchar* status_msg = g_strdup_printf("尝试创建群组: %s", group_name);
            main_window_update_status(win, status_msg);
            g_free(status_msg);
        }
    } else {
        // 用户点击了取消按钮或关闭对话框
        printf("添加群组操作已取消。\n");
        main_window_update_status(win, "添加群组操作已取消");
    }
    
    // 销毁对话框
    gtk_widget_destroy(dialog);
}

/**
 * 创建群组列表右键菜单
 */
static void create_group_context_menu(MainWindow* win) {
    // 创建菜单
    win->group_context_menu = gtk_menu_new();
    
    // 进入群聊菜单项
    win->join_group_menu_item = gtk_menu_item_new_with_label("进入群聊");
    g_signal_connect(win->join_group_menu_item, "activate", 
                    G_CALLBACK(on_join_group_clicked), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->group_context_menu), win->join_group_menu_item);
    
    // 离开群聊菜单项
    win->leave_group_menu_item = gtk_menu_item_new_with_label("离开群聊");
    g_signal_connect(win->leave_group_menu_item, "activate", 
                    G_CALLBACK(on_leave_group_clicked), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->group_context_menu), win->leave_group_menu_item);
    
    // 显示菜单
    gtk_widget_show_all(win->group_context_menu);
}

/**
 * 回调函数：群组列表右键点击事件
 */
static gboolean on_group_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data) {
    MainWindow* win = (MainWindow*)data;
    
    // 检查是否是右键点击（按钮3）
    if (event->button == 3) {
        // 获取点击位置
        GtkTreePath* path;
        if (gtk_tree_view_get_path_at_pos(GTK_TREE_VIEW(widget), 
                                         (gint)event->x, (gint)event->y, 
                                         &path, NULL, NULL, NULL)) {
            // 选择该行
            GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(widget));
            gtk_tree_selection_select_path(selection, path);
            gtk_tree_path_free(path);
            
            // 显示上下文菜单
            gtk_menu_popup_at_pointer(GTK_MENU(win->group_context_menu), (GdkEvent*)event);
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * 回调函数：进入群聊
 */
static void on_join_group_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取当前选中的群组
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->group_list_view));
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取群组名称
        gchar* group_name = NULL;
        gtk_tree_model_get(model, &iter, 1, &group_name, -1);
        
        if (group_name) {
            printf("进入群聊: %s\n", group_name);
            // 切换到群聊界面
            switch_to_group_chat_interface(win, group_name);
            g_free(group_name);
        }
    }
}

/**
 * 回调函数：离开群聊（显示确认对话框）
 */
static void on_leave_group_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取当前选中的群组
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->group_list_view));
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取群组名称
        gchar* group_name = NULL;
        gtk_tree_model_get(model, &iter, 1, &group_name, -1);
        
        if (group_name) {
            printf("尝试离开群组: %s\n", group_name);
            
            // 创建确认对话框
            GtkWidget* dialog = gtk_message_dialog_new(
                GTK_WINDOW(win->window),
                GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                GTK_MESSAGE_QUESTION,
                GTK_BUTTONS_YES_NO,
                "确认离开群组 '%s'?\n\n离开后将无法接收该群组的消息。",
                group_name
            );
            
            gtk_window_set_title(GTK_WINDOW(dialog), "确认离开群组");
            
            // 运行对话框
            gint response = gtk_dialog_run(GTK_DIALOG(dialog));
            
            if (response == GTK_RESPONSE_YES) {
                printf("确认离开群组: %s\n", group_name);
                main_window_update_status(win, "离开群组功能正在开发中");
            } else {
                printf("取消离开群组: %s\n", group_name);
            }
            
            gtk_widget_destroy(dialog);
            g_free(group_name);
        }
    }
}/**
 * 创建消息列表右键菜单
 */
static void create_message_context_menu(MainWindow* win) {
    // 创建菜单
    win->message_context_menu = gtk_menu_new();
    
    
    // 删除本信息菜单项
    win->delete_message_menu_item = gtk_menu_item_new_with_label("删除本信息");
    g_signal_connect(win->delete_message_menu_item, "activate", 
                    G_CALLBACK(on_delete_message_clicked), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->message_context_menu), win->delete_message_menu_item);
    
    // 显示菜单
    gtk_widget_show_all(win->message_context_menu);
}

/**
 * 回调函数：消息列表右键点击事件
 */
static gboolean on_message_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data) {
    MainWindow* win = (MainWindow*)data;
    
    // 检查是否是右键点击（按钮3）
    if (event->button == 3) {
        // 获取点击位置
        GtkTreePath* path;
        if (gtk_tree_view_get_path_at_pos(GTK_TREE_VIEW(widget), 
                                         (gint)event->x, (gint)event->y, 
                                         &path, NULL, NULL, NULL)) {
            // 选择该行
            GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(widget));
            gtk_tree_selection_select_path(selection, path);
            gtk_tree_path_free(path);
            
            // 显示上下文菜单
            gtk_menu_popup_at_pointer(GTK_MENU(win->message_context_menu), (GdkEvent*)event);
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * 回调函数：转到对应聊天
 */
static void on_goto_chat_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取当前选中的消息
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->message_list_view));
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取发送者名称
        gchar* sender_name = NULL;
        gtk_tree_model_get(model, &iter, 1, &sender_name, -1);
        
        if (sender_name) {
            printf("转到与 %s 的聊天\n", sender_name);
            
            // 切换到聊天界面
            switch_to_chat_interface(win, sender_name);
            
            g_free(sender_name);
        }
    }
}

/**
 * 回调函数：删除本信息（显示确认对话框）
 */
static void on_delete_message_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取当前选中的消息
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->message_list_view));
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取发送者和预览
        gchar* sender_name = NULL;
        gchar* preview = NULL;
        gtk_tree_model_get(model, &iter, 1, &sender_name, 2, &preview, -1);
        
        if (sender_name && preview) {
            printf("尝试删除消息: %s - %s\n", sender_name, preview);
            
            // 创建确认对话框
            GtkWidget* dialog = gtk_message_dialog_new(
                GTK_WINDOW(win->window),
                GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                GTK_MESSAGE_QUESTION,
                GTK_BUTTONS_YES_NO,
                "确认删除消息?\n\n发送者: %s\n预览: %s\n\n此操作不可撤销。",
                sender_name, preview
            );
            
            gtk_window_set_title(GTK_WINDOW(dialog), "确认删除消息");
            
            // 运行对话框
            gint response = gtk_dialog_run(GTK_DIALOG(dialog));
            
            if (response == GTK_RESPONSE_YES) {
                printf("确认删除消息\n");
                main_window_update_status(win, "消息删除功能正在开发中");
            } else {
                printf("取消删除消息\n");
            }
            
            gtk_widget_destroy(dialog);
            g_free(sender_name);
            g_free(preview);
        }
    }
}

/**
 * 回调函数：群组列表双击事件
 */
static void on_group_double_clicked(GtkTreeView* tree_view, GtkTreePath* path, 
                                   GtkTreeViewColumn* column, gpointer data) {
    (void)tree_view; (void)path; (void)column; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取选中的行
    GtkTreeSelection* selection = gtk_tree_view_get_selection(tree_view);
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取群组名称
        gchar* group_name = NULL;
        gtk_tree_model_get(model, &iter, 1, &group_name, -1);
        
        if (group_name) {
            printf("双击群组: %s，进入群聊\n", group_name);
            // 切换到群聊界面
            switch_to_group_chat_interface(win, group_name);
            g_free(group_name);
        }
    }
}

/**
 * 回调函数：消息列表双击事件
 */
static void on_message_double_clicked(GtkTreeView* tree_view, GtkTreePath* path, 
                                     GtkTreeViewColumn* column, gpointer data) {
    (void)tree_view; (void)path; (void)column; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取选中的行
    GtkTreeSelection* selection = gtk_tree_view_get_selection(tree_view);
    GtkTreeModel* model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        // 获取发送者名称
        gchar* sender_name = NULL;
        gtk_tree_model_get(model, &iter, 1, &sender_name, -1);
        
        if (sender_name) {
            printf("双击消息: %s，转到对应聊天\n", sender_name);
            
            // 检查发送者是好友还是群组
            // 这里简单假设：如果发送者名称包含"群组"字样，则进入群聊，否则进入好友聊天
            if (g_strrstr(sender_name, "群组") != NULL || g_strrstr(sender_name, "Group") != NULL) {
                // 切换到群聊界面
                switch_to_group_chat_interface(win, sender_name);
            } else {
                // 切换到聊天界面
                switch_to_chat_interface(win, sender_name);
            }
            
            g_free(sender_name);
        }
    }
}

/**
 * 回调函数：浏览数据文件路径
 */
static void browse_datafile_clicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    MainWindow* win = (MainWindow*)data;
    
    // 获取父对话框
    GtkWidget* parent_dialog = gtk_widget_get_toplevel(widget);
    if (!GTK_IS_DIALOG(parent_dialog)) {
        return;
    }
    
    // 获取当前路径
    GtkWidget* datafile_entry = GTK_WIDGET(g_object_get_data(G_OBJECT(parent_dialog), "datafile_entry"));
    const gchar* current_path = NULL;
    if (datafile_entry && GTK_IS_ENTRY(datafile_entry)) {
        current_path = gtk_entry_get_text(GTK_ENTRY(datafile_entry));
    }
    
    // 创建文件选择对话框
    GtkWidget* dialog = gtk_file_chooser_dialog_new(
        "选择 Tox 数据文件",
        GTK_WINDOW(win->window),
        GTK_FILE_CHOOSER_ACTION_SAVE,
        "_取消", GTK_RESPONSE_CANCEL,
        "_选择", GTK_RESPONSE_ACCEPT,
        NULL
    );
    
    // 设置当前文件
    if (current_path && current_path[0] != '\0') {
        gtk_file_chooser_set_filename(GTK_FILE_CHOOSER(dialog), current_path);
    }
    
    // 运行对话框
    gint result = gtk_dialog_run(GTK_DIALOG(dialog));
    if (result == GTK_RESPONSE_ACCEPT) {
        gchar* filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        if (filename && datafile_entry) {
            gtk_entry_set_text(GTK_ENTRY(datafile_entry), filename);
            g_free(filename);
        }
    }
    
    gtk_widget_destroy(dialog);
}

/**
 * 回调函数：验证数据文件
 */
static void check_datafile_clicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    GtkWidget* status_label = GTK_WIDGET(data);
    
    // 获取父对话框
    GtkWidget* parent_dialog = gtk_widget_get_toplevel(status_label);
    if (!GTK_IS_DIALOG(parent_dialog)) {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 错误：无法获取对话框");
        return;
    }
    
    // 直接获取存储的 entry
    GtkWidget* datafile_entry = GTK_WIDGET(g_object_get_data(G_OBJECT(parent_dialog), "datafile_entry"));
    if (!datafile_entry || !GTK_IS_ENTRY(datafile_entry)) {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 错误：未找到路径输入框");
        return;
    }
    
    const gchar* filepath = gtk_entry_get_text(GTK_ENTRY(datafile_entry));
    if (!filepath || filepath[0] == '\0') {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 错误：路径为空");
        return;
    }
    
    // 验证文件
    if (!g_file_test(filepath, G_FILE_TEST_EXISTS)) {
        gtk_label_set_text(GTK_LABEL(status_label), "⚠️  文件不存在，可以创建新文件");
    } else {
        // 检查文件是否有效（简单的检查：文件大小 > 0）
        struct stat stat_buf;
        if (g_stat(filepath, &stat_buf) == 0 && stat_buf.st_size > 0) {
            gtk_label_set_text(GTK_LABEL(status_label), "✅ 文件存在且有效，可以使用");
        } else {
            gtk_label_set_text(GTK_LABEL(status_label), "❌ 文件存在但可能已损坏（大小为 0）");
        }
    }
}

/**
 * 回调函数：创建新数据文件
 */
static void create_datafile_clicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    GtkWidget* status_label = GTK_WIDGET(data);
    
    // 获取父对话框
    GtkWidget* parent_dialog = gtk_widget_get_toplevel(status_label);
    if (!GTK_IS_DIALOG(parent_dialog)) {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 错误：无法获取对话框");
        return;
    }
    
    // 直接获取存储的 entry
    GtkWidget* datafile_entry = GTK_WIDGET(g_object_get_data(G_OBJECT(parent_dialog), "datafile_entry"));
    if (!datafile_entry || !GTK_IS_ENTRY(datafile_entry)) {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 错误：未找到路径输入框");
        return;
    }
    
    const gchar* filepath = gtk_entry_get_text(GTK_ENTRY(datafile_entry));
    if (!filepath || filepath[0] == '\0') {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 错误：路径为空");
        return;
    }
    
    // 检查文件是否已存在
    if (g_file_test(filepath, G_FILE_TEST_EXISTS)) {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 文件已存在，无法创建新文件");
        return;
    }
    
    // 创建目录（如果不存在）
    gchar* dir = g_path_get_dirname(filepath);
    if (!g_file_test(dir, G_FILE_TEST_IS_DIR)) {
        if (g_mkdir_with_parents(dir, 0700) != 0) {
            gtk_label_set_text(GTK_LABEL(status_label), "❌ 无法创建目录");
            g_free(dir);
            return;
        }
    }
    g_free(dir);
    
    // 创建空文件（Tox 库会在首次保存时写入数据）
    FILE* f = fopen(filepath, "wb");
    if (f) {
        fclose(f);
        gtk_label_set_text(GTK_LABEL(status_label), "✅ 新文件已创建，可以开始使用");
        
        // 设置文件权限为仅用户可读写
        chmod(filepath, 0600);
    } else {
        gtk_label_set_text(GTK_LABEL(status_label), "❌ 无法创建文件（权限问题？）");
    }
}

/**
 * 回调函数：立即持久化 Tox 数据
 */
static void save_datafile_clicked(GtkWidget* widget, gpointer data) {
    (void)widget;
    MainWindow* win = (MainWindow*)data;
    
    // 获取父对话框
    GtkWidget* parent_dialog = gtk_widget_get_toplevel(widget);
    if (!GTK_IS_DIALOG(parent_dialog)) {
        return;
    }
    
    // 获取状态标签
    GtkWidget* datafile_status_label = GTK_WIDGET(g_object_get_data(G_OBJECT(parent_dialog), "datafile_status_label"));
    
    // 检查是否有 toxic_ctx
#ifdef HAVE_LIBTOXIC
    if (!win->toxic_ctx) {
        if (datafile_status_label) {
            gtk_label_set_text(GTK_LABEL(datafile_status_label), "❌ Tox 未初始化");
        }
        return;
    }
    
    // 保存数据
    printf("💾 手动保存 Tox 数据...\n");
    int ret = toxic_instance_save(win->toxic_ctx->tox);
    
    if (datafile_status_label) {
        if (ret == 0) {
            gtk_label_set_text(GTK_LABEL(datafile_status_label), "✅ 数据已保存到文件");
        } else {
            gtk_label_set_text(GTK_LABEL(datafile_status_label), "❌ 保存失败");
        }
    }
#else
    if (datafile_status_label) {
        gtk_label_set_text(GTK_LABEL(datafile_status_label), "❌ 不支持 libtoxic");
    }
#endif
}

/**
 * 回调函数：收到好友请求
 */
static void on_friend_request_received(ToxicIntegration *ctx, 
                                        const char *public_key_hex,
                                        const char *message,
                                        void *user_data) {
    (void)ctx;
    MainWindow* win = (MainWindow*)user_data;
    
    printf("📬 收到好友请求：%s - %s\n", public_key_hex, message);
    
    // 添加到消息列表
    char preview[512];
    snprintf(preview, sizeof(preview), "📬 好友请求：%s", 
             message[0] ? message : "(无消息)");
    
    message_list_add(win, TOXIC_GTK_MSG_TYPE_FRIEND_REQ, 
                      public_key_hex, preview,
                      NULL, NULL);
    
    // 状态栏提示
    gtk_label_set_text(GTK_LABEL(win->status_label), "📬 收到好友请求");
}

/**
 * 显示好友请求通知对话框
 */
static gboolean show_friend_request_notification(gpointer user_data) {
    MainWindow* win = (MainWindow*)user_data;
    
    if (!win || !win->toxic_ctx) {
        return G_SOURCE_REMOVE;
    }
    
    // 获取所有待处理的请求
    int count;
    ToxicFriendRequestInfo *requests = toxic_integration_get_friend_requests(win->toxic_ctx, &count);
    
    if (!requests || count == 0) {
        if (requests) g_free(requests);
        return G_SOURCE_REMOVE;
    }
    
    // 为每个请求显示对话框
    for (int i = 0; i < count; i++) {
        GtkWidget* dialog = gtk_dialog_new_with_buttons(
            "收到好友请求",
            GTK_WINDOW(win->window),
            GTK_DIALOG_MODAL,
            "接受", GTK_RESPONSE_ACCEPT,
            "拒绝", GTK_RESPONSE_REJECT,
            NULL
        );
        
        // 显示信息
        char msg[1024];
        snprintf(msg, sizeof(msg), 
                 "公钥：%.32s...\n消息：%s", 
                 requests[i].public_key_hex, 
                 requests[i].message[0] ? requests[i].message : "(无消息)");
        
        GtkWidget* label = gtk_label_new(msg);
        gtk_label_set_selectable(GTK_LABEL(label), TRUE);
        
        GtkWidget* content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
        gtk_box_pack_start(GTK_BOX(content), label, FALSE, FALSE, 10);
        
        gtk_widget_show_all(dialog);
        
        int response = gtk_dialog_run(GTK_DIALOG(dialog));
        if (response == GTK_RESPONSE_ACCEPT) {
            toxic_integration_accept_friend(win->toxic_ctx, requests[i].public_key_hex);
            printf("✅ 已接受好友请求\n");
        } else {
            toxic_integration_reject_friend(win->toxic_ctx, requests[i].public_key_hex);
            printf("❌ 已拒绝好友请求\n");
        }
        
        gtk_widget_destroy(dialog);
    }
    
    g_free(requests);
    return G_SOURCE_REMOVE;
}

/* ============ 消息列表管理 ============ */

/**
 * 创建消息列表（重构版）
 */
static void create_message_list_v2(MainWindow* win) {
    win->message_list_frame = gtk_frame_new("消息列表");
    gtk_box_pack_start(GTK_BOX(win->left_panel), win->message_list_frame, TRUE, TRUE, 0);
    
    win->message_list_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(win->message_list_scroll),
                                    GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(win->message_list_scroll), 150);
    gtk_container_add(GTK_CONTAINER(win->message_list_frame), win->message_list_scroll);
    
    // 创建列表存储
    win->message_list_store = gtk_list_store_new(4, 
                                                  G_TYPE_STRING,  // 类型图标
                                                  G_TYPE_STRING,  // 发送者
                                                  G_TYPE_STRING,  // 内容预览
                                                  G_TYPE_POINTER); // 消息记录指针
    
    win->message_list_view = gtk_tree_view_new_with_model(GTK_TREE_MODEL(win->message_list_store));
    gtk_container_add(GTK_CONTAINER(win->message_list_scroll), win->message_list_view);
    
    // 添加列
    GtkCellRenderer *renderer;
    GtkTreeViewColumn *column;
    
    // 类型图标列
    renderer = gtk_cell_renderer_pixbuf_new();
    column = gtk_tree_view_column_new_with_attributes("", renderer,
                                                       "icon-name", 0,
                                                       NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->message_list_view), column);
    gtk_tree_view_column_set_sizing(column, GTK_TREE_VIEW_COLUMN_FIXED);
    gtk_tree_view_column_set_fixed_width(column, 30);
    
    // 发送者列
    renderer = gtk_cell_renderer_text_new();
    column = gtk_tree_view_column_new_with_attributes("发送者", renderer,
                                                       "text", 1,
                                                       NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->message_list_view), column);
    gtk_tree_view_column_set_sizing(column, GTK_TREE_VIEW_COLUMN_FIXED);
    gtk_tree_view_column_set_fixed_width(column, 100);
    
    // 内容列
    renderer = gtk_cell_renderer_text_new();
    g_object_set(renderer, "ellipsize", PANGO_ELLIPSIZE_END, NULL);
    column = gtk_tree_view_column_new_with_attributes("内容", renderer,
                                                       "text", 2,
                                                       NULL);
    gtk_tree_view_append_column(GTK_TREE_VIEW(win->message_list_view), column);
    gtk_tree_view_column_set_expand(column, TRUE);
    
    // 初始化消息记录数组
    win->message_records = g_array_new(FALSE, TRUE, sizeof(MessageRecord*));
    
    // 右键菜单
    win->message_context_menu = gtk_menu_new();
    
    win->accept_req_item = gtk_menu_item_new_with_label("接受好友请求");
    gtk_menu_shell_append(GTK_MENU_SHELL(win->message_context_menu), win->accept_req_item);
    g_signal_connect(win->accept_req_item, "activate", G_CALLBACK(on_accept_friend_request), win);
    
    win->reject_req_item = gtk_menu_item_new_with_label("拒绝好友请求");
    gtk_menu_shell_append(GTK_MENU_SHELL(win->message_context_menu), win->reject_req_item);
    g_signal_connect(win->reject_req_item, "activate", G_CALLBACK(on_reject_friend_request), win);
    
    win->delete_message_menu_item = gtk_menu_item_new_with_label("删除消息");
    gtk_menu_shell_append(GTK_MENU_SHELL(win->message_context_menu), win->delete_message_menu_item);
    g_signal_connect(win->delete_message_menu_item, "activate", G_CALLBACK(on_delete_message), win);
    
    gtk_widget_show_all(win->message_context_menu);
    
    // 连接信号
    g_signal_connect(win->message_list_view, "button-press-event", G_CALLBACK(on_message_list_right_click), win);
    g_signal_connect(win->message_list_view, "row-activated", G_CALLBACK(on_message_double_click), win);
}

/**
 * 添加消息到列表
 */
static void message_list_add(MainWindow* win, ToxicGtkMsgType type, 
                              const char* sender, const char* content,
                              gpointer data, GDestroyNotify data_free) {
    if (!win || !win->message_list_store) return;
    
    // 创建消息记录
    MessageRecord *msg = g_new(MessageRecord, 1);
    msg->type = type;
    strncpy(msg->sender, sender, sizeof(msg->sender) - 1);
    strncpy(msg->content, content, sizeof(msg->content) - 1);
    
    // 时间戳
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(msg->timestamp, sizeof(msg->timestamp), "%H:%M", tm_info);
    
    msg->data = data;
    msg->data_free = data_free;
    
    // 添加到数组
    g_array_append_val(win->message_records, msg);
    int idx = win->message_records->len - 1;
    
    // 添加到 GTK 列表
    GtkTreeIter iter;
    gtk_list_store_append(win->message_list_store, &iter);
    
    const char* icon = "dialog-information";
    if (type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ) {
        icon = "mail-unread";
    } else if (type == TOXIC_GTK_MSG_TYPE_SYSTEM) {
        icon = "system-run";
    }
    
    gtk_list_store_set(win->message_list_store, &iter,
                        0, icon,
                        1, sender,
                        2, content,
                        3, GINT_TO_POINTER(idx),
                        -1);
}

/**
 * 获取选中的消息记录
 */
static MessageRecord* message_list_get_selected(MainWindow* win) {
    if (!win || !win->message_list_view) return NULL;
    
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->message_list_view));
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        return NULL;
    }
    
    gint idx;
    gtk_tree_model_get(model, &iter, 3, &idx, -1);
    
    if (idx < 0 || idx >= (int)win->message_records->len) {
        return NULL;
    }
    
    return g_array_index(win->message_records, MessageRecord*, idx);
}

/**
 * 删除选中的消息
 */
static void message_list_delete_selected(MainWindow* win) {
    if (!win || !win->message_list_view) return;
    
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->message_list_view));
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        return;
    }
    
    gint idx;
    gtk_tree_model_get(model, &iter, 3, &idx, -1);
    
    if (idx >= 0 && idx < (int)win->message_records->len) {
        MessageRecord *msg = g_array_index(win->message_records, MessageRecord*, idx);
        
        // 释放附加数据
        if (msg->data && msg->data_free) {
            msg->data_free(msg->data);
        }
        
        // 从数组移除
        g_array_remove_index(win->message_records, idx);
        g_free(msg);  // 释放消息记录本身
        
        // 从 GTK 列表移除
        gtk_list_store_remove(GTK_LIST_STORE(model), &iter);
        
        // ⚠️ 关键：更新所有后续消息的索引
        // 因为 g_array_remove_index 会移动后续元素
        GtkTreeIter update_iter;
        gboolean valid = gtk_tree_model_get_iter_first(model, &update_iter);
        int current_idx = 0;
        
        while (valid) {
            // 更新索引列
            gtk_list_store_set(GTK_LIST_STORE(model), &update_iter, 3, current_idx, -1);
            valid = gtk_tree_model_iter_next(model, &update_iter);
            current_idx++;
        }
        
        // 强制刷新视图
        gtk_widget_queue_draw(win->message_list_view);
    }
}

/**
 * 右键点击回调
 */
static gboolean on_message_list_right_click(GtkWidget *widget, GdkEventButton *event, gpointer user_data) {
    (void)widget;
    MainWindow* win = (MainWindow*)user_data;
    
    if (event->button == GDK_BUTTON_SECONDARY) {  // 右键
        MessageRecord *msg = message_list_get_selected(win);
        if (msg) {
            // 根据消息类型显示/隐藏菜单项
            gtk_widget_set_visible(win->accept_req_item, 
                                    msg->type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ);
            gtk_widget_set_visible(win->reject_req_item, 
                                    msg->type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ);
            
            gtk_menu_popup_at_pointer(GTK_MENU(win->message_context_menu), 
                                       (const GdkEvent*)event);
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * 双击回调
 */
static void on_message_double_click(GtkTreeView *tree_view, GtkTreePath *path, 
                                     GtkTreeViewColumn *column, gpointer user_data) {
    (void)tree_view;
    (void)path;
    (void)column;
    MainWindow* win = (MainWindow*)user_data;
    
    MessageRecord *msg = message_list_get_selected(win);
    if (msg) {
        if (msg->type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ) {
            // 显示好友请求处理对话框
            show_friend_request_detail(win, msg);
        } else if (msg->type == TOXIC_GTK_MSG_TYPE_CHAT) {
            // 显示聊天消息详情
            show_message_detail(win, msg);
        }
    }
}

/**
 * 显示好友请求详情对话框
 */
static void show_friend_request_detail(MainWindow* win, MessageRecord *msg) {
    if (!win || !msg) return;
    
    GtkWidget* dialog = gtk_dialog_new_with_buttons(
        "好友请求详情",
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL,
        "接受", GTK_RESPONSE_ACCEPT,
        "拒绝", GTK_RESPONSE_REJECT,
        "关闭", GTK_RESPONSE_CLOSE,
        NULL
    );
    
    GtkWidget* content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_set_border_width(GTK_CONTAINER(content), 10);
    
    GtkWidget* grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    
    // 公钥标签
    GtkWidget* pk_label = gtk_label_new("公钥:");
    gtk_label_set_xalign(GTK_LABEL(pk_label), 0.0);
    gtk_grid_attach(GTK_GRID(grid), pk_label, 0, 0, 1, 1);
    
    // 公钥值（可选择复制）
    GtkWidget* pk_entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(pk_entry), msg->sender);
    gtk_editable_set_editable(GTK_EDITABLE(pk_entry), FALSE);
    gtk_grid_attach(GTK_GRID(grid), pk_entry, 1, 0, 1, 1);
    
    // 名称标签
    GtkWidget* name_label = gtk_label_new("昵称:");
    gtk_label_set_xalign(GTK_LABEL(name_label), 0.0);
    gtk_grid_attach(GTK_GRID(grid), name_label, 0, 1, 1, 1);
    
    // 名称值（可编辑，显示请求者的昵称或默认值）
    GtkWidget* name_entry = gtk_entry_new();
    
    // 说明：Tox 好友请求只包含公钥和消息，不包含昵称
    // 昵称是成为好友后通过 tox_friend_get_name 获取的
    // 尝试获取请求者的昵称（如果已经是好友）
    char current_nick[TOX_MAX_NAME_LENGTH] = "";
    if (win->toxic_ctx) {
        // 解析公钥
        uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
        for (int i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
            unsigned int byte;
            if (sscanf(&msg->sender[i*2], "%2x", &byte) == 1) {
                public_key[i] = (uint8_t)byte;
            }
        }
        
        // 获取好友编号
        Tox_Err_Friend_By_Public_Key err;
        uint32_t friend_num = tox_friend_by_public_key(win->toxic_ctx->tox->tox, 
                                                        public_key, &err);
        if (err == TOX_ERR_FRIEND_BY_PUBLIC_KEY_OK) {
            // 获取昵称
            size_t nick_len = tox_friend_get_name_size(win->toxic_ctx->tox->tox, 
                                                        friend_num, NULL);
            if (nick_len > 0 && nick_len < TOX_MAX_NAME_LENGTH) {
                Tox_Err_Friend_Query qerr;
                tox_friend_get_name(win->toxic_ctx->tox->tox, friend_num, 
                                    (uint8_t*)current_nick, &qerr);
                current_nick[nick_len] = '\0';
            }
        }
    }
    
    // 设置默认值（如果有昵称则显示，否则显示占位符）
    if (current_nick[0] != '\0') {
        gtk_entry_set_text(GTK_ENTRY(name_entry), current_nick);
    } else {
        gtk_entry_set_placeholder_text(GTK_ENTRY(name_entry), 
                                        "Tox 请求不包含昵称，接受后可设置");
    }
    
    gtk_grid_attach(GTK_GRID(grid), name_entry, 1, 1, 1, 1);
    
    // 消息标签
    GtkWidget* msg_label = gtk_label_new("消息:");
    gtk_label_set_xalign(GTK_LABEL(msg_label), 0.0);
    gtk_grid_attach(GTK_GRID(grid), msg_label, 0, 2, 1, 1);
    
    // 消息内容
    GtkWidget* msg_text = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(msg_text), FALSE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(msg_text), GTK_WRAP_WORD_CHAR);
    GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(msg_text));
    gtk_text_buffer_set_text(buffer, msg->content, -1);
    
    GtkWidget* msg_scroll = gtk_scrolled_window_new(NULL, NULL);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(msg_scroll), 80);
    gtk_container_add(GTK_CONTAINER(msg_scroll), msg_text);
    gtk_grid_attach(GTK_GRID(grid), msg_scroll, 0, 3, 2, 1);
    
    gtk_container_add(GTK_CONTAINER(content), grid);
    gtk_widget_show_all(dialog);
    
    int response = gtk_dialog_run(GTK_DIALOG(dialog));
    if (response == GTK_RESPONSE_ACCEPT) {
        if (win->toxic_ctx) {
            toxic_integration_accept_friend(win->toxic_ctx, msg->sender);
            gtk_label_set_text(GTK_LABEL(win->status_label), "✅ 已接受好友请求");
            
            // 延迟更新好友列表
            g_timeout_add(500, (GSourceFunc)update_friend_list_delayed, win);
        }
    } else if (response == GTK_RESPONSE_REJECT) {
        if (win->toxic_ctx) {
            toxic_integration_reject_friend(win->toxic_ctx, msg->sender);
            gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 已拒绝好友请求");
        }
    }
    
    gtk_widget_destroy(dialog);
}

/**
 * 显示消息详情对话框
 */
static void show_message_detail(MainWindow* win, MessageRecord *msg) {
    (void)win;
    (void)msg;
    // TODO: 实现消息详情显示
    printf("📄 显示消息详情：%s - %s\n", msg->sender, msg->content);
}

/**
 * 接受好友请求菜单回调
 */
static void on_accept_friend_request(GtkMenuItem *menuitem, gpointer user_data) {
    (void)menuitem;
    MainWindow* win = (MainWindow*)user_data;
    
    MessageRecord *msg = message_list_get_selected(win);
    if (msg && msg->type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ && win->toxic_ctx) {
        int ret = toxic_integration_accept_friend(win->toxic_ctx, msg->sender);
        
        if (ret == 0) {
            gtk_label_set_text(GTK_LABEL(win->status_label), "✅ 已接受好友请求");
            
            // 延迟删除消息（确保操作完成）
            g_timeout_add(100, (GSourceFunc)delete_selected_message_delayed, win);
            
            // 延迟更新好友列表（等待 Tox 完成添加）
            g_timeout_add(500, (GSourceFunc)update_friend_list_delayed, win);
        } else {
            gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 接受失败");
        }
    }
}

/**
 * 延迟删除选中消息
 */
static gboolean delete_selected_message_delayed(gpointer user_data) {
    MainWindow* win = (MainWindow*)user_data;
    message_list_delete_selected(win);
    return G_SOURCE_REMOVE;
}

/**
 * 延迟更新好友列表的回调
 */
static gboolean update_friend_list_delayed(gpointer user_data) {
    MainWindow* win = (MainWindow*)user_data;
    if (win && win->toxic_ctx) {
        update_friend_list(win);
    }
    return G_SOURCE_REMOVE;
}

/**
 * 拒绝好友请求菜单回调
 */
static void on_reject_friend_request(GtkMenuItem *menuitem, gpointer user_data) {
    (void)menuitem;
    MainWindow* win = (MainWindow*)user_data;
    
    MessageRecord *msg = message_list_get_selected(win);
    if (msg && msg->type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ && win->toxic_ctx) {
        toxic_integration_reject_friend(win->toxic_ctx, msg->sender);
        gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 已拒绝好友请求");
        
        // 延迟删除消息
        g_timeout_add(100, (GSourceFunc)delete_selected_message_delayed, win);
    }
}

/**
 * 删除消息菜单回调
 */
static void on_delete_message(GtkMenuItem *menuitem, gpointer user_data) {
    (void)menuitem;
    MainWindow* win = (MainWindow*)user_data;
    
    message_list_delete_selected(win);
}

/* ============ 好友列表管理 ============ */

/**
 * 更新好友列表
 */
static void update_friend_list(MainWindow* win) {
    if (!win || !win->toxic_ctx || !win->friend_list_view) return;
    
    // 保存当前选中的好友公钥（避免刷新后丢失选择状态）
    gchar* selected_public_key = NULL;
    GtkTreeSelection* selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->friend_list_view));
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gtk_tree_model_get(model, &iter, 3, &selected_public_key, -1);  // 第 4 列是公钥
    }
    
    GtkListStore *store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(win->friend_list_view)));
    gtk_list_store_clear(store);
    
    // 获取好友列表
    int count;
    ToxicFriendInfo *friends = toxic_integration_get_friends(win->toxic_ctx, &count);
    
    if (!friends || count == 0) {
        if (friends) toxic_integration_friends_free(friends);
        return;
    }
    
    // 添加好友到列表
    for (int i = 0; i < count; i++) {
        friend_list_add(win, 
                        friends[i].name, 
                        friends[i].public_key_hex, 
                        friends[i].online);
    }
    
    toxic_integration_friends_free(friends);
    
    // 恢复选择状态
    if (selected_public_key) {
        GtkTreeModel *model = GTK_TREE_MODEL(store);
        GtkTreeIter iter;
        if (gtk_tree_model_get_iter_first(model, &iter)) {
            do {
                gchar* pk;
                gtk_tree_model_get(model, &iter, 3, &pk, -1);
                if (pk && strcmp(pk, selected_public_key) == 0) {
                    gtk_tree_selection_select_iter(selection, &iter);
                    g_free(pk);
                    break;
                }
                g_free(pk);
            } while (gtk_tree_model_iter_next(model, &iter));
        }
        g_free(selected_public_key);
    }
    
    printf("👥 好友列表已更新：%d 个好友\n", count);
}

/**
 * 添加好友到列表
 */
static void friend_list_add(MainWindow* win, const char* name, const char* public_key, gboolean online) {
    if (!win || !win->friend_list_view) return;
    
    GtkListStore *store = GTK_LIST_STORE(gtk_tree_view_get_model(GTK_TREE_VIEW(win->friend_list_view)));
    
    // 优先使用本地别名（如果有）
    const char* display_name = NULL;
    if (win->friend_storage) {
        display_name = friend_storage_get_alias(win->friend_storage, public_key);
    }
    
    // 如果没有本地别名，使用 Tox 昵称或公钥
    if (!display_name || strlen(display_name) == 0) {
        display_name = (name && strlen(name) > 0) ? name : public_key;
    }
    
    GtkTreeIter iter;
    gtk_list_store_append(store, &iter);
    gtk_list_store_set(store, &iter,
                        0, online ? "network-wired" : "network-offline",
                        1, display_name,
                        2, online ? "在线" : "离线",
                        3, public_key,  // 存储公钥（隐藏列）
                        -1);
}

/* ============ 好友信息空壳功能 ============ */

/**
 * 查看好友信息菜单回调（空壳）
 */
static void on_view_friend_info(GtkMenuItem *menuitem, gpointer user_data) {
    (void)menuitem;
    MainWindow* win = (MainWindow*)user_data;
    
    // TODO: 获取选中的好友
    // 暂时显示空壳弹窗
    show_friend_info_dialog(win);
}

/**
 * 显示好友信息对话框
 * 
 * 类似本用户信息弹窗，但只有昵称可编辑，其他只读
 */
static void show_friend_info_dialog(MainWindow* win) {
    if (!win) return;
    
    // 获取选中的好友
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->friend_list_view));
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gtk_label_set_text(GTK_LABEL(win->status_label), "⚠️  请先选择好友");
        return;
    }
    
    // 获取好友数据
    gchar *name, *public_key, *status_text;
    gtk_tree_model_get(model, &iter,
                        1, &name,
                        2, &status_text,
                        3, &public_key,  // 从隐藏列获取公钥
                        -1);
    
    // ✅ 从 Tox 获取真实数据
    char real_nick[TOX_MAX_NAME_LENGTH] = "";
    char real_status_msg[TOX_MAX_STATUS_MESSAGE_LENGTH] = "";
    int real_online = 0;
    
    if (win->toxic_ctx) {
        // 解析公钥
        uint8_t pk[TOX_PUBLIC_KEY_SIZE];
        for (int i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
            unsigned int byte;
            if (sscanf(&public_key[i*2], "%2x", &byte) == 1) {
                pk[i] = (uint8_t)byte;
            }
        }
        
        // 获取好友编号
        Tox_Err_Friend_By_Public_Key err;
        uint32_t friend_num = tox_friend_by_public_key(win->toxic_ctx->tox->tox, pk, &err);
        
        if (err == TOX_ERR_FRIEND_BY_PUBLIC_KEY_OK) {
            // 获取昵称
            size_t nick_len = tox_friend_get_name_size(win->toxic_ctx->tox->tox, friend_num, NULL);
            if (nick_len > 0 && nick_len < TOX_MAX_NAME_LENGTH) {
                Tox_Err_Friend_Query qerr;
                tox_friend_get_name(win->toxic_ctx->tox->tox, friend_num, (uint8_t*)real_nick, &qerr);
                real_nick[nick_len] = '\0';
            }
            
            // 获取状态消息
            size_t status_len = tox_friend_get_status_message_size(win->toxic_ctx->tox->tox, friend_num, NULL);
            if (status_len > 0 && status_len < TOX_MAX_STATUS_MESSAGE_LENGTH) {
                Tox_Err_Friend_Query qerr;
                tox_friend_get_status_message(win->toxic_ctx->tox->tox, friend_num, (uint8_t*)real_status_msg, &qerr);
                real_status_msg[status_len] = '\0';
            }
            
            // 获取在线状态
            Tox_Connection conn = tox_friend_get_connection_status(win->toxic_ctx->tox->tox, friend_num, NULL);
            real_online = (conn != TOX_CONNECTION_NONE);
        }
    }
    
    GtkWidget* dialog = gtk_dialog_new_with_buttons(
        "好友信息",
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL,
        "关闭", GTK_RESPONSE_CLOSE,
        NULL
    );
    
    gtk_window_set_default_size(GTK_WINDOW(dialog), 400, 500);
    
    GtkWidget* content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    gtk_container_set_border_width(GTK_CONTAINER(content), 10);
    
    GtkWidget* main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    
    // 头像区域（全尺寸展示 + 保存按钮）
    GtkWidget* avatar_frame = gtk_frame_new("头像");
    gtk_box_pack_start(GTK_BOX(main_box), avatar_frame, FALSE, FALSE, 0);
    
    GtkWidget* avatar_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(avatar_box), 10);
    
    GtkWidget* avatar_image = gtk_image_new_from_icon_name("avatar-default", 
                                                            GTK_ICON_SIZE_DIALOG);
    gtk_image_set_pixel_size(GTK_IMAGE(avatar_image), 200);  // 全尺寸展示
    gtk_widget_set_halign(avatar_image, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(avatar_image, GTK_ALIGN_CENTER);
    gtk_box_pack_start(GTK_BOX(avatar_box), avatar_image, FALSE, FALSE, 0);
    
    // 保存按钮（空壳功能）
    GtkWidget* save_avatar_btn = gtk_button_new_with_label("💾 保存头像");
    gtk_widget_set_tooltip_text(save_avatar_btn, "保存好友头像到本地（功能尚未实现）");
    gtk_widget_set_halign(save_avatar_btn, GTK_ALIGN_CENTER);
    g_signal_connect(save_avatar_btn, "clicked", G_CALLBACK(on_save_friend_avatar_clicked), win);
    gtk_box_pack_start(GTK_BOX(avatar_box), save_avatar_btn, FALSE, FALSE, 0);
    
    gtk_container_add(GTK_CONTAINER(avatar_frame), avatar_box);
    
    // 信息区域
    GtkWidget* info_frame = gtk_frame_new("详细信息");
    gtk_box_pack_start(GTK_BOX(main_box), info_frame, TRUE, TRUE, 0);
    
    GtkWidget* grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_container_set_border_width(GTK_CONTAINER(grid), 10);
    
    // 昵称（可编辑）+ 按钮
    GtkWidget* nick_label = gtk_label_new("昵称:");
    gtk_label_set_xalign(GTK_LABEL(nick_label), 0.0);
    gtk_grid_attach(GTK_GRID(grid), nick_label, 0, 0, 1, 1);
    
    GtkWidget* nick_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    
    GtkWidget* nick_entry = gtk_entry_new();
    // ✅ 使用从 Tox 获取的真实昵称作为默认值
    gtk_entry_set_text(GTK_ENTRY(nick_entry), real_nick[0] ? real_nick : (name ? name : ""));
    gtk_widget_set_hexpand(nick_entry, TRUE);
    gtk_box_pack_start(GTK_BOX(nick_box), nick_entry, TRUE, TRUE, 0);
    
    // 保存按钮
    GtkWidget* save_btn = gtk_button_new_with_label("保存");
    gtk_widget_set_tooltip_text(save_btn, "保存自定义昵称到本地");
    g_signal_connect(save_btn, "clicked", G_CALLBACK(on_save_friend_nick), win);
    gtk_box_pack_start(GTK_BOX(nick_box), save_btn, FALSE, FALSE, 0);
    
    // 同步按钮
    GtkWidget* sync_btn = gtk_button_new_with_label("同步");
    gtk_widget_set_tooltip_text(sync_btn, "从 Tox 网络获取好友真实昵称");
    g_signal_connect(sync_btn, "clicked", G_CALLBACK(on_sync_friend_nick), win);
    gtk_box_pack_start(GTK_BOX(nick_box), sync_btn, FALSE, FALSE, 0);
    
    gtk_grid_attach(GTK_GRID(grid), nick_box, 1, 0, 1, 1);
    
    // Tox ID（只读）- 从公钥生成
    GtkWidget* id_label = gtk_label_new("Tox ID:");
    gtk_label_set_xalign(GTK_LABEL(id_label), 0.0);
    gtk_grid_attach(GTK_GRID(grid), id_label, 0, 1, 1, 1);
    
    GtkWidget* id_entry = gtk_entry_new();
    if (public_key && strlen(public_key) == 64) {
        // 格式化公钥为 Tox ID 格式（每 4 字符加空格）
        char tox_id[128] = {0};
        int pos = 0;
        for (int i = 0; i < 64 && public_key[i]; i++) {
            if (i > 0 && i % 4 == 0) {
                tox_id[pos++] = ' ';
            }
            tox_id[pos++] = public_key[i];
        }
        gtk_entry_set_text(GTK_ENTRY(id_entry), tox_id);
    } else {
        gtk_entry_set_placeholder_text(GTK_ENTRY(id_entry), "公钥格式不正确");
    }
    gtk_editable_set_editable(GTK_EDITABLE(id_entry), FALSE);
    gtk_grid_attach(GTK_GRID(grid), id_entry, 1, 1, 1, 1);
    
    // 状态消息（只读）- ✅ 使用从 Tox 获取的真实值
    GtkWidget* status_label = gtk_label_new("状态消息:");
    gtk_label_set_xalign(GTK_LABEL(status_label), 0.0);
    gtk_grid_attach(GTK_GRID(grid), status_label, 0, 2, 1, 1);
    
    GtkWidget* status_entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(status_entry), real_status_msg[0] ? real_status_msg : "无");
    gtk_editable_set_editable(GTK_EDITABLE(status_entry), FALSE);
    gtk_grid_attach(GTK_GRID(grid), status_entry, 1, 2, 1, 1);
    
    // 在线状态（只读）- ✅ 使用从 Tox 获取的真实值
    GtkWidget* online_label = gtk_label_new("在线状态:");
    gtk_label_set_xalign(GTK_LABEL(online_label), 0.0);
    gtk_grid_attach(GTK_GRID(grid), online_label, 0, 3, 1, 1);
    
    GtkWidget* online_entry = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(online_entry), real_online ? "在线 🟢" : "离线 🔴");
    gtk_editable_set_editable(GTK_EDITABLE(online_entry), FALSE);
    gtk_grid_attach(GTK_GRID(grid), online_entry, 1, 3, 1, 1);
    
    gtk_container_add(GTK_CONTAINER(info_frame), grid);
    gtk_container_add(GTK_CONTAINER(content), main_box);
    gtk_widget_show_all(dialog);
    
    // 清理
    if (name) g_free(name);
    if (public_key) g_free(public_key);
    if (status_text) g_free(status_text);
    
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

/* ============ 好友昵称保存/同步 ============ */

/**
 * 保存自定义昵称（持久化存储）
 */
static void on_save_friend_nick(GtkWidget *widget, gpointer user_data) {
    (void)widget;
    MainWindow* win = (MainWindow*)user_data;
    
    // 获取父对话框
    GtkWidget* dialog = gtk_widget_get_toplevel(widget);
    if (!GTK_IS_DIALOG(dialog)) return;
    
    // 获取当前选中的好友公钥
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->friend_list_view));
    GtkTreeModel *model;
    GtkTreeIter iter;
    gchar* public_key = NULL;
    
    if (gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gtk_tree_model_get(model, &iter, 3, &public_key, -1);
    }
    
    if (!public_key) {
        gtk_label_set_text(GTK_LABEL(win->status_label), "⚠️ 请先选择好友");
        return;
    }
    
    GtkWidget* content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    GList *children = gtk_container_get_children(GTK_CONTAINER(content));
    
    // 遍历查找昵称输入框
    for (GList *child_iter = children; child_iter != NULL; child_iter = child_iter->next) {
        GtkWidget *child = GTK_WIDGET(child_iter->data);
        if (GTK_IS_BOX(child)) {
            // 找到主 box，继续查找
            GList *main_children = gtk_container_get_children(GTK_CONTAINER(child));
            for (GList *m_iter = main_children; m_iter != NULL; m_iter = m_iter->next) {
                GtkWidget *m_child = GTK_WIDGET(m_iter->data);
                if (GTK_IS_FRAME(m_child)) {
                    GtkWidget *frame_child = gtk_bin_get_child(GTK_BIN(m_child));
                    if (GTK_IS_GRID(frame_child)) {
                        // 找到 grid，查找昵称输入框
                        GtkWidget *nick_box = gtk_grid_get_child_at(GTK_GRID(frame_child), 1, 0);
                        if (GTK_IS_BOX(nick_box)) {
                            GList *box_children = gtk_container_get_children(GTK_CONTAINER(nick_box));
                            if (box_children && GTK_IS_ENTRY(box_children->data)) {
                                GtkEntry *entry = GTK_ENTRY(box_children->data);
                                const gchar *new_nick = gtk_entry_get_text(entry);
                                
                                // 持久化保存到配置文件
                                if (win->friend_storage) {
                                    friend_storage_set_alias(win->friend_storage, public_key, new_nick);
                                    printf("💾 持久化保存昵称 [%s]: %s\n", public_key, new_nick);
                                }
                                
                                // 更新好友列表中的名称（第 1 列）
                                gtk_list_store_set(GTK_LIST_STORE(model), &iter, 1, new_nick, -1);
                                gtk_label_set_text(GTK_LABEL(win->status_label), 
                                                    "✅ 昵称已保存并持久化");
                            }
                            g_list_free(box_children);
                        }
                    }
                }
            }
            g_list_free(main_children);
        }
    }
    g_list_free(children);
    g_free(public_key);
}

/**
 * 同步好友真实昵称
 * 从 Tox 网络获取好友设置的真实昵称
 */
static void on_sync_friend_nick(GtkWidget *widget, gpointer user_data) {
    (void)widget;
    MainWindow* win = (MainWindow*)user_data;
    
    // 获取父对话框
    GtkWidget* dialog = gtk_widget_get_toplevel(widget);
    if (!GTK_IS_DIALOG(dialog)) return;
    
    // 获取选中的好友
    GtkTreeSelection *selection = gtk_tree_view_get_selection(GTK_TREE_VIEW(win->friend_list_view));
    GtkTreeModel *model;
    GtkTreeIter iter;
    
    if (!gtk_tree_selection_get_selected(selection, &model, &iter)) {
        gtk_label_set_text(GTK_LABEL(win->status_label), "⚠️  请先选择好友");
        return;
    }
    
    // 获取公钥
    gchar *public_key;
    gtk_tree_model_get(model, &iter, 3, &public_key, -1);
    
    if (!public_key || !win->toxic_ctx) {
        if (public_key) g_free(public_key);
        gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 无法获取好友信息");
        return;
    }
    
    // 解析公钥
    uint8_t pk[TOX_PUBLIC_KEY_SIZE];
    for (int i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
        unsigned int byte;
        if (sscanf(&public_key[i*2], "%2x", &byte) == 1) {
            pk[i] = (uint8_t)byte;
        }
    }
    g_free(public_key);
    
    // 获取好友编号
    Tox_Err_Friend_By_Public_Key err;
    uint32_t friend_num = tox_friend_by_public_key(win->toxic_ctx->tox->tox, pk, &err);
    
    if (err != TOX_ERR_FRIEND_BY_PUBLIC_KEY_OK) {
        gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 未找到该好友");
        return;
    }
    
    // ✅ 从 Tox 获取真实昵称
    size_t nick_len = tox_friend_get_name_size(win->toxic_ctx->tox->tox, friend_num, NULL);
    if (nick_len > 0 && nick_len < TOX_MAX_NAME_LENGTH) {
        Tox_Err_Friend_Query qerr;
        char real_nick[TOX_MAX_NAME_LENGTH];
        
        if (tox_friend_get_name(win->toxic_ctx->tox->tox, friend_num, (uint8_t*)real_nick, &qerr)) {
            real_nick[nick_len] = '\0';
            
            // 查找昵称输入框并更新
            GtkWidget* content = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
            GList *children = gtk_container_get_children(GTK_CONTAINER(content));
            
            for (GList *iter = children; iter != NULL; iter = iter->next) {
                GtkWidget *child = GTK_WIDGET(iter->data);
                if (GTK_IS_BOX(child)) {
                    GList *main_children = gtk_container_get_children(GTK_CONTAINER(child));
                    for (GList *m_iter = main_children; m_iter != NULL; m_iter = m_iter->next) {
                        GtkWidget *m_child = GTK_WIDGET(m_iter->data);
                        if (GTK_IS_FRAME(m_child)) {
                            GtkWidget *frame_child = gtk_bin_get_child(GTK_BIN(m_child));
                            if (GTK_IS_GRID(frame_child)) {
                                GtkWidget *nick_box = gtk_grid_get_child_at(GTK_GRID(frame_child), 1, 0);
                                if (GTK_IS_BOX(nick_box)) {
                                    GList *box_children = gtk_container_get_children(GTK_CONTAINER(nick_box));
                                    if (box_children && GTK_IS_ENTRY(box_children->data)) {
                                        GtkEntry *entry = GTK_ENTRY(box_children->data);
                                        gtk_entry_set_text(entry, real_nick);
                                        gtk_label_set_text(GTK_LABEL(win->status_label), 
                                                            "✅ 已从 Tox 同步昵称");
                                    }
                                    g_list_free(box_children);
                                }
                            }
                        }
                    }
                    g_list_free(main_children);
                }
            }
            g_list_free(children);
        } else {
            gtk_label_set_text(GTK_LABEL(win->status_label), "❌ 获取昵称失败");
        }
    } else {
        gtk_label_set_text(GTK_LABEL(win->status_label), "ℹ️  好友未设置昵称");
    }
}

/**
 * 回调函数：保存好友头像（空壳功能）
 */
static void on_save_friend_avatar_clicked(GtkWidget *widget, gpointer data) {
    (void)widget;
    MainWindow* win = (MainWindow*)data;
    
    printf("保存好友头像按钮点击。\n");
    main_window_update_status(win, "💾 保存头像功能尚未实现");
    
    // TODO: 实现头像保存功能
    // 1. 打开文件选择对话框选择保存位置
    // 2. 从 Tox 获取好友头像数据
    // 3. 保存到本地文件
}

/* ============ 消息列表刷新 ============ */

/**
 * 刷新消息列表（清理已处理的好友请求）
 */
static void on_refresh_message_list(GtkWidget *widget, gpointer user_data) {
    (void)widget;
    MainWindow* win = (MainWindow*)user_data;
    
    if (!win || !win->message_list_store || !win->message_records) return;
    
    // 遍历所有消息，删除已处理的好友请求
    // 从后往前遍历，避免索引问题
    for (int i = win->message_records->len - 1; i >= 0; i--) {
        MessageRecord *msg = g_array_index(win->message_records, MessageRecord*, i);
        
        if (msg->type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ) {
            // 好友请求消息，检查是否应该删除
            // 简单策略：所有好友请求都可以在刷新时删除
            // TODO: 可以根据实际处理状态来决定是否删除
            
            // 释放附加数据
            if (msg->data && msg->data_free) {
                msg->data_free(msg->data);
            }
            
            // 从数组移除
            g_array_remove_index(win->message_records, i);
            g_free(msg);
        }
    }
    
    // 重建 GTK 列表
    gtk_list_store_clear(win->message_list_store);
    
    // 重新添加所有消息
    for (guint i = 0; i < win->message_records->len; i++) {
        MessageRecord *msg = g_array_index(win->message_records, MessageRecord*, i);
        
        GtkTreeIter iter;
        gtk_list_store_append(win->message_list_store, &iter);
        
        const char* icon = "dialog-information";
        if (msg->type == TOXIC_GTK_MSG_TYPE_FRIEND_REQ) {
            icon = "mail-unread";
        } else if (msg->type == TOXIC_GTK_MSG_TYPE_SYSTEM) {
            icon = "system-run";
        }
        
        gtk_list_store_set(win->message_list_store, &iter,
                            0, icon,
                            1, msg->sender,
                            2, msg->content,
                            3, GINT_TO_POINTER(i),
                            -1);
    }
    
    gtk_label_set_text(GTK_LABEL(win->status_label), "✅ 消息列表已刷新");
    printf("🧹 刷新消息列表，当前消息数：%u\n", win->message_records->len);
}

/**
 * 定时刷新任务：每 5 秒刷新一次好友、群组、消息列表
 * 
 * @param win 主窗口指针
 * @return gboolean TRUE 继续执行，FALSE 停止
 */
static gboolean on_periodic_refresh(MainWindow* win) {
    if (!win || win->is_refreshing) {
        return TRUE;  // 继续定时器
    }
    
    // 防止重入
    win->is_refreshing = TRUE;
    
    // 只在连接状态下刷新
    if (win->connected && win->toxic_ctx) {
        // 1. 刷新好友列表（更新在线状态）
        if (win->friend_list_view) {
            update_friend_list(win);
        }
        
        // 2. 刷新群组列表
        if (win->group_list_view) {
            // TODO: 实现群组列表刷新
        }
        
        // 3. 刷新消息列表（如果有新消息）
        if (win->message_list_view && win->message_records) {
            // 消息列表由回调函数自动更新，这里可以做清理工作
        }
        
        // 统一日志输出
        printf("🔄 定时刷新：好友、群组、消息列表\n");
        
        // 更新好友数量显示（通过状态栏）
        main_window_update_friend_count(win, win->friend_count);
    }
    
    // 释放重入标志
    win->is_refreshing = FALSE;
    
    // 继续定时器
    return TRUE;
}

/**
 * 回调函数：上传按钮点击（空壳实现）
 */
static void on_upload_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    printf("上传按钮点击（功能待实现）\n");
    main_window_update_status(win, "上传功能开发中...");
}

/**
 * 回调函数：聊天输入框键盘事件（处理 Shift+Enter 插入换行）
 */
static gboolean on_chat_input_key_pressed(GtkWidget* widget, GdkEventKey* event, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 检查是否是 Shift+Enter 组合
    if (event->keyval == GDK_KEY_Return || event->keyval == GDK_KEY_KP_Enter) {
        // 检查 Shift 键是否按下
        if (event->state & GDK_SHIFT_MASK) {
            // Shift+Enter：插入换行符，让默认行为处理
            return FALSE;  // 继续传播事件，让 TextView 处理换行
        } else {
            // 单独按 Enter：发送消息
            on_send_message_clicked(NULL, win);
            return TRUE;  // 阻止事件继续传播
        }
    }
    
    return FALSE;  // 其他按键正常处理
}

/**
 * 回调函数：聊天输入框文本变化事件（自动调整高度）
 */
static void on_chat_input_changed(GtkTextBuffer* buffer, gpointer data) {
    MainWindow* win = (MainWindow*)data;
    
    // 根据当前界面获取输入框
    GtkTextView* input_view = NULL;
    if (win->current_ui_state == UI_STATE_CHAT) {
        input_view = GTK_TEXT_VIEW(win->chat_input_view);
    } else if (win->current_ui_state == UI_STATE_GROUP_CHAT) {
        input_view = GTK_TEXT_VIEW(win->group_chat_input_view);
    }
    
    if (!input_view) {
        return;
    }
    
    adjust_input_height(win, GTK_WIDGET(input_view));
}

/**
 * 辅助函数：根据文本内容调整输入框高度
 */
static void adjust_input_height(MainWindow* win, GtkWidget* input_view) {
    (void)win; // 未使用参数
    
    if (!input_view || !GTK_IS_TEXT_VIEW(input_view)) {
        return;
    }
    
    GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(input_view));
    GtkTextIter start, end;
    
    // 获取文本内容
    gtk_text_buffer_get_bounds(buffer, &start, &end);
    gchar* text = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);
    
    if (!text) {
        g_free(text);
        return;
    }
    
    // 计算行数
    gint line_count = 1;
    for (const gchar* p = text; *p != '\0'; p++) {
        if (*p == '\n') {
            line_count++;
        }
    }
    
    g_free(text);
    
    // 限制最大行数（最多 10 行）
    if (line_count > 10) {
        line_count = 10;
    }
    
    // 最小 1 行，最大 10 行
    if (line_count < 1) {
        line_count = 1;
    }
    
    // 计算目标高度（每行约 20 像素 + 边距）
    gint target_height = line_count * 20 + 10;
    
    // 限制最小和最大高度
    if (target_height < 40) {
        target_height = 40;
    }
    if (target_height > 200) {
        target_height = 200;
    }
    
    // 获取滚动窗口并调整高度
    GtkWidget* scroll_window = gtk_widget_get_parent(input_view);
    if (scroll_window && GTK_IS_SCROLLED_WINDOW(scroll_window)) {
        gtk_widget_set_size_request(scroll_window, -1, target_height);
    }
}
