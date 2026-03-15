# 📊 Toxic-GTK 项目状态总览

> **最后更新**: 2026-03-15 07:15 AM (America/New_York)  
> **当前版本**: v0.2.0  
> **下次里程碑**: v0.3.0 (Tox 网络功能集成)

---

## 🎯 项目概览

**Toxic-GTK** 是一个基于纯 C + GTK3 + libtoxcore 的图形化 Tox 即时通讯客户端。

- **目标**: 轻量级、高性能、功能完整
- **理念**: 纯 C 架构，模块化设计，不重复造轮子
- **工作目录**: `/home/user/sync_codes/toxic-gtk/`

---

## 📈 当前状态 (v0.2.0)

### ✅ 已完成功能

#### 界面系统
- [x] 完整的 GTK 界面框架
- [x] 界面切换系统（欢迎、聊天、群聊）
- [x] **多行文本输入框** (Shift+Enter 换行，Enter 发送)
- [x] **上传按钮** (空壳，待实现文件传输)
- [x] 双击事件支持（群组/消息列表）
- [x] 右键菜单系统（好友/群组/消息）
- [x] GTK 弃用警告修复（使用 CSS 替代旧 API）
- [x] 菜单栏移除（功能移到工具栏）

#### 数据管理
- [x] 好友别名持久化存储（纯文本格式）
- [x] 本地昵称存储（避免刷新覆盖）
- [x] 定时刷新任务（每 5 秒自动刷新列表）
- [x] 好友信息保存/同步功能
- [x] 好友头像保存功能
- [x] 删除好友功能

#### 用户体验
- [x] 工具栏简化
- [x] 状态栏重新设计（水平布局）
- [x] 保持选择状态（刷新后不丢失）
- [x] 日志优化（减少冗余输出）

### ⏳ 进行中

- [ ] CMake 构建配置优化
- [ ] libtoxic 基本集成
- [ ] 实际 Tox 网络功能集成

### 📋 计划中 (v0.3.0)

- [ ] Tox 网络连接和 Bootstrap
- [ ] 好友列表实时更新（在线状态）
- [ ] 实际消息发送/接收
- [ ] 好友请求处理
- [ ] 聊天历史持久化存储
- [ ] 文件传输支持
- [ ] 群组聊天功能

### 🔮 长期计划 (v1.0+)

- [ ] 音视频通话支持
- [ ] 主题系统
- [ ] 通知系统
- [ ] 搜索功能
- [ ] 多标签界面
- [ ] 移动端支持

---

## 📁 项目结构

```
toxic-gtk/
├── src/                        # 源代码 (约 4000 行)
│   ├── main.c                  # 程序入口
│   ├── gui/main_window.c       # 主窗口界面
│   ├── core/app_state.c        # 应用状态
│   ├── friend_storage.c        # 好友存储
│   └── toxic_integration.c     # Tox 集成
├── include/                    # 头文件
│   ├── gui/main_window.h       # 主窗口结构体
│   ├── core/app_state.h        # 状态管理
│   ├── friend_storage.h        # 好友存储
│   └── toxic_integration.h     # Tox 集成
├── libtoxic/                   # Tox 中间层 (子模块)
│   ├── include/libtoxic/       # API 头文件 (12 个)
│   ├── src/                    # 实现代码
│   └── docs/                   # libtoxic 文档
├── docs/                       # 项目文档
│   ├── ai-agent-guide.md       # AI Agent 快速上手
│   ├── LIBTOXIC_QUICKREF.md    # libtoxic 快速参考
│   ├── PROJECT_STATUS.md       # 本文件
│   ├── environment.md          # 环境配置
│   ├── sync-guide.md           # 同步指南
│   └── 设计文档*.md            # 功能设计文档
├── build-main/                 # 主程序构建目录
├── build-demo/                 # 演示程序构建目录
└── CMakeLists.txt              # CMake 配置
```

---

