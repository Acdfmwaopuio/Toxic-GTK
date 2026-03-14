/**
 * Toxic-GTK 主窗口实现
 * 
 * 这个文件实现了Toxic-GTK应用程序的主窗口。
 */

#include "gui/main_window.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 回调函数声明
static void on_window_destroy(GtkWidget* widget, gpointer data);
static void on_audio_call_clicked(GtkWidget* widget, gpointer data);
static void on_video_call_clicked(GtkWidget* widget, gpointer data);
static void on_home_clicked(GtkWidget* widget, gpointer data);
static void on_settings_clicked(GtkWidget* widget, gpointer data);
static void on_about_clicked(GtkWidget* widget, gpointer data);
static void on_quit_clicked(GtkWidget* widget, gpointer data);
static void on_send_message_clicked(GtkWidget* widget, gpointer data);
static void on_add_friend_clicked(GtkWidget* widget, gpointer data);
static void on_add_group_clicked(GtkWidget* widget, gpointer data);
static void on_friend_selected(GtkTreeView* tree_view, GtkTreePath* path, GtkTreeViewColumn* column, gpointer data);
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

// UI创建函数声明
static void create_menu_bar(MainWindow* win);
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
static void create_welcome_interface(MainWindow* win);
static void create_chat_interface(MainWindow* win);
static void switch_to_welcome_interface(MainWindow* win);
static void switch_to_chat_interface(MainWindow* win, const gchar* friend_name);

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
    
    // 创建菜单栏
    create_menu_bar(win);
    
    // 创建工具栏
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
    
    return win;
}

/**
 * 创建菜单栏
 */
static void create_menu_bar(MainWindow* win) {
    // 创建菜单栏
    win->menu_bar = gtk_menu_bar_new();
    gtk_box_pack_start(GTK_BOX(win->main_box), win->menu_bar, FALSE, FALSE, 0);
    
    // 文件菜单
    GtkWidget* file_menu_item = gtk_menu_item_new_with_label("文件");
    win->file_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(file_menu_item), win->file_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->menu_bar), file_menu_item);
    
    // 文件菜单项
    GtkWidget* quit_item = gtk_menu_item_new_with_label("退出");
    g_signal_connect(quit_item, "activate", G_CALLBACK(on_quit_clicked), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->file_menu), quit_item);
    
    // 编辑菜单
    GtkWidget* edit_menu_item = gtk_menu_item_new_with_label("编辑");
    win->edit_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(edit_menu_item), win->edit_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->menu_bar), edit_menu_item);
    
    // 视图菜单
    GtkWidget* view_menu_item = gtk_menu_item_new_with_label("视图");
    win->view_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(view_menu_item), win->view_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->menu_bar), view_menu_item);
    
    // 好友菜单
    GtkWidget* friends_menu_item = gtk_menu_item_new_with_label("好友");
    win->friends_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(friends_menu_item), win->friends_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->menu_bar), friends_menu_item);
    
    // 帮助菜单
    GtkWidget* help_menu_item = gtk_menu_item_new_with_label("帮助");
    win->help_menu = gtk_menu_new();
    gtk_menu_item_set_submenu(GTK_MENU_ITEM(help_menu_item), win->help_menu);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->menu_bar), help_menu_item);
    
    // 关于菜单项
    GtkWidget* about_item = gtk_menu_item_new_with_label("关于");
    g_signal_connect(about_item, "activate", G_CALLBACK(on_about_clicked), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->help_menu), about_item);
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
    
    // 创建模型并设置数据
    GtkListStore* store = gtk_list_store_new(3, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING);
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
    create_message_list(win);
}

/**
 * 创建右侧面板容器
 */
static void create_right_panel(MainWindow* win) {
    win->right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(win->right_panel), 5);
    gtk_paned_add2(GTK_PANED(win->content_paned), win->right_panel);
    
    // 创建欢迎界面和聊天界面，但初始只显示欢迎界面
    create_welcome_interface(win);
    create_chat_interface(win);
    
    // 初始显示欢迎界面
    switch_to_welcome_interface(win);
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
        "这是一个基于 libtoxcore 和 GTK 3 的即时通讯客户端。\n\n"
        "功能包括:\n"
        "- 安全的端到端加密通信\n"
        "- 好友列表管理\n"
        "- 一对一文本聊天\n"
        "- 群组聊天\n"
        "- 音频和视频通话\n"
        "- 文件传输\n\n"
        "要开始使用，请从左侧的好友列表中选择一个好友，\n"
        "或使用工具栏的'好友/群组'按钮管理联系人。"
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
    
    // 输入区域容器（水平布局）
    win->chat_input_container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
    gtk_box_pack_start(GTK_BOX(win->chat_container), win->chat_input_container, FALSE, FALSE, 0);
    
    // 消息输入框
    win->chat_input_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(win->chat_input_entry), "输入消息...");
    gtk_box_pack_start(GTK_BOX(win->chat_input_container), win->chat_input_entry, TRUE, TRUE, 0);
    
    // 发送按钮
    win->chat_send_button = gtk_button_new_with_label("发送");
    gtk_box_pack_start(GTK_BOX(win->chat_input_container), win->chat_send_button, FALSE, FALSE, 0);
    
    // 连接发送按钮的回调函数
    g_signal_connect(win->chat_send_button, "clicked", G_CALLBACK(on_send_message_clicked), win);
    
    // 连接输入框的回车键事件
    g_signal_connect(win->chat_input_entry, "activate", G_CALLBACK(on_send_message_clicked), win);
}

