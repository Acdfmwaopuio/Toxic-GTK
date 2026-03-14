# libtoxic 解耦任务清单

本文档追踪 libtoxic 提取计划的具体任务和进度。

## 📊 进度总览

- 总任务数：0
- 已完成：0
- 进行中：0
- 未开始：0
- 完成度：0%

---

## 📋 第一阶段：架构分析

### 1.1 代码结构分析

- [ ] 绘制 Toxic 完整模块依赖图
  - 文件：`docs/architecture/dependency-map.md`
  - 工具：使用 `include-what-you-use` 或自定义脚本
  - 预计：2 天

- [ ] 识别核心业务逻辑模块
  - 文件：`docs/architecture/core-modules.md`
  - 标准：不依赖 ncurses 的模块
  - 预计：1 天

- [ ] 识别 UI 层模块
  - 文件：`docs/architecture/ui-modules.md`
  - 标准：包含 ncurses 调用的模块
  - 预计：1 天

- [ ] 识别第三方依赖
  - 文件：`docs/architecture/dependencies.md`
  - 工具：分析 CMakeLists.txt 和 pkg-config
  - 预计：1 天

### 1.2 依赖分析工具

- [ ] 创建依赖分析脚本
  ```bash
  # 任务文件：scripts/analyze_deps.sh
  - 输入：toxic/src/*.c
  - 输出：依赖关系图（DOT/Markdown）
  ```

- [ ] 生成模块调用图
  - 工具：Callgrind 或自定义静态分析
  - 输出：`docs/architecture/call-graph.dot`

---

## 🏗️ 第二阶段：架构设计

### 2.1 API 设计

- [ ] 设计主实例结构 `ToxicInstance`
  - 文件：`include/libtoxic/instance.h`
  - 评审：确保不包含 UI 依赖
  - 预计：2 天

- [ ] 设计回调系统
  - 文件：`include/libtoxic/callbacks.h`
  - 参考：GLib signals, Qt signals/slots
  - 预计：2 天

- [ ] 设计错误处理机制
  - 文件：`include/libtoxic/error.h`
  - 统一错误码和错误信息
  - 预计：1 天

- [ ] 设计内存管理策略
  - 文档：`docs/memory-management.md`
  - 明确所有权和释放责任
  - 预计：1 天

### 2.2 数据结构设计

- [ ] 提取 `ToxicFriend` 结构
  - 来源：`toxic/src/friendlist.h`
  - 移除 UI 相关字段
  - 预计：1 天

- [ ] 设计消息队列结构
  - 文件：`include/libtoxic/message_queue.h`
  - 线程安全设计
  - 预计：2 天

- [ ] 设计配置结构
  - 来源：`toxic/src/settings.h`
  - 简化不必要的配置项
  - 预计：1 天

---

## 🔧 第三阶段：代码解耦

### 3.1 核心模块

- [ ] 创建 `toxic_instance.c`
  - 功能：实例创建/销毁/运行
  - 依赖：toxcore
  - 测试：`tests/test_instance.c`
  - 预计：3 天

- [ ] 创建 `tox_wrapper.c`
  - 功能：Tox API 包装
  - 统一错误处理
  - 预计：2 天

- [ ] 创建 `callbacks.c`
  - 功能：回调注册和触发
  - 线程安全实现
  - 预计：2 天

### 3.2 好友管理

- [ ] 提取 `friendlist.c`
  - 来源：`toxic/src/friendlist.c`
  - 移除：所有 ncurses 调用
  - 保留：数据操作逻辑
  - 预计：3 天

- [ ] 创建好友操作 API
  - 函数：添加、删除、修改好友
  - 文件：`src/friend/friend_ops.c`
  - 预计：2 天

### 3.3 消息系统

- [ ] 重构 `message_queue.c`
  - 移除：UI 相关代码
  - 保留：队列管理逻辑
  - 预计：3 天

- [ ] 创建消息发送模块
  - 文件：`src/message/message_send.c`
  - 支持文本、文件、表情
  - 预计：2 天

### 3.4 DHT 连接

- [ ] 提取 `bootstrap.c`
  - 来源：`toxic/src/bootstrap.c`
  - 已有独立逻辑，较易提取
  - 预计：2 天

### 3.5 配置管理

- [ ] 提取 `settings.c`
  - 来源：`toxic/src/settings.c`
  - 简化：移除 UI 配置
  - 预计：3 天

- [ ] 提取 `paths.c`
  - 来源：`toxic/src/paths.c`
  - 跨平台路径处理
  - 预计：2 天

### 3.6 工具函数

- [ ] 提取 `misc_tools.c`
  - 通用工具函数
  - 预计：1 天

- [ ] 提取 `toxic_strings.c`
  - 字符串处理函数
  - 预计：1 天

---

## 🔨 第四阶段：构建系统

