# Toxic UI 状态机演示程序

这是一个基于《Toxic UI状态机分析.md》文档的GTK图形化演示程序，展示了Toxic用户界面的状态机结构。

## 程序目的

- 可视化展示Toxic UI的状态机结构
- 演示状态转移逻辑
- 为Toxic-GTK项目提供一个状态机框架参考

## 基于的文档

本程序完全基于以下分析文档实现：
- `/toxic/analysis/Toxic UI状态机分析.md`

## 实现的状态机层次

程序实现了Toxic UI的6个状态层次：

1. **应用级状态**：初始化、运行、关闭中
2. **窗口类型**：好友列表、聊天窗口、会议窗口、群聊窗口、提示窗口
3. **窗口活动状态**：活动、非活动、最小化
4. **输入模式**：正常输入、命令模式、自动补全、粘贴模式
5. **连接状态**：无连接、TCP连接、UDP连接
6. **通话状态**：无通话、错误、结束、发送/接收音频/视频等
7. **文件传输状态**：无传输、收到请求、传输中、完成、错误

## 状态转移逻辑

程序实现了文档中描述的核心状态转移：

### 全局状态转移
- 启动初始化 → 主窗口状态（好友列表）
- 选择好友回车 → 聊天窗口状态
- 输入命令 (/) → 命令模式状态
- 发起通话 → 通话邀请状态 → 通话进行中
- 收到文件请求 → 文件传输状态 → 传输进行中 → 完成

### 窗口管理状态转移
- 窗口创建 → 窗口活动状态
- 用户切换窗口 → 窗口非活动状态 → 窗口活动状态
- 用户关闭窗口 → 窗口销毁状态

## 程序界面

程序界面包含以下部分：

### 1. 当前状态显示区
显示所有状态的当前值，包括：
- 应用状态
- 窗口类型
- 窗口活动状态
- 输入模式
- 连接状态
- 通话状态
- 文件传输状态

### 2. 状态转移操作区
提供按钮触发状态转移：
- **应用级**：启动应用、关闭应用
- **窗口切换**：切换不同窗口类型
- **输入模式**：进入命令模式、返回正常模式
- **通话操作**：发起通话、结束通话
- **文件传输**：收到文件请求、接受文件、完成传输

### 3. 说明区
提供程序使用说明和状态机背景信息。

## 编译和运行

### 依赖
- GTK+3.0 开发库
- CMake (>= 3.10)
- C编译器 (GCC/Clang)

### 快速构建
```bash
# 在toxic-gtk目录下
chmod +x build-demo.sh
./build-demo.sh
```

### 手动构建
```bash
mkdir build && cd build
cmake ../src/gui
make
./toxic-state-machine-demo
```

### 依赖安装命令

**Ubuntu/Debian:**
```bash
sudo apt-get install libgtk-3-dev cmake build-essential
```

**Fedora/RHEL:**
```bash
sudo dnf install gtk3-devel cmake gcc
```

**Arch Linux:**
```bash
sudo pacman -S gtk3 cmake gcc
```

## 程序架构

### 代码结构
```
src/gui/
├── main.c                      # 主程序入口
├── state_machine_window.h      # 状态机窗口头文件
├── state_machine_window.c      # 状态机窗口实现
├── states/
│   ├── state_definitions.h     # 状态枚举定义
│   ├── state_manager.h         # 状态管理器接口
│   └── state_manager.c         # 状态管理器实现
└── CMakeLists.txt              # 构建配置
```

### 状态管理器设计
状态管理器 (`StateManager`) 负责：
- 维护当前所有状态值
- 提供状态查询和设置接口
- 实现状态转移函数
- 支持状态改变回调

### GUI设计
状态机窗口 (`StateMachineWindow`) 负责：
- 创建GTK界面
- 显示当前状态
- 提供状态转移按钮
- 更新状态显示

## 与Toxic代码的关系

本演示程序的状态机设计基于对Toxic源代码的分析：

### 状态定义来源
- `Window_Type` 枚举 → `src/windows.c`
- `Tox_Connection` 枚举 → `tox.h`
- `TOXAV_FRIEND_CALL_STATE_*` 枚举 → `toxav.h`
- 输入模式状态 → `src/chat.c` 中的 `input_mode`

### 状态转移触发点
- 窗口切换 → `set_active_window_by_id()` in `windows.c`
- 输入模式切换 → `chat_onKey()` in `input.c`
- 连接状态转移 → `on_friend_connection_status()` in `windows.c`
- 通话状态转移 → `on_call_state()` in `audio_call.c`

## 开发目的

1. **验证状态机设计**：通过可视化验证状态机设计的合理性
2. **框架原型**：为Toxic-GTK项目提供一个状态机框架原型
3. **文档实现**：将分析文档转化为可运行的代码
4. **学习工具**：帮助理解Toxic的UI状态管理机制

## 扩展建议

未来可以在此基础上扩展：

1. **添加实际功能**：将状态机与实际的Tox网络连接集成
2. **改进UI**：实现更接近Toxic的终端界面风格
3. **状态持久化**：添加配置保存/加载功能
4. **调试工具**：添加状态历史记录和回放功能
5. **测试框架**：基于状态机创建自动化UI测试

## 作者和日期

- **基于文档**：Toxic UI状态机分析.md (2026-03-13)
- **程序实现**：2026-03-13
- **实现目的**：Toxic-GTK项目第一个落实的代码

---

*这个演示程序展示了如何将Toxic的复杂状态机转化为清晰的代码结构，为后续的图形化开发提供了基础框架。*