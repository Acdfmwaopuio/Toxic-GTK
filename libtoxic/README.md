# libtoxic - Toxic 核心库

Toxic 终端客户端的核心业务逻辑库，完全独立于 UI。

## 📦 项目状态

**版本**: 0.1.0 (开发中)

**当前进度**:
- ✅ 基础工具函数 (paths, misc_tools, config)
- ⏳ 核心实例管理 (计划中)
- ⏳ 好友管理 (计划中)
- ⏳ 消息系统 (计划中)

## 🏗️ 架构

```
libtoxic/
├── include/libtoxic/    # 公共 API 头文件
│   ├── toxic.h          # 主头文件
│   ├── config.h         # 配置管理
│   ├── paths.h          # 路径管理
│   └── misc_tools.h     # 工具函数
├── src/
│   ├── config/          # 配置实现
│   ├── utils/           # 工具函数实现
│   ├── core/            # 核心实例 (待实现)
│   ├── friends/         # 好友管理 (待实现)
│   └── message/         # 消息系统 (待实现)
├── tests/               # 测试套件
└── examples/            # 使用示例
```

## 🔨 编译

### 依赖

- CMake 3.10+
- toxcore
- GCC 或 Clang

### 编译步骤

```bash
cd libtoxic
mkdir build && cd build

# 配置
cmake .. -DCMAKE_BUILD_TYPE=Release

# 编译
make

# 运行测试
make test

# 安装（可选）
sudo make install
```

## 📖 使用示例

### 基础示例

```c
#include <libtoxic/toxic.h>
#include <libtoxic/config.h>
#include <stdio.h>

int main(void) {
    // 获取版本
    printf("libtoxic %s\n", toxic_version());
    
    // 创建配置
    ToxicConfig *config = toxic_config_default();
    
    // 使用配置...
    
    // 清理
    toxic_config_free(config);
    return 0;
}
```

### 编译你的程序

```bash
gcc -o myapp myapp.c $(pkg-config --cflags --libs libtoxic)
```

或使用 CMake:

```cmake
find_package(libtoxic REQUIRED)
target_link_libraries(myapp libtoxic::toxic)
```

## 🧪 测试

```bash
cd build
make test

# 查看详细输出
ctest --verbose
```

## 📋 API 文档

### 配置管理

- `toxic_config_default()` - 创建默认配置
- `toxic_config_free()` - 释放配置
- `toxic_config_load()` - 从文件加载配置
- `toxic_config_save()` - 保存配置到文件
- `toxic_config_validate()` - 验证配置

### 路径管理

- `toxic_paths_get_data_dir()` - 获取数据目录
- `toxic_paths_get_config_dir()` - 获取配置目录
- `toxic_paths_get_cache_dir()` - 获取缓存目录
- `toxic_paths_mkdir_recursive()` - 递归创建目录
- `toxic_paths_join()` - 连接路径
- `toxic_paths_get_filename()` - 获取文件名

### 工具函数

- `toxic_format_id()` - 格式化 Tox ID
- `toxic_parse_id()` - 解析 Tox ID
- `toxic_str_dup()` - 复制字符串
- `toxic_str_trim()` - 去除空白
- `toxic_get_time()` - 获取时间戳
- `toxic_random_bytes()` - 生成随机字节

## 🚧 开发计划

### 优先级 0 (已完成 ✅)

- [x] 路径管理 (`paths.c`)
- [x] 工具函数 (`misc_tools.c`)
- [x] 配置管理 (`config.c`)

### 优先级 1 (进行中)

- [ ] 实例管理 (`instance.c`)
- [ ] Tox 包装层 (`tox_wrapper.c`)
- [ ] 回调系统 (`callbacks.c`)

### 优先级 2 (计划中)

- [ ] 好友管理 (`friendlist.c`)
- [ ] 消息队列 (`message_queue.c`)
- [ ] DHT 连接 (`bootstrap.c`)

### 优先级 3 (未来)

- [ ] 文件传输
- [ ] 群组聊天
- [ ] 会议聊天

## 📄 许可证

GPLv3 (与 Toxic 保持一致)

## 🔗 相关链接

- [Toxic 官网](https://github.com/TokTok/toxic)
- [toxcore 文档](https://toktok.dev/c-toxcore/)
- [libtoxic 解耦计划](../../docs/libtoxic-extraction-plan.md)

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

---

*libtoxic 是 Toxic 项目的子项目，旨在提供独立的 Tox 客户端库。*