### 4.1 CMake 配置

- [ ] 创建 `CMakeLists.txt`
  - 库目标：libtoxic.so
  - 安装规则
  - 预计：2 天

- [ ] 创建 `CMakeConfig.cmake`
  - 供其他项目使用 `find_package(libtoxic)`
  - 预计：1 天

### 4.2 pkg-config

- [ ] 创建 `libtoxic.pc.in`
  - 依赖声明
  - 编译标志
  - 预计：1 天

### 4.3 跨平台支持

- [ ] Linux 支持
  - 测试发行版：Ubuntu, Fedora, Arch
  - 预计：1 天

- [ ] macOS 支持
  - 处理 Homebrew 依赖
  - 预计：2 天

- [ ] Windows 支持（可选）
  - MSYS2/MinGW 或 Visual Studio
  - 预计：5 天

---

## 🧪 第五阶段：测试

### 5.1 单元测试

- [ ] 实例管理测试
  - 文件：`tests/test_instance.c`
  - 覆盖：创建、销毁、运行、停止
  - 预计：2 天

- [ ] 好友管理测试
  - 文件：`tests/test_friends.c`
  - 覆盖：添加、删除、查询
  - 预计：2 天

- [ ] 消息系统测试
  - 文件：`tests/test_messages.c`
  - 覆盖：发送、接收、队列
  - 预计：3 天

- [ ] 配置管理测试
  - 文件：`tests/test_config.c`
  - 覆盖：加载、保存、验证
  - 预计：1 天

### 5.2 集成测试

- [ ] 连接测试
  - 文件：`tests/test_integration_connect.c`
  - 真实 DHT 连接
  - 预计：2 天

- [ ] 消息收发测试
  - 文件：`tests/test_integration_message.c`
  - 两个实例互发消息
  - 预计：3 天

### 5.3 质量检查

- [ ] 内存泄漏检查
  - 工具：Valgrind
  - 命令：`valgrind --leak-check=full ./tests/*`
  - 预计：2 天

- [ ] 未定义行为检查
  - 工具：UBSan
  - 编译选项：`-fsanitize=undefined`
  - 预计：1 天

- [ ] 代码覆盖检查
  - 工具：gcov/lcov
  - 目标：覆盖率 > 80%
  - 预计：2 天

---

## 📦 第六阶段：文档与发布

### 6.1 文档

- [ ] 编写 API 文档
  - 工具：Doxygen
  - 文件：`docs/api/`
  - 预计：3 天

- [ ] 编写使用指南
  - 文件：`docs/usage-guide.md`
  - 包含示例代码
  - 预计：2 天

- [ ] 编写迁移指南
  - 文件：`docs/migration-from-toxic.md`
  - 从 Toxic 迁移到 libtoxic
  - 预计：2 天

### 6.2 示例代码

- [ ] 基础示例
  - 文件：`examples/basic_client.c`
  - 最简单的客户端
  - 预计：1 天

- [ ] 完整示例
  - 文件：`examples/full_client.c`
  - 包含所有功能
  - 预计：3 天

### 6.3 发布

- [ ] 创建 GitHub 仓库
  - 组织：Toxic-GTK 或 TokTok
  - 预计：1 天

- [ ] 设置 CI/CD
  - 工具：GitHub Actions
  - 测试：Linux, macOS
  - 预计：2 天

- [ ] 发布 v0.1.0
  - 标签：v0.1.0
  - 发布说明
  - 预计：1 天

---

## 📈 进度追踪

### 每周检查清单

**第 1 周**：
- [ ] 完成依赖分析
- [ ] 开始 API 设计

**第 2 周**：
- [ ] 完成 API 设计
- [ ] 开始核心模块编码

**第 3-4 周**：
- [ ] 完成核心模块
- [ ] 开始好友管理模块

**第 5-6 周**：
- [ ] 完成所有模块
- [ ] 开始构建系统

**第 7 周**：
- [ ] 完成构建系统
- [ ] 开始单元测试

**第 8-9 周**：
- [ ] 完成测试
- [ ] 开始文档编写

**第 10 周**：
- [ ] 完成文档
- [ ] 准备发布

**第 11-12 周**：
- [ ] 发布 v0.1.0
- [ ] 收集反馈

---

## 🎯 里程碑

### M1: 架构设计完成（第 2 周末）
- 依赖关系图
- API 设计文档
- 数据结构设计

### M2: 可编译的库（第 6 周末）
- 所有核心模块完成
- CMake 可以编译出 libtoxic.so
- 基础功能可用

### M3: 测试通过（第 9 周末）
- 单元测试覆盖率 > 80%
- 集成测试通过
- 无内存泄漏

### M4: v0.1.0 发布（第 12 周末）
- 文档完整
- 示例代码可用
- CI/CD 正常运行

---

*最后更新：2026-03-14*
