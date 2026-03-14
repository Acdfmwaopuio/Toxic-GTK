# Toxic-GTK (C Edition)

基于 libtoxcore 和 GTK 的纯 C 语言图形化即时通讯客户端。

## 项目概述

Toxic-GTK (C Edition) 是一个使用纯 C 语言开发的图形化 Tox 客户端，直接基于 toxic 和 GTK 3。项目目标是创建一个高性能、轻量级且功能完整的图形化 Tox 客户端，同时保持与现有 Toxic 配置和数据的兼容性。

### 核心特性
- **纯 C 实现**：无解释器开销，高性能低内存占用
- **原生 GTK 界面**：原生的 GTK 3 图形界面，最佳的系统集成
- **不重复造轮子**：利用 Toxic 中间层使用 Tox 协议
- **模块化架构**：清晰分离的核心、GUI 和业务逻辑
- **跨平台**：支持 Linux，可扩展至其他 GTK 支持的系统

### 技术栈
- **语言**：C11 标准
- **图形界面**：GTK 3 
- **通信协议**：tox
- **构建系统**：CMake + Make
- **依赖管理**：pkg-config

## 快速开始

### 系统要求
- C 编译器 (GCC 或 Clang)
- GTK 3 开发库 (>= 3.24)
- libtoxcore 开发库 (>= 0.2.0)
- CMake (>= 3.10)
- pkg-config

### 安装依赖
```bash
# Debian/Ubuntu
sudo apt-get install build-essential cmake pkg-config \
                     libgtk-3-dev libtoxcore-dev

# Fedora
sudo dnf install gcc cmake pkgconfig gtk3-devel libtoxcore-devel
```

### 构建和安装
```bash
cd /home/user/srcs/toxic-gtk
mkdir build && cd build
cmake ..
make
sudo make install
```

### 运行
```bash
toxic-gtk
```

## 项目结构
```
toxic-gtk/
├── src/                    # 源代码
│   ├── core/              # 核心业务逻辑
│   ├── gui/               # GTK 界面代码
│   └── tox/               # Tox 协议封装
├── include/               # 头文件
├── docs/                  # 文档
│   ├── requirements/      # 需求文档
│   ├── architecture/      # 架构设计
│   ├── api/              # API 文档
│   └── guides/           # 开发指南
├── resources/             # 资源文件
│   ├── icons/            # 图标资源
│   └── themes/           # GTK CSS 主题
├── scripts/              # 构建和工具脚本
├── tests/                # 测试代码
├── cmake/                # CMake 模块
└── CMakeLists.txt        # CMake 主配置文件
```

## 开发状态

### 当前版本：0.2.0 (界面框架完成)

#### 已完成
- [x] 项目规划和架构设计
- [x] 构建系统框架
- [x] 基础目录结构
- [x] Toxic UI 状态机演示程序
- [x] GTK 主窗口框架（基础空程序）
- [x] **界面切换系统**：欢迎界面、聊天界面、群聊界面
- [x] **界面显示修复**：解决段错误和界面重叠问题
- [x] **GTK弃用警告修复**：使用CSS替代弃用API
- [x] **菜单栏移除**：功能移到工具栏，界面更简洁
- [x] **群聊界面添加**：完整的群聊界面框架
- [x] **双击事件支持**：群组和消息列表双击转到对应聊天
- [x] **右键菜单系统**：好友、群组、消息列表右键菜单
- [x] **界面布局优化**：工具栏简化、状态栏重新设计

#### 进行中
- [ ] CMake 构建配置优化
- [ ] libtoxcore 基本集成

#### 计划中
- [ ] 实际Tox网络功能集成
- [ ] 聊天历史持久化存储
- [ ] 文件传输支持
- [ ] 音视频通话支持

## 设计理念

### 1. 纯 C 架构
- 避免 Python 等解释器的性能开销
- 更小的内存占用
- 更好的系统集成
- 更直接的硬件访问

### 2. 模块化设计
- **核心层**：业务逻辑，独立于 GUI
- **GUI 层**：纯界面代码，不包含业务逻辑
- **Tox 层**：libtoxcore 的封装和适配

## 构建说明

### 调试构建
```bash
mkdir build-debug && cd build-debug
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

### 发布构建
```bash
mkdir build-release && cd build-release
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

