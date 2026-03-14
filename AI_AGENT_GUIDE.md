# Toxic-GTK AI Agent 快速上手指南

本文档为AI Agent（如OpenClaw、GitHub Copilot、Cursor等）提供在Toxic-GTK项目上快速上手的指南。

## 目录
1. [项目概述](#项目概述)
2. [代码架构](#代码架构)
3. [开发工作流](#开发工作流)
4. [常见任务](#常见任务)
5. [调试技巧](#调试技巧)
6. [最佳实践](#最佳实践)
7. [API参考](#api参考)

## 项目概述

### 基本信息
- **项目名称**：Toxic-GTK (C Edition)
- **项目类型**：基于libtoxcore和GTK的即时通讯客户端
- **当前版本**：0.2.0 (界面框架完成)
- **开发状态**：界面框架稳定，等待实际Tox功能集成
- **代码位置**：`/home/user/srcs/toxic-gtk/`

### 技术栈
- **语言**：C11
- **GUI框架**：GTK 3.24+
- **构建系统**：CMake + Make
- **版本控制**：Git

### 当前进展
- ✅ 完整的GTK界面框架
- ✅ 界面切换系统（欢迎、聊天、群聊）
- ✅ 双击事件和右键菜单支持
- ✅ GTK弃用警告修复
- ⏳ 等待实际Tox网络功能集成

## 代码架构

### 核心文件结构
```
toxic-gtk/
├── src/
│   ├── main.c                 # 程序入口点
│   ├── core/
│   │   └── app_state.c        # 应用程序状态管理
│   └── gui/
│       └── main_window.c      # 主窗口界面（所有界面逻辑）
├── include/
│   ├── toxic-gtk.h           # 主头文件
│   ├── core/
│   │   └── app_state.h       # 状态管理头文件
│   └── gui/
│       └── main_window.h     # 界面头文件
└── build-main/               # 构建目录
```

### 关键数据结构

#### MainWindow结构体（`main_window.h`）
```c
typedef struct {
    // 主窗口和布局
    GtkWidget* window;
    GtkWidget* main_box;
    GtkWidget* content_paned;
    
    // 左侧面板
    GtkWidget* left_panel;
    GtkWidget* friend_list_view;
    GtkWidget* group_list_view;
    GtkWidget* message_list_view;
    
    // 右侧面板和界面容器
    GtkWidget* right_panel;
    GtkWidget* welcome_container;     // 欢迎界面
    GtkWidget* chat_container;        // 好友聊天界面
    GtkWidget* group_chat_container;  // 群聊界面
    
    // UI状态
    UIState current_ui_state;
    gchar* current_status;
    gchar* current_chat_friend;
    
    // 其他组件...
} MainWindow;
```

#### UI状态枚举
```c
typedef enum {
    UI_STATE_WELCOME,     // 欢迎界面
    UI_STATE_CHAT,        // 好友聊天界面
    UI_STATE_MANAGE,      // 管理界面（暂未使用）
    UI_STATE_GROUP_CHAT   // 群聊界面
} UIState;
```

### 界面切换架构

#### 容器管理策略
1. **三个容器都在`right_panel`中**
2. **使用显示/隐藏控制**：避免反复添加/移除容器
3. **`gtk_widget_set_no_show_all`**：确保隐藏容器不占据布局空间

#### 界面切换函数
```c
// 切换到欢迎界面
static void switch_to_welcome_interface(MainWindow* win);

// 切换到聊天界面（指定好友）
static void switch_to_chat_interface(MainWindow* win, const gchar* friend_name);

// 切换到群聊界面（指定群组）
static void switch_to_group_chat_interface(MainWindow* win, const gchar* group_name);
```

## 开发工作流

### 1. 环境准备
```bash
# 进入项目目录
cd /home/user/srcs/toxic-gtk

# 检查Git状态
git status

# 查看最近提交
git log --oneline -5
```

### 2. 构建和测试
```bash
# 构建项目
cd build-main
make clean && make

# 运行程序
./toxic-gtk

# 查看调试输出（程序有大量DEBUG输出）
./toxic-gtk 2>&1 | grep DEBUG
```

### 3. 代码编辑
主要编辑文件：`src/gui/main_window.c`
- 第1-100行：函数声明和全局变量
- 第100-400行：界面创建函数
- 第400-800行：界面切换函数
- 第800-1200行：事件回调函数
- 第1200行以后：工具函数和辅助函数

### 4. 提交更改
```bash
# 查看更改
git diff src/gui/main_window.c

# 添加更改
git add src/gui/main_window.c

# 提交（使用描述性信息）
git commit -m "修复: 解决界面切换时的段错误问题

- 修改switch_to_welcome_interface函数，添加NULL指针检查
- 优化容器显示逻辑，使用gtk_widget_set_no_show_all
- 添加调试输出，便于问题追踪"

# 查看提交历史
git log --oneline -3
```

## 常见任务

### 任务1：添加新界面

#### 步骤
1. **添加UI状态枚举**
   ```c
   // 在UIState枚举中添加
   UI_STATE_NEW_INTERFACE
   ```

2. **添加容器变量**
   ```c
   // 在MainWindow结构体中添加
   GtkWidget* new_interface_container;
   ```

3. **创建界面函数**
   ```c
   static void create_new_interface(MainWindow* win) {
       win->new_interface_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
       // 添加界面组件...
   }
   ```

4. **在create_right_panel中添加容器**
   ```c
   create_new_interface(win);
   gtk_box_pack_start(GTK_BOX(win->right_panel), win->new_interface_container, TRUE, TRUE, 0);
   gtk_widget_set_no_show_all(win->new_interface_container, TRUE);
   gtk_widget_hide(win->new_interface_container);
   ```

5. **添加切换函数**
   ```c
   static void switch_to_new_interface(MainWindow* win, const gchar* param) {
       win->current_ui_state = UI_STATE_NEW_INTERFACE;
       
       // 显示新界面，隐藏其他界面
       gtk_widget_set_no_show_all(win->new_interface_container, FALSE);
       gtk_widget_show_all(win->new_interface_container);
       
       gtk_widget_set_no_show_all(win->welcome_container, TRUE);
       gtk_widget_hide(win->welcome_container);
       // ...隐藏其他容器
   }
   ```

### 任务2：添加新事件处理

#### 示例：添加按钮点击事件
```c
// 1. 在创建按钮时连接信号
button = gtk_button_new_with_label("新功能");
g_signal_connect(button, "clicked", G_CALLBACK(on_new_feature_clicked), win);

// 2. 实现回调函数
static void on_new_feature_clicked(GtkWidget* widget, gpointer data) {
    MainWindow* win = (MainWindow*)data;
    printf("新功能按钮点击\n");
    main_window_update_status(win, "新功能正在开发中");
    
    // 实际功能实现...
}

// 3. 添加函数声明（在文件顶部）
static void on_new_feature_clicked(GtkWidget* widget, gpointer data);
```

### 任务3：修复编译错误

#### 常见错误1：未定义的函数引用
```c
// 错误：undefined reference to `create_new_interface`
// 解决：确保函数已定义且声明正确

// 正确示例：
// 在文件顶部声明
static void create_new_interface(MainWindow* win);

// 在文件中定义
static void create_new_interface(MainWindow* win) {
    // 实现...
}
```

#### 常见错误2：GTK弃用警告
```c
// 错误：'gtk_widget_override_color' is deprecated
// 解决：使用CSS替代

// 旧代码（已弃用）：
gtk_widget_override_color(label, GTK_STATE_FLAG_NORMAL, &color);

// 新代码（使用CSS）：
GtkCssProvider* css_provider = gtk_css_provider_new();
const gchar* css_data = "label { color: #ff0000; }";
gtk_css_provider_load_from_data(css_provider, css_data, -1, NULL);
gtk_style_context_add_provider(gtk_widget_get_style_context(label),
                              GTK_STYLE_PROVIDER(css_provider),
                              GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
g_object_unref(css_provider);
```

### 任务4：调试界面问题

#### 添加调试输出
```c
// 在关键函数中添加调试输出
static void switch_to_welcome_interface(MainWindow* win) {
    if (!win) {
        printf("ERROR: switch_to_welcome_interface: win指针为NULL\n");
        return;
    }
    
    printf("DEBUG: 切换到欢迎界面\n");
    printf("DEBUG: 当前UI状态: %d\n", win->current_ui_state);
    printf("DEBUG: 容器指针: welcome=%p, chat=%p, group_chat=%p\n",
           (void*)win->welcome_container,
           (void*)win->chat_container,
           (void*)win->group_chat_container);
    
    // 函数逻辑...
}
```

#### 检查容器状态
```c
// 检查容器是否已创建和显示
if (!win->welcome_container) {
    printf("ERROR: welcome_container为NULL，可能未正确创建\n");
    return;
}

if (!gtk_widget_get_visible(win->welcome_container)) {
    printf("DEBUG: welcome_container当前不可见\n");
}
```

## 调试技巧

### 1. 使用GDB调试
```bash
# 构建调试版本
cd build-main
cmake -DCMAKE_BUILD_TYPE=Debug ..
make clean && make

# 启动GDB
gdb ./toxic-gtk

# 常用命令
(gdb) break main                      # 在main函数设置断点
(gdb) break switch_to_welcome_interface  # 在特定函数设置断点
(gdb) run                             # 运行程序
(gdb) backtrace                       # 查看调用栈
(gdb) print win->current_ui_state     # 打印变量值
(gdb) continue                        # 继续执行
(gdb) quit                            # 退出GDB
```

### 2. 添加断言检查
```c
#include <assert.h>

// 在关键位置添加断言
static void switch_to_welcome_interface(MainWindow* win) {
    assert(win != NULL);
    assert(win->welcome_container != NULL);
    assert(win->right_panel != NULL);
    
    // 函数逻辑...
}
```

### 3. 内存检查
```bash
# 使用Valgrind检查内存泄漏
cd build-main
valgrind --leak-check=full --show-leak-kinds=all ./toxic-gtk

# 检查内存错误
valgrind --tool=memcheck ./toxic-gtk
```

### 4. 日志系统
```c
// 简单的日志宏
#define LOG_LEVEL_DEBUG 0
#define LOG_LEVEL_INFO  1
#define LOG_LEVEL_WARN  2
#define LOG_LEVEL_ERROR 3

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_DEBUG
#endif

#define LOG(level, fmt, ...) \
    do { \
        if (level >= LOG_LEVEL) { \
            const char* level_str[] = {"DEBUG", "INFO", "WARN", "ERROR"}; \
            printf("[%s] %s:%d: " fmt "\n", \
                   level_str[level], __FILE__, __LINE__, ##__VA_ARGS__); \
        } \
    } while(0)

// 使用示例
LOG(LOG_LEVEL_DEBUG, "切换到欢迎界面");
LOG(LOG_LEVEL_ERROR, "容器指针为NULL: %p", (void*)win->welcome_container);
```

## 最佳实践

### 1. 代码组织
- **一个函数一个职责**：每个函数只做一件事
- **函数长度限制**：尽量不超过100行
- **注释规范**：函数头部注释说明功能、参数、返回值
- **错误处理**：检查指针是否为NULL，添加适当的错误处理

### 2. 内存管理
```c
// 分配内存时检查
gchar* buffer = g_malloc(size);
if (!buffer) {
    printf("ERROR: 内存分配失败，大小: %zu\n", size);
    return NULL;
}

// 释放内存时置NULL
if (win->current_status) {
    g_free(win->current_status);
    win->current_status = NULL;
}
```

### 3. GTK最佳实践
```c
// 使用类型安全的宏
MainWindow* win = MAIN_WINDOW(data);  // 而不是 (MainWindow*)data

// 连接信号时检查
if (button) {
    g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), win);
}

// 使用GTK内存管理
GtkWidget* widget = gtk_button_new_with_label("按钮");
g_object_ref_sink(widget);  // 增加引用计数
// ...使用widget
g_object_unref(widget);     // 减少引用计数
```

### 4. Git提交规范
```
类型: 简要描述

详细描述：
- 修改了哪些文件
- 解决了什么问题
- 可能的影响

相关issue: #123
```

类型包括：
- `feat`: 新功能
- `fix`: 修复bug
- `docs`: 文档更新
- `style`: 代码格式调整
- `refactor`: 代码重构
- `test`: 测试相关
- `chore`: 构建过程或辅助工具变动

## API参考

### 核心函数

#### 主窗口管理
```c
// 创建主窗口
MainWindow* main_window_create();

// 显示主窗口
void main_window_show(MainWindow* win);

// 销毁主窗口
void main_window_destroy(MainWindow* win);

// 更新状态栏
void main_window_update_status(MainWindow* win, const gchar* message);

// 设置连接状态
void main_window_set_connection_status(MainWindow* win, gboolean connected);

// 更新好友计数
void main_window_update_friend_count(MainWindow* win, gint count);
```

#### 界面创建函数
```c
// 创建菜单栏（已移除）
static void create_menu_bar(MainWindow* win);

// 创建工具栏
static void create_toolbar(MainWindow* win);

// 创建左侧面板
static void create_left_panel(MainWindow* win);

// 创建右侧面板
static void create_right_panel(MainWindow* win);

// 创建状态栏
static void create_status_bar(MainWindow* win);

// 创建欢迎界面
static void create_welcome_interface(MainWindow* win);

// 创建聊天界面
static void create_chat_interface(MainWindow* win);

// 创建群聊界面
static void create_group_chat_interface(MainWindow* win);
```

#### 界面切换函数
```c
// 切换到欢迎界面
static void switch_to_welcome_interface(MainWindow* win);

// 切换到聊天界面
static void switch_to_chat_interface(MainWindow* win, const gchar* friend_name);

// 切换到群聊界面
static void switch_to_group_chat_interface(MainWindow* win, const gchar* group_name);
```

### 事件回调函数

#### 按钮点击事件
```c
// Home按钮点击（返回欢迎界面）
static void on_home_clicked(GtkWidget* widget, gpointer data);

// 发送消息按钮点击
static void on_send_message_clicked(GtkWidget* widget, gpointer data);

// 关于按钮点击
static void on_about_clicked(GtkWidget* widget, gpointer data);

// 退出按钮点击
static void on_quit_clicked(GtkWidget* widget, gpointer data);

// 音频通话按钮点击
static void on_audio_call_clicked(GtkWidget* widget, gpointer data);

// 视频通话按钮点击
static void on_video_call_clicked(GtkWidget* widget, gpointer data);
```

#### 列表事件
```c
// 好友选择事件
static void on_friend_selected(GtkTreeView* tree_view, GtkTreePath* path, 
                              GtkTreeViewColumn* column, gpointer data);

// 好友列表右键点击
static gboolean on_friend_button_press(GtkWidget* widget, GdkEventButton* event, gpointer data);

// 群组列表双击
static void on_group_double_clicked(GtkTreeView* tree_view, GtkTreePath* path,
                                   GtkTreeViewColumn* column, gpointer data);

// 消息列表双击
static void on_message_double_clicked(GtkTreeView* tree_view, GtkTreePath* path,
                                     GtkTreeViewColumn* column, gpointer data);
```

#### 右键菜单事件
```c
// 从菜单开始聊天
static void on_start_chat_from_menu(GtkWidget* widget, gpointer data);

// 删除好友
static void on_delete_friend_clicked(Gtk