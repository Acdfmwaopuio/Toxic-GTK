# Toxic-GTK 快速参考指南

## 项目位置
**工作目录**：`/home/user/sync_codes/toxic-gtk/`

**变更时间**：2026-03-14 03:04 AM (America/New_York)

**变更原因**：多设备开发，代码同步管理

## 快速命令

### 进入项目目录
```bash
cd /home/user/sync_codes/toxic-gtk/
```

### 查看项目状态
```bash
git status          # Git状态
git log --oneline -5  # 最近提交
ls -la              # 目录内容
```

### 构建项目
```bash
cd build-main
make clean && make  # 重新构建
make                # 增量构建
```

### 运行程序
```bash
cd build-main
./toxic-gtk
```

### 测试界面切换
1. 启动程序：`./toxic-gtk`
2. 双击好友列表：进入聊天界面
3. 点击Home按钮：返回欢迎界面
4. 双击群组列表：进入群聊界面

## 文档位置

### 开发文档
- `docs/ai-agent-guide.md` - AI Agent开发指南
- `docs/environment.md` - 环境配置文档
- `docs/sync-guide.md` - 同步指南
- `docs/architecture/overview.md` - 架构设计
- `docs/project-plan.md` - 项目规划

### 技术分析
- `analysis/interface-switch-analysis.md` - 界面切换问题分析

### 构建脚本
- `scripts/quick-start.sh` - 快速启动脚本
- `scripts/build-demo.sh` - 构建演示程序脚本
- `scripts/build-main-app.sh` - 构建主程序脚本

## 项目状态

### 当前版本：0.2.0 (界面框架完成)

#### 已完成功能
- ✅ 界面切换系统（欢迎、聊天、群聊）
- ✅ 双击事件支持（好友、群组、消息列表）
- ✅ 右键菜单系统（好友、群组、消息列表）
- ✅ 界面布局优化（工具栏简化、状态栏重新设计）
- ✅ GTK弃用警告修复（使用CSS替代弃用API）
- ✅ double free错误修复（窗口关闭问题）

#### 待完成功能
- 实际Tox网络功能集成
- 聊天历史持久化存储
- 文件传输支持
- 音视频通话支持

## 多设备开发提示

### 同步策略
1. **定期提交**：频繁提交代码到Git
2. **明确提交信息**：描述清晰的提交信息
3. **冲突处理**：注意多设备同时编辑的冲突
4. **备份**：定期推送到远程仓库

### 环境一致性
- 确保所有设备有相同的依赖库版本
- 使用相同的构建配置
- 测试在不同设备上的运行情况

## 问题排查

### 常见问题
1. **构建失败**：检查依赖库是否安装
2. **运行崩溃**：检查是否有double free错误
3. **界面空白**：检查界面切换逻辑
4. **无法切换界面**：检查GtkStack配置

### 调试命令
```bash
# 查看编译警告
make clean && make 2>&1 | grep -i warning

# 运行程序查看输出
cd build-main && ./toxic-gtk 2>&1 | tee /tmp/toxic-output.log

# 检查内存泄漏
valgrind --leak-check=full ./toxic-gtk
```

## 联系信息

### 项目上下文
- **当前状态**：界面框架已完成，等待实际Tox功能集成
- **主要文件**：`src/gui/main_window.c`（所有界面逻辑）
- **构建目录**：`build-main/`
- **Git仓库**：本地Git，已复制到新位置

### 开发记录
所有开发决策和问题解决方案记录在：
- `MEMORY.md` - 长期记忆（OpenClaw工作空间）
- `analysis/`目录 - 技术分析文档
- Git提交历史 - 代码变更记录

---

*最后更新：2026-03-14 03:05 AM*
*用于多设备开发的Toxic-GTK项目快速参考*