/**
 * 切换到欢迎界面
 */
static void switch_to_welcome_interface(MainWindow* win) {
    if (!win) {
        return;
    }
    
    win->current_ui_state = UI_STATE_WELCOME;
    
    if (!win->right_panel || !win->welcome_container) {
        return;
    }
    
    // 检查welcome_container是否已经是right_panel的子组件
    GList* children = gtk_container_get_children(GTK_CONTAINER(win->right_panel));
    
    // 如果welcome_container已经在right_panel中，不需要做任何事
    gboolean welcome_already_in_right_panel = FALSE;
    for (GList* iter = children; iter != NULL; iter = iter->next) {
        if (iter->data == win->welcome_container) {
            welcome_already_in_right_panel = TRUE;
            break;
        }
    }
    
    if (!welcome_already_in_right_panel) {
        // 移除当前显示的内容
        if (children) {
            for (GList* iter = children; iter != NULL; iter = iter->next) {
                if (iter->data && iter->data != win->welcome_container) {
                    gtk_container_remove(GTK_CONTAINER(win->right_panel), GTK_WIDGET(iter->data));
                }
            }
            g_list_free(children);
        }
        
        // 添加欢迎界面
        gtk_box_pack_start(GTK_BOX(win->right_panel), win->welcome_container, TRUE, TRUE, 0);
    } else {
        if (children) {
            g_list_free(children);
        }
    }
    
    // 显示欢迎界面
    gtk_widget_show_all(win->welcome_container);
    
    // 更新状态
    main_window_update_status(win, "欢迎界面");
}

/**
 * 切换到聊天界面
 */
static void switch_to_chat_interface(MainWindow* win, const gchar* friend_name) {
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
    
    if (!win->right_panel || !win->chat_container) {
        return;
    }
    
    // 检查chat_container是否已经是right_panel的子组件
    GList* children = gtk_container_get_children(GTK_CONTAINER(win->right_panel));
    
    // 如果chat_container已经在right_panel中，不需要做任何事
    gboolean chat_already_in_right_panel = FALSE;
    for (GList* iter = children; iter != NULL; iter = iter->next) {
        if (iter->data == win->chat_container) {
            chat_already_in_right_panel = TRUE;
            break;
        }
    }
    
    if (!chat_already_in_right_panel) {
        // 移除当前显示的内容
        if (children) {
            for (GList* iter = children; iter != NULL; iter = iter->next) {
                if (iter->data && iter->data != win->chat_container) {
                    gtk_container_remove(GTK_CONTAINER(win->right_panel), GTK_WIDGET(iter->data));
                }
            }
            g_list_free(children);
        }
        
        // 添加聊天界面
        gtk_box_pack_start(GTK_BOX(win->right_panel), win->chat_container, TRUE, TRUE, 0);
    } else {
        if (children) {
            g_list_free(children);
        }
    }
    
    // 显示聊天界面
    gtk_widget_show_all(win->chat_container);
    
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
}

/**
 * 创建状态栏（重新设计为水平布局，左侧状态提示，右侧网络状态）
 */
static void create_status_bar(MainWindow* win) {
    // 创建水平布局容器
    win->status_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 0);
    gtk_container_set_border_width(GTK_CONTAINER(win->status_box), 5);
    
    // 设置背景颜色（浅灰色）
    GdkRGBA bg_color;
    gdk_rgba_parse(&bg_color, "#f0f0f0");
    gtk_widget_override_background_color(win->status_box, GTK_STATE_FLAG_NORMAL, &bg_color);
    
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
    
    // 设置断开状态的颜色（红色）
    GdkRGBA red_color;
    gdk_rgba_parse(&red_color, "#ff0000");
    gtk_widget_override_color(win->network_status_label, GTK_STATE_FLAG_NORMAL, &red_color);
    
    gtk_box_pack_start(GTK_BOX(win->network_status_box), win->network_status_label, FALSE, FALSE, 0);
    
    // 添加到状态框的右侧
    gtk_box_pack_end(GTK_BOX(win->status_box), win->network_status_box, FALSE, FALSE, 0);
}

/**
 * 销毁主窗口
 */
void main_window_destroy(MainWindow* win) {
    if (win) {
        if (win->current_status) {
            g_free(win->current_status);
        }
        if (win->current_chat_friend) {
            g_free(win->current_chat_friend);
        }
        free(win);
    }
}

/**
 * 显示主窗口
 */
