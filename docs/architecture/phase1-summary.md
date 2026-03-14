# libtoxic 解耦计划 - 第一阶段工作总结

**阶段**：架构分析（第一阶段）
**完成时间**：2026-03-14
**状态**：✅ 已完成

---

## 📊 工作成果

### 1. 创建的脚本工具 ✅

| 脚本 | 功能 | 路径 |
|------|------|------|
| `analyze_toxic_deps.sh` | 分析模块依赖关系 | `scripts/` |
| `analyze_ncurses_usage.sh` | 分析 ncurses 使用情况 | `scripts/` |

### 2. 生成的分析文档 ✅

| 文档 | 内容 | 路径 |
|------|------|------|
| `module-analysis.md` | 详细的模块分类和提取策略 | `docs/architecture/` |
| `toxic_dependencies.md` | 完整的依赖关系表 | `/tmp/` (可生成) |
| `ncurses_usage.md` | ncurses 使用情况分析 | `/tmp/` (可生成) |

---

## 🔍 关键发现

### 模块分类结果

#### ✅ 可安全提取的模块（无 ncurses 依赖）

```
avatars.c          - 头像管理
configdir.c        - 配置目录
curl_util.c        - CURL 工具
netprof.c          - 网络分析
paths.c            - 路径管理
x11focus.c         - X11 焦点（可选）
```

**特点**：
- 不依赖 ncurses
- 不依赖 UI 模块
- 可以直接或少量修改后提取

#### ⚠️ 需要重构的模块（有 ncurses 依赖）

**核心业务逻辑**（需要提取但需重构）：
```
toxic.c            - 主结构体（重度依赖）
api.c              - API 层（中度依赖）
friendlist.c       - 好友管理（中度依赖）
bootstrap.c        - DHT 连接（轻度依赖）
message_queue.c    - 消息队列（中度依赖）
settings.c         - 配置管理（轻度依赖）
```

**UI 层**（排除或完全重写）：
```
windows.c          - 窗口管理
line_info.c        - 消息显示
prompt.c           - 提示符界面
chat.c             - 聊天界面
input.c            - 输入处理
```

**游戏模块**（排除）：
```
game_base.c, game_centipede.c, game_chess.c, 
game_life.c, game_snake.c, game_util.c
```

### 依赖关系统计

- **总模块数**：44 个 .c 文件
- **直接使用 ncurses**：约 15 个模块
- **间接依赖 ncurses**：约 20 个模块
- **无 ncurses 依赖**：6 个模块

### 关键耦合点

1. **windows.c** - 被 20+ 模块依赖
   - 问题：所有 UI 操作都通过它
   - 解决：完全重写为事件回调系统

2. **line_info.c** - 被 15+ 模块依赖
   - 问题：所有消息显示都通过它
   - 解决：替换为消息回调

3. **toxic.c** - 依赖 20+ 模块
   - 问题：包含所有功能
   - 解决：拆分为多个独立模块

---

## 📋 提取优先级（更新版）

基于详细分析，更新提取优先级：

### 优先级 0：基础设施（立即开始）⭐⭐⭐
1. **paths.c** - 路径管理（无依赖）
2. **configdir.c** - 配置目录（无依赖）
3. **misc_tools.c** - 工具函数（少量依赖）
4. **toxic_strings.c** - 字符串处理（无依赖）

### 优先级 1：核心数据结构（第 1 周）⭐⭐⭐
1. **toxic.c** → `ToxicInstance` 结构体
   - 移除 UI 字段
   - 添加线程锁
   - 提取核心逻辑

2. **settings.c** → 配置系统
   - 简化配置项
   - 移除 UI 配置

### 优先级 2：连接与好友（第 2 周）⭐⭐
1. **bootstrap.c** - DHT 连接
   - 已有独立逻辑
   - 移除状态显示

2. **friendlist.c** - 好友管理
   - 提取数据结构
   - 移除绘制代码

### 优先级 3：消息系统（第 3 周）⭐⭐
1. **message_queue.c** - 消息队列
2. **file_transfers.c** - 文件传输
3. **conference.c** - 会议聊天
4. **groupchats.c** - 群组聊天

### 优先级 4：API 层（第 4 周）⭐
1. **api.c** - 重构为 libtoxic API
   - 移除 UI 函数
   - 添加线程安全
   - 统一错误处理