### 安装到系统
```bash
cd build-release
sudo make install
# 默认安装到 /usr/local/bin
```

## 贡献指南

1. Fork 项目仓库
2. 创建特性分支 (`git checkout -b feature/amazing-feature`)
3. 提交更改 (`git commit -m 'Add some amazing feature'`)
4. 推送到分支 (`git push origin feature/amazing-feature`)
5. 创建 Pull Request

### 代码规范
- 遵循 C11 标准
- 使用 4 空格缩进
- 函数和变量使用 snake_case
- 类型和常量使用 PascalCase
- 头文件使用 #pragma once 保护

## 许可证

本项目采用 GPLv3 许可证 - 详见 [LICENSE](LICENSE) 文件。

## 致谢

- [Tox](https://tox.chat) - 点对点即时通信协议
- [libtoxcore](https://github.com/TokTok/c-toxcore) - Tox 协议 C 实现
- [GTK](https://www.gtk.org) - 跨平台图形工具包
- [Toxic](https://github.com/JFreegman/toxic) - 灵感来源和兼容性参考

## 联系方式

- 项目主页：`/home/user/srcs/toxic-gtk`
- 问题跟踪：GitHub Issues (如果项目迁移到 GitHub)
- 讨论：项目文档和设计文档

## 状态机演示程序

项目包含一个独立的Toxic UI状态机演示程序，用于可视化展示Toxic用户界面的状态机结构：

### 位置
- 源代码：`src/gui/` 目录
- 文档：`src/gui/README.md`

### 快速运行
```bash
# 构建演示程序
chmod +x build-demo.sh
./build-demo.sh

# 运行程序
cd build-demo
./toxic-state-machine-demo
```

### 程序功能
- 可视化展示Toxic UI的7个状态层次
- 模拟状态转移逻辑
- 基于《Toxic UI状态机分析.md》文档
- 提供交互式按钮触发状态转移

这个演示程序是Toxic-GTK项目的第一个落实代码，为后续开发提供了状态机框架参考。

## 主程序

项目现在包含一个基本的GTK主程序框架，这是用户打开Toxic-GTK时首先看到的界面：

### 位置
- 源代码：`src/main.c`, `src/gui/main_window.c`
- 头文件：`include/gui/main_window.h`, `include/core/app_state.h`
- 构建脚本：`build-main-app.sh`

### 快速运行
```bash
# 构建主程序
chmod +x build-main-app.sh
./build-main-app.sh

# 运行程序
cd build-main
./toxic-gtk
```

### 界面功能
- **菜单栏**：文件、编辑、视图、好友、帮助菜单
- **工具栏**：添加好友、开始聊天、音频通话、视频通话、设置按钮
- **好友列表**：左侧面板，显示好友状态（示例数据）
- **欢迎界面**：右侧面板，显示应用程序介绍和功能说明
- **状态栏**：底部状态栏，显示连接状态和好友数量

### 技术特点
- 纯C语言实现，使用GTK 3界面库
- 模块化设计，分离核心逻辑和界面代码
- 响应式布局，支持窗口调整大小
- 完整的回调函数框架，为后续功能实现提供基础

### 注意事项
- 当前是空程序框架，按钮点击只有控制台输出
- 尚未集成libtoxcore，没有实际的Tox网络功能
- 界面使用系统图标主题，需要GTK3运行时环境

这个主程序是Toxic-GTK项目的核心界面框架，为后续的功能开发提供了完整的UI基础。

## 2026-03-14 界面框架更新

### 本次编程涉及的核心改进

#### 1. 界面切换系统（已稳定）
- **架构**：使用显示/隐藏方案，避免段错误
- **容器管理**：三个界面容器（欢迎、聊天、群聊）都在`right_panel`中
- **显示控制**：使用`gtk_widget_set_no_show_all`确保隐藏容器不占据空间
- **状态管理**：UI状态枚举（`UI_STATE_WELCOME`、`UI_STATE_CHAT`、`UI_STATE_GROUP_CHAT`）

#### 2. 用户交互增强
- **双击事件**：
  - 群组列表双击 → 进入群聊界面
  - 消息列表双击 → 转到对应聊天（自动判断好友/群组）
- **右键菜单系统**：
  - 好友列表：开始聊天、删除好友（二级确认）
  - 群组列表：进入群聊、离开群聊（二级确认）
  - 消息列表：转到对应聊天、删除本信息（二级确认）

#### 3. 界面布局优化
- **工具栏简化**：移除不需要的按钮，只保留Home和设置按钮
- **聊天界面布局**：
  - 标题栏：左侧显示"与[好友名]的聊天"
  - 右侧：音频通话和视频通话按钮
- **状态栏重新设计**：
  - 左侧：状态提示
  - 右侧：网络状态显示框（集成到状态栏中）

#### 4. 技术改进
- **GTK弃用警告修复**：使用`GtkCssProvider`替代`gtk_widget_override_color`
- **菜单栏移除**：将"关于"和"退出"功能移到工具栏
- **群聊界面**：完整的群聊界面框架，与好友聊天界面保持一致

### 关键代码文件
- `src/gui/main_window.c` - 主界面实现（所有界面逻辑）
- `include/gui/main_window.h` - 界面头文件
- `src/main.c` - 程序入口点

### 构建和测试
```bash
# 构建
cd /home/user/srcs/toxic-gtk/build-main
make clean && make

# 运行
./toxic-gtk

# 测试界面切换
# 1. 启动程序：显示欢迎界面
# 2. 双击好友列表：进入聊天界面
# 3. 点击Home按钮：返回欢迎界面
# 4. 双击群组列表：进入群聊界面
```

### 已知问题已解决
1. ✅ **段错误**：从聊天界面按Home键返回欢迎界面时发生段错误
2. ✅ **空白界面**：成功返回欢迎界面时显示空白
3. ✅ **界面重叠**：启动时三个界面同时显示
4. ✅ **GTK弃用警告**：`gtk_widget_override_color`已被弃用

## AI Agent 快速上手指南

### 项目上下文
- **当前状态**：界面框架已完成，等待实际Tox功能集成
- **代码位置**：`/home/user/srcs/toxic-gtk/`
- **构建目录**：`/home/user/srcs/toxic-gtk/build-main/`
- **主要文件**：`src/gui/main_window.c`（所有界面逻辑）

### 开发工作流
```bash
# 1. 进入项目目录
cd /home/user/srcs/toxic-gtk

# 2. 查看git状态
git status

# 3. 构建项目
cd build-main && make clean && make

# 4. 测试程序
./toxic-gtk

# 5. 提交更改
git add <文件>
git commit -m "描述性提交信息"
```

### 代码架构要点
1. **界面容器管理**：
   - 三个容器：`welcome_container`、`chat_container`、`group_chat_container`
   - 都在`right_panel`中，使用显示/隐藏控制
   - 使用`gtk_widget_set_no_show_all`避免隐藏容器占据空间

2. **界面切换函数**：
   - `switch_to_welcome_interface()` - 切换到欢迎界面
   - `switch_to_chat_interface()` - 切换到好友聊天界面
   - `switch_to_group_chat_interface()` - 切换到群聊界面

3. **事件回调函数**：
   - 双击事件：`on_group_double_clicked`、`on_message_double_clicked`
   - 右键菜单：`on_friend_button_press`、`on_group_button_press`、`on_message_button_press`
   - 按钮点击：`on_home_clicked`、`on_send_message_clicked`等

### 常见任务
1. **添加新界面**：
   - 在`create_right_panel`中添加容器
   - 创建对应的`create_xxx_interface`函数
   - 添加`switch_to_xxx_interface`函数
   - 更新UI状态枚举

2. **添加新事件**：
   - 在适当位置连接信号
   - 实现回调函数
   - 更新状态或界面

3. **调试问题**：
   - 查看控制台输出（程序有大量DEBUG输出）
   - 检查容器指针是否为NULL
   - 验证界面切换逻辑

## 环境配置要求

### 开发环境（最小要求）
```bash
# 基础开发工具
sudo apt-get install build-essential cmake pkg-config git

# GTK 3 开发库
sudo apt-get install libgtk-3-dev

# 可选：调试工具
sudo apt-get install gdb valgrind
```

### 运行时环境
```bash
# GTK 3 运行时
sudo apt-get install libgtk-3-0

# 字体和图标主题
sudo apt-get install fonts-dejavu gnome-icon-theme
```

### 跨设备开发配置
1. **环境变量**（添加到`~/.bashrc`或`~/.zshrc`）：
   ```bash
   export TOXIC_GTK_PATH="/path/to/your/toxic-gtk"
   export PATH="$TOXIC_GTK_PATH/build-main:$PATH"
   ```

2. **编辑器配置**（VSCode示例）：
   ```json
   {
     "C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",
     "files.associations": {
       "*.h": "c",
       "*.c": "c"
     }
   }
   ```

3. **构建脚本**（`build.sh`）：
   ```bash
   #!/bin/bash
   cd "$(dirname "$0")"
   mkdir -p build-main
   cd build-main
   cmake ..
   make -j$(nproc)
   ```

## 局域网Git同步代码方法

### 方法一：使用Git内置SSH服务器

#### 1. 在开发机上设置Git仓库
```bash
# 进入项目目录
cd /home/user/srcs/toxic-gtk

# 添加远程仓库（其他设备）
git remote add laptop git@laptop-ip:/path/to/toxic-gtk.git

# 推送代码
git push laptop master
```

#### 2. 在其他设备上克隆
```bash
# 克隆仓库
git clone user@desktop-ip:/home/user/srcs/toxic-gtk.git

# 添加远程仓库
git remote add desktop git@desktop-ip:/home/user/srcs/toxic-gtk.git

# 拉取更新
git pull desktop master
```

### 方法二：使用Git守护进程（简单）

#### 1. 在开发机上启动Git守护进程
```bash
# 进入项目目录
cd /home/user/srcs/toxic-gtk

# 启动Git守护进程（允许匿名只读访问）
git daemon --reuseaddr --base-path=/home/user/srcs --export-all

# 或使用特定端口
git daemon --reuseaddr --base-path=/home/user/srcs --export-all --port=9418
```

#### 2. 在其他设备上克隆
```bash
# 克隆仓库
git clone git://desktop-ip/toxic-gtk

# 或使用特定端口
git clone git://desktop-ip:9418/toxic-gtk
```

### 方法三：使用SSH和Git钩子自动同步

#### 1. 设置SSH免密登录
```bash
# 在设备A上生成SSH密钥
ssh-keygen -t ed25519

# 将公钥复制到设备B
ssh-copy-id user@device-b-ip
```

#### 2. 创建自动同步脚本（`sync-to-device-b.sh`）
```bash
#!/bin/bash
# 同步到设备B
cd /home/user/srcs/toxic-gtk
git push device-b master

# 在设备B上执行构建
ssh user@device-b-ip "cd /path/to/toxic-gtk && git pull && cd build-main && make"
```

#### 3. 设置Git钩子自动同步
```bash
# 在.git/hooks/post-commit中添加
#!/bin/bash
# 提交后自动同步到其他设备
/path/to/sync-to-device-b.sh
```

### 方法四：使用Syncthing（推荐用于多设备实时同步）

#### 1. 安装Syncthing
```bash
# Debian/Ubuntu
sudo apt-get install syncthing

# 启动Syncthing
syncthing
```

#### 2. 配置同步文件夹
1. 访问Web界面：`http://localhost:8384`
2. 添加文件夹：`/home/user/srcs/toxic-gtk`
3. 添加设备：输入其他设备的设备ID
4. 共享文件夹给其他设备

#### 3. 注意事项
- 确保`.git`目录被同步
- 避免同时编辑同一文件
- 定期运行`git status`检查冲突

### 最佳实践建议

1. **分支策略**：
   ```bash
   # 每台设备使用独立分支
   git checkout -b device-a-work
   
   # 定期合并到主分支
   git checkout master
   git merge device-a-work
   ```

2. **冲突解决**：
   ```bash
   # 拉取更新时处理冲突
   git pull origin master
   # 如果有冲突，手动解决后提交
   git add .
   git commit -m "解决合并冲突"
   ```

3. **备份策略**：
   ```bash
   # 定期推送到远程仓库（如GitHub）
   git remote add github https://github.com/yourname/toxic-gtk.git
   git push github master
   ```

## 相关项目

- [Toxic](https://github.com/JFreegman/toxic) - 命令行 Tox 客户端
- [qTox](https://github.com/qTox/qTox) - C++/Qt Tox 客户端
- [uTox](https://github.com/uTox/uTox) - 轻量级 C Tox 客户端