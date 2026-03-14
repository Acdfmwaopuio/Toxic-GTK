# Toxic-GTK (C Edition)

基于 libtoxcore 和 GTK 的纯 C 语言图形化即时通讯客户端。

## 项目概述

Toxic-GTK (C Edition) 是一个使用纯 C 语言开发的图形化 Tox 客户端，直接基于 toxic 和 GTK 3。项目目标是创建一个高性能、轻量级且功能完整的图形化 Tox 客户端，同时保持与现有 Toxic 配置和数据的兼容性。

### 核心特性
- **纯 C 实现**：无解释器开销，高性能低内存占用
- **原生 GTK 界面**：原生的 GTK 3 图形界面，最佳的系统集成
- **不重复造轮子**：利用 Toxic 中间层使用 Tox 协议
- **模块化架构**：清晰分离的核心、GUI 和业务逻辑
- **向后兼容**：兼容现有的 Toxic 配置和数据文件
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

### 当前版本：0.1.0 (初始开发)

#### 已完成
- [x] 项目规划和架构设计
- [x] 构建系统框架
- [x] 基础目录结构
- [x] Toxic UI 状态机演示程序
- [x] GTK 主窗口框架（基础空程序）

#### 进行中
- [ ] CMake 构建配置优化
- [ ] libtoxcore 基本集成

#### 计划中
- [ ] 好友列表管理界面
- [ ] 聊天消息功能
- [ ] 文件传输支持
- [ ] 音视频通话支持

#### 计划中
- [ ] 好友列表管理界面
- [ ] 聊天消息功能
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

## 相关项目

- [Toxic](https://github.com/JFreegman/toxic) - 命令行 Tox 客户端
- [qTox](https://github.com/qTox/qTox) - C++/Qt Tox 客户端
- [uTox](https://github.com/uTox/uTox) - 轻量级 C Tox 客户端