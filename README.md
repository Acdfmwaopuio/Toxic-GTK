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
│   ├── ai-agent-guide.md      # AI Agent开发指南
│   ├── environment.md         # 环境配置文档
│   ├── sync-guide.md          # 同步指南
│   ├── architecture/          # 架构设计文档
│   │   └── overview.md        # 架构概述
│   └── project-plan.md        # 项目规划文档
├── analysis/              # 技术分析文档
│   └── interface-switch-analysis.md  # 界面切换问题分析
├── scripts/               # 构建和工具脚本
│   ├── quick-start.sh         # 快速启动脚本
│   ├── build-demo.sh          # 构建演示程序脚本
│   └── build-main-app.sh      # 构建主程序脚本
├── resources/             # 资源文件
│   ├── icons/            # 图标资源
│   └── themes/           # GTK CSS 主题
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

## 文档

### 开发文档
- [AI Agent开发指南](docs/ai-agent-guide.md) - 为AI助手提供的项目上下文和开发指南
- [环境配置文档](docs/environment.md) - 开发环境和运行时环境配置要求
- [同步指南](docs/sync-guide.md) - 多设备开发时的代码同步方法
- [架构设计文档](docs/architecture/overview.md) - 项目架构设计和模块说明
- [项目规划文档](docs/project-plan.md) - 项目开发计划和里程碑

### 技术分析
- [界面切换问题分析](analysis/interface-switch-analysis.md) - 界面切换问题的详细分析和解决方案

### 构建脚本
- [快速启动脚本](scripts/quick-start.sh) - 快速构建和运行程序的脚本
- [构建演示程序脚本](scripts/build-demo.sh) - 构建状态机演示程序的脚本
- [构建主程序脚本](scripts/build-main-app.sh) - 构建主应用程序的脚本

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

## 相关项目

- [Toxic](https://github.com/JFreegman/toxic) - 命令行 Tox 客户端
- [qTox](https://github.com/qTox/qTox) - C++/Qt Tox 客户端
- [uTox](https://github.com/uTox/uTox) - 轻量级 C Tox 客户端