---

## 🎯 架构设计更新

基于分析结果，更新 libtoxic 架构设计：

### 分层架构

```
┌─────────────────────────────────────┐
│         应用层（Application）        │
│   toxic-gtk | toxic-ncurses | CLI   │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│      libtoxic API（公共接口）        │
│   toxic.h - 稳定的 C API            │
│   - 实例管理                         │
│   - 好友管理                         │
│   - 消息收发                         │
│   - 群组聊天                         │
│   - 文件传输                         │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│     libtoxic Core（业务逻辑）       │
│  ┌─────────────────────────────┐   │
│  │ Core 层                      │   │
│  │ - ToxicInstance             │   │
│  │ - 线程管理                   │   │
│  │ - 回调系统                   │   │
│  └─────────────────────────────┘   │
│  ┌─────────────────────────────┐   │
│  │ 数据层                       │   │
│  │ - 好友列表                   │   │
│  │ - 消息队列                   │   │
│  │ - 群组列表                   │   │
│  └─────────────────────────────┘   │
│  ┌─────────────────────────────┐   │
│  │ 工具层                       │   │
│  │ - 路径管理                   │   │
│  │ - 配置管理                   │   │
│  │ - 字符串处理                 │   │
│  └─────────────────────────────┘   │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│        libtoxcore（协议层）          │
│         Tox 协议实现                 │
└─────────────────────────────────────┘
```

### 核心数据结构

```c
typedef struct ToxicInstance {
    // Tox 核心
    Tox *tox;
    
    // 状态
    bool running;
    bool connected;
    Tox_Connection connection_status;
    
    // 数据
    struct FriendsList *friends;
    struct GroupsList *groups;
    struct ConferencesList *conferences;
    
    // 配置
    ToxicConfig *config;
    
    // 回调
    ToxicCallbacks *callbacks;
    
    // 线程同步
    pthread_mutex_t lock;
    pthread_t main_thread;
    
} ToxicInstance;
```

---

## 📁 输出文件清单

### 脚本工具
- [x] `scripts/analyze_toxic_deps.sh`
- [x] `scripts/analyze_ncurses_usage.sh`

### 分析文档
- [x] `docs/architecture/module-analysis.md`
- [x] `docs/architecture/phase1-summary.md` (本文档)

### 可生成的报告
- [x] `/tmp/toxic_dependencies.md` (依赖关系表)
- [x] `/tmp/toxic_dependencies.dot` (Graphviz 图)
- [x] `/tmp/ncurses_usage.md` (ncurses 使用分析)

---

## ✅ 第一阶段完成清单

- [x] 绘制 Toxic 完整模块依赖图
- [x] 识别核心业务逻辑模块
- [x] 识别 UI 层模块
- [x] 识别第三方依赖
- [x] 创建依赖分析工具
- [x] 生成模块分类报告
- [x] 更新提取优先级
- [x] 更新架构设计

---

## 🚀 下一步：第二阶段（架构设计）

### 任务清单

1. **设计主实例结构** `ToxicInstance`
   - 文件：`include/libtoxic/instance.h`
   - 评审：确保不包含 UI 依赖

2. **设计回调系统**
   - 文件：`include/libtoxic/callbacks.h`
   - 参考：GLib signals, Qt signals/slots

3. **设计错误处理机制**
   - 文件：`include/libtoxic/error.h`
   - 统一错误码和错误信息

4. **设计内存管理策略**
   - 文档：`docs/memory-management.md`
   - 明确所有权和释放责任

### 预计时间
- 开始时间：立即开始
- 完成时间：1-2 周

---

## 📊 进度追踪

```
第一阶段：架构分析     ████████████████████ 100% ✅
第二阶段：架构设计     ░░░░░░░░░░░░░░░░░░░░   0% 🔄
第三阶段：代码解耦     ░░░░░░░░░░░░░░░░░░░░   0%
第四阶段：构建系统     ░░░░░░░░░░░░░░░░░░░░   0%
第五阶段：测试验证     ░░░░░░░░░░░░░░░░░░░░   0%
第六阶段：文档发布     ░░░░░░░░░░░░░░░░░░░░   0%
```

---

*报告生成时间：2026-03-14 08:30 AM*
*下一阶段：架构设计*
