/**
 * Toxic-GTK 主窗口实现
 * 
 * 这个文件实现了Toxic-GTK应用程序的主窗口。
 */

#include "gui/main_window.h"
#include <stdio.h>
#include <stdlib.h>

// 回调函数声明
static void on_window_destroy(GtkWidget* widget, gpointer data);
static void on_add_friend_clicked(GtkWidget* widget, gpointer data);
static void on_start_chat_clicked(GtkWidget* widget, gpointer data);
static void on_audio_call_clicked(GtkWidget* widget, gpointer data);
static void on_video_call_clicked(GtkWidget* widget, gpointer data);
static void on_settings_clicked(GtkWidget* widget, gpointer data);
static void on_about_clicked(GtkWidget* widget, gpointer data);
static void on_quit_clicked(GtkWidget* widget, gpointer data);

// UI创建函数声明
static void create_menu_bar(MainWindow* win);
static void create_toolbar(MainWindow* win);
static void create_left_panel(MainWindow* win);
static void create_right_panel(MainWindow* win);
static void create_status_bar(MainWindow* win);

/**
 * 创建主窗口
 */
MainWindow* main_window_create(void) {
    MainWindow* win = malloc(sizeof(MainWindow));
    if (!win) {
        fprintf(stderr, "错误: 内存分配失败\n");
        return NULL;
    }
    
    // 初始化默认值
    win->current_status = g_strdup("就绪");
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
    
    // 创建状态栏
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
    
    // 添加好友按钮
    GtkToolItem* add_friend_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("list-add", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "添加好友"
    );
    win->add_friend_button = GTK_WIDGET(add_friend_item);
    g_signal_connect(win->add_friend_button, "clicked", G_CALLBACK(on_add_friend_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), add_friend_item, -1);
    
    // 开始聊天按钮
    GtkToolItem* start_chat_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("mail-send", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "开始聊天"
    );
    win->start_chat_button = GTK_WIDGET(start_chat_item);
    g_signal_connect(win->start_chat_button, "clicked", G_CALLBACK(on_start_chat_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), start_chat_item, -1);
    
    // 音频通话按钮
    GtkToolItem* audio_call_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("audio-headset", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "音频通话"
    );
    win->audio_call_button = GTK_WIDGET(audio_call_item);
    g_signal_connect(win->audio_call_button, "clicked", G_CALLBACK(on_audio_call_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), audio_call_item, -1);
    
    // 视频通话按钮
    GtkToolItem* video_call_item = gtk_tool_button_new(
        gtk_image_new_from_icon_name("camera-web", GTK_ICON_SIZE_LARGE_TOOLBAR),
        "视频通话"
    );
    win->video_call_button = GTK_WIDGET(video_call_item);
    g_signal_connect(win->video_call_button, "clicked", G_CALLBACK(on_video_call_clicked), win);
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), video_call_item, -1);
    
    // 分隔线
    GtkToolItem* separator = gtk_separator_tool_item_new();
    gtk_toolbar_insert(GTK_TOOLBAR(win->toolbar), separator, -1);
    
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
 * 创建左侧面板（好友列表）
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
}

/**
 * 创建右侧面板（聊天/欢迎区域）
 */
static void create_right_panel(MainWindow* win) {
    win->right_panel = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_container_set_border_width(GTK_CONTAINER(win->right_panel), 5);
    gtk_paned_add2(GTK_PANED(win->content_paned), win->right_panel);
    
    // 欢迎标签
    win->welcome_label = gtk_label_new(
        "欢迎使用 Toxic-GTK!\n\n"
        "这是一个基于 libtoxcore 和 GTK 3 的即时通讯客户端。\n\n"
        "功能包括:\n"
        "• 安全的端到端加密通信\n"
        "• 好友列表管理\n"
        "• 一对一文本聊天\n"
        "• 音频和视频通话\n"
        "• 文件传输\n\n"
        "要开始使用，请从左侧的好友列表中选择一个好友，\n"
        "或使用工具栏添加新的好友。"
    );
    gtk_label_set_justify(GTK_LABEL(win->welcome_label), GTK_JUSTIFY_CENTER);
    gtk_label_set_line_wrap(GTK_LABEL(win->welcome_label), TRUE);
    gtk_box_pack_start(GTK_BOX(win->right_panel), win->welcome_label, TRUE, TRUE, 0);
    
    // 设置标签样式
    PangoAttrList* attrs = pango_attr_list_new();
    pango_attr_list_insert(attrs, pango_attr_scale_new(1.2));
    pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
    gtk_label_set_attributes(GTK_LABEL(win->welcome_label), attrs);
}

/**
 * 创建状态栏
 */
static void create_status_bar(MainWindow* win) {
    win->status_bar = gtk_statusbar_new();
    gtk_box_pack_start(GTK_BOX(win->main_box), win->status_bar, FALSE, FALSE, 0);
    
    // 设置初始状态
    main_window_update_status(win, win->current_status);
}

/**
 * 销毁主窗口
 */
void main_window_destroy(MainWindow* win) {
    if (win) {
        if (win->current_status) {
            g_free(win->current_status);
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
 * 更新状态栏
 */
void main_window_update_status(MainWindow* win, const gchar* message) {
    if (!win || !win->status_bar) return;
    
    if (win->current_status) {
        g_free(win->current_status);
    }
    win->current_status = g_strdup(message);
    
    gtk_statusbar_pop(GTK_STATUSBAR(win->status_bar), 0); // 清除旧消息
    gtk_statusbar_push(GTK_STATUSBAR(win->status_bar), 0, win->current_status);
}

/**
 * 设置连接状态
 */
void main_window_set_connection_status(MainWindow* win, gboolean connected) {
    if (!win) return;
    
    win->connected = connected;
    const gchar* status = connected ? "已连接到Tox网络" : "未连接到Tox网络";
    main_window_update_status(win, status);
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
 * 回调函数：添加好友按钮点击
 */
static void on_add_friend_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("添加好友按钮点击。\n");
    main_window_update_status(win, "添加好友功能尚未实现");
}

/**
 * 回调函数：开始聊天按钮点击
 */
static void on_start_chat_clicked(GtkWidget* widget, gpointer data) {
    (void)widget; // 未使用参数
    MainWindow* win = (MainWindow*)data;
    printf("开始聊天按钮点击。\n");
    main_window_update_status(win, "开始聊天功能尚未实现");
}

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