# Toxic 模块分类分析

生成时间：2026-03-14
分析工具：scripts/analyze_toxic_deps.sh

---

## 📊 模块分类总览

### 核心业务逻辑模块（⭐ 需要提取）

这些模块包含 Toxic 的核心业务逻辑，**不直接依赖 ncurses** 或依赖较少：

| 模块 | 功能 | 依赖复杂度 | 提取难度 |
|------|------|------------|----------|
| **toxic.c** | 主结构体和核心逻辑 | 高 | ⭐⭐⭐ |
| **api.c** | API 接口层 | 中 | ⭐⭐ |
| **friendlist.c** | 好友管理 | 中 | ⭐⭐ |
| **bootstrap.c** | DHT 连接 | 低 | ⭐ |
| **message_queue.c** | 消息队列 | 低 | ⭐ |
| **file_transfers.c** | 文件传输 | 中 | ⭐⭐ |
| **conference.c** | 会议聊天 | 中 | ⭐⭐ |
| **groupchats.c** | 群组聊天 | 中 | ⭐⭐ |
| **settings.c** | 配置管理 | 中 | ⭐⭐ |
| **configdir.c** | 配置目录 | 低 | ⭐ |
| **paths.c** | 路径管理 | 低 | ⭐ |
| **misc_tools.c** | 工具函数 | 低 | ⭐ |
| **toxic_strings.c** | 字符串处理 | 低 | ⭐ |
| **curl_util.c** | CURL 工具 | 低 | ⭐ |
| **run_options.c** | 运行选项 | 低 | ⭐ |
| **init_queue.c** | 初始化队列 | 低 | ⭐ |

### UI 层模块（❌ 不提取或完全重写）

这些模块**深度依赖 ncurses**，需要完全重写或排除：

| 模块 | 功能 | ncurses 依赖 | 处理方式 |
|------|------|-------------|----------|
| **windows.c** | 窗口管理 | 重度 | 完全重写 |
| **line_info.c** | 消息显示 | 重度 | 完全重写 |
| **prompt.c** | 提示符界面 | 重度 | 排除 |
| **chat.c** | 聊天界面 | 重度 | 排除 |
| **input.c** | 输入处理 | 重度 | 排除 |
| **autocomplete.c** | 自动完成 | 中度 | 重写 |
| **help.c** | 帮助系统 | 中度 | 排除 |
| **notify.c** | 通知系统 | 中度 | 部分提取 |
| **log.c** | 日志系统 | 低度 | 部分提取 |
| **qr_code.c** | 二维码显示 | 重度 | 排除 |
| **x11focus.c** | X11 焦点 | 重度 | 排除 |

### 游戏模块（🎮 可选）

这些是 Toxic 内置的小游戏，与核心功能无关：

- game_base.c
- game_centipede.c
- game_chess.c
- game_life.c
- game_snake.c
- game_util.c

**建议**：排除在 libtoxic 之外

### 音视频模块（📞 可选）

这些模块处理音视频通话，依赖额外库：

- audio_call.c
- audio_device.c
- video_call.c
- video_device.c

**建议**：作为可选模块，需要时再集成

### 命令处理模块（⚙️ 需要重构）

这些模块处理 Toxic 的内部命令系统：

| 模块 | 功能 | 依赖 | 处理方式 |
|------|------|------|----------|
| **execute.c** | 命令执行 | 多 | 简化重构 |
| **global_commands.c** | 全局命令 | 多 | 简化 |
| **chat_commands.c** | 聊天命令 | 多 | 简化 |
| **conference_commands.c** | 会议命令 | 中 | 简化 |
| **groupchat_commands.c** | 群聊命令 | 中 | 简化 |

---

## 🔍 详细依赖分析

### 1. toxic.c - 核心结构体

**依赖**：
```
api, audio_call, audio_device, bootstrap, conference, configdir, 
execute, file_transfers, friendlist, groupchats, init_queue, 
line_info, log, message_queue, misc_tools, name_lookup, netprof, 
notify, paths, prompt, python_api, run_options, settings, 
term_mplex, video_call, windows, x11focus
```

**分析**：
- ✅ 包含核心数据结构 `Toxic`
- ❌ 依赖太多 UI 模块（windows, line_info, prompt）
- ⚠️ 需要移除 UI 依赖，保留核心逻辑

**提取策略**：
1. 提取 `Toxic` 结构体重命名为 `ToxicInstance`
2. 移除所有 ncurses 相关字段
3. 保留 Tox 实例、好友列表、配置等核心字段