## 🛠️ 技术栈

| 组件 | 技术 | 版本 | 状态 |
|------|------|------|------|
| 语言 | C11 | - | ✅ |
| GUI | GTK 3 | 3.24+ | ✅ |
| Tox 协议 | libtoxcore | 0.2.0+ | ⏳ |
| 中间层 | libtoxic | 0.1.0 | ⏳ |
| 构建 | CMake | 3.10+ | ✅ |
| 版本控制 | Git | - | ✅ |

---

## 📊 代码统计

| 指标 | 数值 |
|------|------|
| 总代码行数 | ~6,000 |
| src/gui/main_window.c | ~4,000 |
| src/friend_storage.c | ~200 |
| src/toxic_integration.c | ~400 |
| 头文件 | 8 个 |
| 文档文件 | 15+ |
| Git 提交 | 20+ |

---

## 🚀 快速开始

### 构建和运行

```bash
cd /home/user/sync_codes/toxic-gtk
cd build-main
make clean && make
./toxic-gtk
```

### 查看状态

```bash
# Git 状态
git status

# 最近提交
git log --oneline -10

# 查看文档
cat docs/ai-agent-guide.md
cat docs/LIBTOXIC_QUICKREF.md
```

---

## 📝 重要文档

### AI Agent 相关
- **[ai-agent-guide.md](ai-agent-guide.md)** - AI Agent 完整快速上手指南
- **[LIBTOXIC_QUICKREF.md](LIBTOXIC_QUICKREF.md)** - libtoxic API 快速参考

### 开发指南
- **[environment.md](environment.md)** - 开发环境配置
- **[sync-guide.md](sync-guide.md)** - 多设备同步指南
- **[project-plan.md](project-plan.md)** - 项目规划和里程碑

### 设计文档
- **[FRIEND_ALIAS_STORAGE.md](FRIEND_ALIAS_STORAGE.md)** - 好友别名存储设计
- **[LOCAL_NICK_DESIGN.md](LOCAL_NICK_DESIGN.md)** - 本地昵称存储设计
- **[PERIODIC_REFRESH_DESIGN.md](PERIODIC_REFRESH_DESIGN.md)** - 定时刷新设计
- **[SETTINGS_DESIGN.md](SETTINGS_DESIGN.md)** - 设置界面设计

### libtoxic 相关
- **[libtoxic/README.md](../libtoxic/README.md)** - libtoxic 库介绍
- **[libtoxic/docs/API_REFERENCE.md](../libtoxic/docs/API_REFERENCE.md)** - API 参考

---

## 🎯 下一步工作

### 优先级 1: Tox 网络集成
1. 初始化 libtoxic 实例
2. 实现 Bootstrap 连接
3. 集成好友列表实时更新
4. 实现消息发送/接收

### 优先级 2: 功能完善
1. 实现上传按钮的文件选择功能
2. 添加文件传输支持
3. 实现聊天历史持久化
4. 完善群组聊天

### 优先级 3: 用户体验
1. 添加消息通知
2. 实现主题系统
3. 优化界面布局
4. 添加快捷键支持

---

## 🆘 常见问题

### Q: 如何开始开发？
A: 阅读 [ai-agent-guide.md](ai-agent-guide.md)，然后运行 `make && ./toxic-gtk`

### Q: libtoxic 怎么用？
A: 查看 [LIBTOXIC_QUICKREF.md](LIBTOXIC_QUICKREF.md) 快速参考

### Q: 代码在哪里？
A: `/home/user/sync_codes/toxic-gtk/`

### Q: 如何贡献代码？
A: Fork 仓库 → 创建分支 → 提交更改 → Pull Request

---

## 📞 联系方式

- **项目仓库**: `/home/user/sync_codes/toxic-gtk/`
- **文档目录**: `docs/`
- **libtoxic**: `libtoxic/`

---

*项目状态总览 v1.0 - 2026-03-15*
