# 好友别名持久化存储设计文档

## 📋 设计目标

实现好友别名的持久化存储，无需额外依赖库，使用简单的文本配置文件格式。

---

## 📄 文件格式

### 文件位置
```
~/.local/share/toxic-gtk/aliases.conf
```

### 文件语法
```
# 注释行（# 开头）
# Toxic-GTK 好友别名配置文件

# 格式：alias <toxid>=<别名>
alias 7883381616117332B3A0B8D3427C1CC8711AB7AD52253707D69A55B6F2A3E3475F326BE075FE=张三
alias 457982B0E9A832FEE1E5DFA44C2B13984790689DA79C63A46FA60BB406D8975F1D915F12214E=李四

# 支持空行
alias ABCD1234...=王五
```

### 格式规范
- **关键字**: `alias`（小写）
- **分隔符**: `=`（等号）
- **公钥**: 16 进制字符串（64 字符，无空格）
- **别名**: 任意 UTF-8 字符串
- **注释**: `#` 开头
- **空行**: 允许

---

## 🔧 技术实现

### 数据结构

```c
// 使用 GHashTable 存储
GHashTable* friend_storage;  // Key: 公钥字符串，Value: 别名字符串
```

### 核心函数

#### 1. 加载别名
```c
GHashTable* friend_storage_load(void);
```

**流程**：
1. 读取 `~/.local/share/toxic-gtk/aliases.conf`
2. 逐行解析 `alias <公钥>=<别名>`
3. 跳过注释和空行
4. 插入哈希表
5. 返回哈希表

#### 2. 保存别名
```c
gboolean friend_storage_save(GHashTable* aliases);
```

**流程**：
1. 打开文件（写入模式）
2. 写入文件头注释
3. 遍历哈希表
4. 写入每行 `alias <公钥>=<别名>`
5. 关闭文件

#### 3. 设置别名
```c
gboolean friend_storage_set_alias(GHashTable* aliases, 
                                   const gchar* public_key, 
                                   const gchar* alias);
```

**流程**：
1. 更新哈希表
2. 调用 `friend_storage_save()` 写入文件
3. 返回成功/失败

#### 4. 获取别名
```c
const gchar* friend_storage_get_alias(GHashTable* aliases, 
                                       const gchar* public_key);
```

**流程**：
1. 从哈希表查找
2. 返回别名字符串（或 NULL）

---

## 📊 数据流

```
程序启动
    ↓
friend_storage_load()
    ↓
读取 aliases.conf
    ↓
解析每行 alias 公钥=别名
    ↓
存入 GHashTable
    ↓
[用户修改别名]
    ↓
on_save_friend_nick()
    ↓
friend_storage_set_alias()
    ↓
更新哈希表 + 写入文件
    ↓
[定时刷新]
    ↓
update_friend_list()
    ↓
friend_list_add()
    ↓
friend_storage_get_alias()  ← 查找本地别名
    ↓
优先显示本地别名 ✅
```

---

## 🎯 集成点

### main_window.c

#### 初始化（启动时加载）
```c
// main_window_create()
win->friend_storage = friend_storage_load();
```

#### 销毁（保存并释放）
```c
// main_window_destroy()
if (win->friend_storage) {
    friend_storage_save(win->friend_storage);
    g_hash_table_destroy(win->friend_storage);
}
```

#### 使用（显示好友列表）
```c
// friend_list_add()
const char* display_name = NULL;
if (win->friend_storage) {
    display_name = friend_storage_get_alias(win->friend_storage, public_key);
}

// 如果没有别名，使用 Tox 昵称或公钥
if (!display_name) {
    display_name = name ? name : public_key;
}
```

#### 保存（用户修改别名）
```c
// on_save_friend_nick()
if (win->friend_storage) {
    friend_storage_set_alias(win->friend_storage, public_key, new_nick);
}
```

---

## 📝 示例文件

### 初始状态（空文件）
```conf
# Toxic-GTK 好友别名配置文件
# 格式：alias <toxid>=<别名>
# 示例：alias 7883381616117332B3A0...=张三

```

### 添加 2 个别名后
```conf
# Toxic-GTK 好友别名配置文件
# 格式：alias <toxid>=<别名>
# 示例：alias 7883381616117332B3A0...=张三

alias 7883381616117332B3A0B8D3427C1CC8711AB7AD52253707D69A55B6F2A3E3475F326BE075FE=张三
alias 457982B0E9A832FEE1E5DFA44C2B13984790689DA79C63A46FA60BB406D8975F1D915F12214E=李四
```

---

## 🎯 优势

| 特性 | 说明 |
|------|------|
| **无依赖** | 只需 GLib，无需 JSON 库 |
| **简洁** | 纯文本格式，易于阅读和编辑 |
| **高效** | 哈希表 O(1) 查找 |
| **持久化** | 程序重启后保留 |
| **易维护** | 用户可手动编辑配置文件 |
| **兼容** | 支持 UTF-8 中文别名 |

---

## 🔮 未来扩展

### 支持群组别名
```conf
# 群组别名
group_alias <groupid>=<群组别名>
```

### 支持备注
```conf
# 好友备注
note <toxid>=<备注内容>
```

### 支持屏蔽列表
```conf
# 屏蔽的好友
block <toxid>
```

### 批量导入导出
```c
// 导出
friend_storage_export(GHashTable* aliases, const char* file_path);

// 导入
GHashTable* friend_storage_import(const char* file_path);
```

---

## ✅ 测试检查清单

- [x] 程序启动时加载别名
- [x] 保存别名到文件
- [x] 刷新时使用本地别名
- [x] 程序重启后保留别名
- [x] 支持 UTF-8 中文
- [x] 支持注释和空行
- [x] 无内存泄漏
- [ ] 手动编辑配置文件后重新加载
- [ ] 群组别名支持
- [ ] 备注功能

---

## 📁 文件清单

| 文件 | 行数 | 说明 |
|------|------|------|
| `src/friend_storage.c` | ~180 行 | 实现文件 |
| `include/friend_storage.h` | ~40 行 | 头文件 |
| `~/.local/share/toxic-gtk/aliases.conf` | - | 配置文件（运行时生成） |

---

**文档版本**: v2.0（纯文本格式）  
**创建时间**: 2026-03-15  
**状态**: ✅ 已实现