### 2. api.c - API 接口层

**依赖**：
```
execute, friendlist, line_info, message_queue, settings, 
toxic_strings, windows, python_api
```

**分析**：
- ✅ 提供高级 API 接口
- ❌ 依赖 UI 模块（line_info, windows）
- ⚠️ 需要重构为纯业务逻辑 API

**提取策略**：
1. 保留 `api_get_friendslist()`, `api_get_nick()` 等数据访问函数
2. 移除 `api_display()` 等 UI 相关函数
3. 添加线程安全支持

### 3. friendlist.c - 好友管理

**依赖**：
```
audio_call, avatars, chat, help, line_info, log, misc_tools, 
notify, prompt, settings, toxic, windows
```

**分析**：
- ✅ 包含好友数据结构和管理逻辑
- ❌ 混合了 UI 代码（绘制好友列表）
- ⚠️ 需要分离数据和界面

**提取策略**：
1. 提取 `ToxicFriend` 结构体
2. 保留好友添加、删除、查询逻辑
3. 移除所有 `draw_*` 相关函数
4. 添加线程安全锁

### 4. bootstrap.c - DHT 连接

**依赖**：
```
configdir, curl_util, line_info, misc_tools, prompt, 
run_options, settings, windows
```

**分析**：
- ✅ 已有独立的 DHT 连接逻辑
- ⚠️ 部分依赖 UI（line_info 用于显示状态）
- ✅ 较易提取

**提取策略**：
1. 保留 `do_tox_connection()` 和 `DHT_bootstrap()`
2. 移除状态显示代码
3. 通过回调通知连接状态

### 5. message_queue.c - 消息队列

**依赖**：
```
line_info, log, misc_tools, toxic, windows
```

**分析**：
- ✅ 核心消息队列逻辑
- ❌ 依赖 UI 显示
- ⚠️ 需要重构

**提取策略**：
1. 提取队列数据结构
2. 保留消息入队、出队逻辑
3. 移除 UI 显示相关代码
4. 通过回调传递新消息

---

## 📈 提取优先级

### 优先级 1（核心基础）⭐⭐⭐
1. **toxic.c** → `ToxicInstance` 结构体
2. **misc_tools.c** → 工具函数
3. **toxic_strings.c** → 字符串处理
4. **paths.c** → 路径管理
5. **configdir.c** → 配置目录

### 优先级 2（连接与数据）⭐⭐
1. **bootstrap.c** → DHT 连接
2. **friendlist.c** → 好友管理
3. **settings.c** → 配置管理
4. **message_queue.c** → 消息队列

### 优先级 3（通信功能）⭐⭐
1. **file_transfers.c** → 文件传输
2. **conference.c** → 会议聊天
3. **groupchats.c** → 群组聊天

### 优先级 4（API 层）⭐
1. **api.c** → 重构为 libtoxic API

### 排除模块 ❌
- 所有游戏模块
- 音视频模块（初期）
- UI 相关模块（windows, line_info, prompt, chat, input 等）
- X11 相关模块

---

## 🎯 关键发现

### 1. 耦合度分析

**重度耦合模块**（需要大量重构）：
- `windows.c` - 被 20+ 模块依赖
- `line_info.c` - 被 15+ 模块依赖
- `toxic.c` - 依赖 20+ 模块

**轻度耦合模块**（易于提取）：
- `paths.c` - 只依赖标准库
- `curl_util.c` - 只依赖 libcurl
- `toxic_strings.c` - 只依赖基础模块

### 2. ncurses 依赖分布

直接包含 ncurses 头文件的模块：
```c
#include <ncurses.h>
#include <panel.h>
```

**统计**：约 40% 的模块直接使用 ncurses

### 3. 线程安全现状

**问题**：Toxic 当前设计为单线程（ncurses 主循环）

**需要添加**：
- 互斥锁保护共享数据
- 线程安全的队列操作
- 回调系统的线程安全

---

## 📋 下一步行动

### 已完成 ✅
- [x] 创建依赖分析工具
- [x] 生成模块依赖图
- [x] 模块分类（核心/UI/可选）
- [x] 识别提取优先级

### 进行中 🔄
- [ ] 创建详细依赖关系图（Graphviz）
- [ ] 分析每个模块的 ncurses 使用情况

### 待开始 ⏳
- [ ] 设计 `ToxicInstance` 结构体
- [ ] 设计回调系统
- [ ] 开始优先级 1 模块提取

---

*下一步：生成 Graphviz 可视化依赖图*