void main_window_show(MainWindow* win) {
    if (win && win->window) {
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
            
            // 设置连接状态的颜色（绿色）
            GdkRGBA green_color;
            gdk_rgba_parse(&green_color, "#00aa00");
            gtk_widget_override_color(win->network_status_label, GTK_STATE_FLAG_NORMAL, &green_color);
        } else {
            gtk_label_set_text(GTK_LABEL(win->network_status_label), "断开");
            
            // 设置断开状态的颜色（红色）
            GdkRGBA red_color;
            gdk_rgba_parse(&red_color, "#ff0000");
            gtk_widget_override_color(win->network_status_label, GTK_STATE_FLAG_NORMAL, &red_color);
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
    printf("主窗口关闭。\n");
    main_window_destroy(win);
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
        "基于 libtoxcore 和 GTK 3 的即时通讯客户端。\n"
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
 * 回调函数：发送消息按钮点击
 */
static void on_send_message_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    
    // 获取输入框文本
    const gchar* message_text = gtk_entry_get_text(GTK_ENTRY(win->chat_input_entry));
    
    // 检查消息是否为空
    if (!message_text || g_strcmp0(message_text, "") == 0) {
        main_window_update_status(win, "消息不能为空");
        return;
    }
    
    printf("发送消息: %s\n", message_text);
    
    // 获取聊天历史缓冲区
    GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(win->chat_history_view));
    
    // 获取当前时间
    GDateTime* now = g_date_time_new_now_local();
    gchar* time_str = g_date_time_format(now, "%Y-%m-%d %H:%M:%S");
    g_date_time_unref(now);
    
    // 在聊天历史中添加消息
    GtkTextIter iter;
    gtk_text_buffer_get_end_iter(buffer, &iter);
    
    // 添加时间戳和消息
    gchar* formatted_message = g_strdup_printf("%s 我: %s\n", time_str, message_text);
    gtk_text_buffer_insert(buffer, &iter, formatted_message, -1);
    
    // 清理
    g_free(time_str);
    g_free(formatted_message);
    
    // 清空输入框
    gtk_entry_set_text(GTK_ENTRY(win->chat_input_entry), "");
    
    // 滚动到聊天历史底部
    gtk_text_buffer_get_end_iter(buffer, &iter);
    gtk_text_view_scroll_to_iter(GTK_TEXT_VIEW(win->chat_history_view), &iter, 0.0, FALSE, 0.0, 0.0);
    
    // 更新状态
    main_window_update_status(win, "消息已添加到聊天历史");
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
            printf("尝试删除好友: %s\n", friend_name);
            
            // 创建确认对话框
            GtkWidget* dialog = gtk_message_dialog_new(
                GTK_WINDOW(win->window),
                GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
                GTK_MESSAGE_QUESTION,
                GTK_BUTTONS_YES_NO,
                "确认删除好友 '%s'?\n\n此操作不可撤销。",
                friend_name
            );
            
            gtk_window_set_title(GTK_WINDOW(dialog), "确认删除好友");
            
            // 运行对话框
            gint response = gtk_dialog_run(GTK_DIALOG(dialog));
            
            if (response == GTK_RESPONSE_YES) {
                printf("确认删除好友: %s\n", friend_name);
                main_window_update_status(win, "好友删除功能尚未实现");
                // 这里可以添加实际的删除逻辑
            } else {
                printf("取消删除好友: %s\n", friend_name);
            }
            
            gtk_widget_destroy(dialog);
            g_free(friend_name);
        }
    }
}

/**
 * 回调函数：添加好友按钮点击
 */
static void on_add_friend_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("添加好友按钮点击。\n");
    
    // 显示添加好友对话框
    GtkWidget* dialog = gtk_message_dialog_new(
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "添加好友功能\n\n"
        "请输入好友的Tox ID或扫描二维码。\n\n"
        "此功能正在开发中。"
    );
    
    gtk_window_set_title(GTK_WINDOW(dialog), "添加好友");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    
    main_window_update_status(win, "添加好友功能正在开发中");
}

/**
 * 回调函数：添加群组按钮点击
 */
static void on_add_group_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("添加群组按钮点击。\n");
    
    // 显示添加群组对话框
    GtkWidget* dialog = gtk_message_dialog_new(
        GTK_WINDOW(win->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "添加群组功能\n\n"
        "可以创建新群组或加入现有群组。\n\n"
        "此功能正在开发中。"
    );
    
    gtk_window_set_title(GTK_WINDOW(dialog), "添加群组");
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
    
    main_window_update_status(win, "添加群组功能正在开发中");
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
            main_window_update_status(win, "群聊功能正在开发中");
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
    
    // 转到对应聊天菜单项
    win->goto_chat_menu_item = gtk_menu_item_new_with_label("转到对应聊天");
    g_signal_connect(win->goto_chat_menu_item, "activate", 
                    G_CALLBACK(on_goto_chat_clicked), win);
    gtk_menu_shell_append(GTK_MENU_SHELL(win->message_context_menu), win->goto_chat_menu_item);
    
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