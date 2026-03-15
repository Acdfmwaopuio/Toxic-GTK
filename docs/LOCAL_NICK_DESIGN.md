# 本地昵称存储设计文档

## 📋 问题描述

**问题**：定时刷新（每 5 秒）会从 Tox 网络重新获取好友昵称，覆盖用户设置的本地自定义昵称。

**影响**：
- 用户修改好友昵称后，5 秒内会被刷新回原有昵称
- 用户体验极差，无法持久化自定义昵称

---

## 🎯 解决方案

### 核心思路
使用哈希表在内存中存储本地昵称映射（公钥 → 自定义昵称），刷新时优先使用本地昵称。

### 数据结构

```c
// MainWindow 结构体新增字段
typedef struct {
    // ... 现有字段 ...
    
    // 本地昵称存储（公钥 → 自定义昵称）
    GHashTable* friend_local_nicks;     // 本地昵称哈希表
} MainWindow;
```

**哈希表配置**：
- Key: 好友公钥（字符串，如 "7883381616117332B3A0..."）
- Value: 自定义昵称（字符串，如 "张三"）
- Key 释放函数：`g_free`
- Value 释放函数：`g_free`

---

## 🔧 技术实现

### 1. 初始化哈希表

**位置**：`main_window_create()`

```c
// 初始化本地昵称存储（公钥 → 自定义昵称）
win->friend_local_nicks = g_hash_table_new_full(
    g_str_hash,      // 哈希函数
    g_str_equal,     // 比较函数
    g_free,          // Key 释放函数
    g_free           // Value 释放函数
);
```

### 2. 释放哈希表

**位置**：`main_window_destroy()`

```c
// 释放本地昵称存储
if (win->friend_local_nicks) {
    g_hash_table_destroy(win->friend_local_nicks);
    win->friend_local_nicks = NULL;
}
```

### 3. 保存昵称

**位置**：`on_save_friend_nick()`

```c
// 保存到本地哈希表（公钥 → 昵称）
g_hash_table_insert(win->friend_local_nicks, 
                    g_strdup(public_key),    // Key: 公钥副本
                    g_strdup(new_nick));     // Value: 昵称副本
printf("💾 保存昵称 [%s]: %s\n", public_key, new_nick);
```

**流程**：
1. 获取当前选中的好友公钥
2. 从对话框获取新昵称
3. 插入哈希表（自动覆盖旧值）
4. 更新列表显示

### 4. 使用本地昵称

**位置**：`friend_list_add()`

```c
// 优先使用本地昵称（如果有）
const char* display_name = NULL;
if (win->friend_local_nicks) {
    display_name = g_hash_table_lookup(win->friend_local_nicks, public_key);
}

// 如果没有本地昵称，使用 Tox 昵称或公钥
if (!display_name || strlen(display_name) == 0) {
    display_name = (name && strlen(name) > 0) ? name : public_key;
}

// 添加到列表
gtk_list_store_set(store, &iter,
                    1, display_name,  // 第 1 列：显示名称
                    ...);
```

**优先级**：
1. 本地昵称（用户自定义）⭐⭐⭐
2. Tox 昵称（好友设置的）⭐⭐
3. 公钥（默认）⭐

---

## 📊 数据流

```
用户修改昵称
    ↓
on_save_friend_nick()
    ↓
g_hash_table_insert(public_key, nick)
    ↓
更新列表显示
    ↓
[5 秒后定时刷新]
    ↓
update_friend_list()
    ↓
friend_list_add()
    ↓
g_hash_table_lookup(public_key)  ← 查找本地昵称
    ↓
如果有 → 使用本地昵称 ✅
如果没有 → 使用 Tox 昵称
```

---

## 🎯 使用场景

### 场景 1：设置自定义昵称

```
1. 右键好友 → 查看信息
2. 修改昵称为 "张三"
3. 点击 "保存"
4. 哈希表存储：["78833816...", "张三"]
5. 列表显示："张三"
```

### 场景 2：定时刷新

```
1. 定时任务触发（每 5 秒）
2. update_friend_list() 从 Tox 获取好友列表
3. friend_list_add() 添加好友到列表
4. 查找哈希表：g_hash_table_lookup("78833816...")
5. 找到 "张三" → 显示 "张三" ✅
6. 不会显示 Tox 昵称 "李四"
```

### 场景 3：同步真实昵称

```
1. 点击 "同步" 按钮
2. on_sync_friend_nick() 从 Tox 获取真实昵称
3. 更新输入框显示
4. 用户点击 "保存" → 覆盖本地昵称
5. 或者用户不保存 → 本地昵称不变
```

---

## 🔄 与定时刷新的集成

### update_friend_list() 流程

```c
static void update_friend_list(MainWindow* win) {
    // 1. 保存当前选中的好友公钥
    gchar* selected_public_key = NULL;
    if (gtk_tree_selection_get_selected(...)) {
        gtk_tree_model_get(..., 3, &selected_public_key, -1);
    }
    
    // 2. 清空列表
    gtk_list_store_clear(store);
    
    // 3. 从 Tox 获取好友列表
    ToxicFriendInfo *friends = toxic_integration_get_friends(...);
    
    // 4. 添加好友（使用本地昵称）
    for (int i = 0; i < count; i++) {
        friend_list_add(win, 
                        friends[i].name,        // Tox 昵称
                        friends[i].public_key,   // 公钥
                        friends[i].online);      // 在线状态
    }
    
    // 5. 恢复选择状态
    if (selected_public_key) {
        // ... 恢复选中 ...
    }
}
```

### friend_list_add() 优先级

```c
static void friend_list_add(...) {
    // 1. 查找本地昵称
    const char* display_name = g_hash_table_lookup(
        win->friend_local_nicks, public_key);
    
    // 2. 如果没有本地昵称，使用 Tox 昵称
    if (!display_name || strlen(display_name) == 0) {
        display_name = (name && strlen(name) > 0) ? name : public_key;
    }
    
    // 3. 添加到列表
    gtk_list_store_set(store, &iter, 1, display_name, ...);
}
```

---

## 📝 内存管理

### 插入时
```c
g_hash_table_insert(win->friend_local_nicks, 
                    g_strdup(public_key),   // 自动复制
                    g_strdup(new_nick));    // 自动复制
```

### 查找时
```c
const char* nick = g_hash_table_lookup(
    win->friend_local_nicks, public_key);
// 返回值由哈希表管理，不要手动释放
```

### 销毁时
```c
g_hash_table_destroy(win->friend_local_nicks);
// 自动释放所有 Key 和 Value（通过 g_free）
```

---

## 🎯 优势

| 特性 | 说明 |
|------|------|
| **O(1) 查找** | 哈希表查找时间复杂度为常数 |
| **自动去重** | 插入相同 Key 会自动覆盖旧值 |
| **内存安全** | GHashTable 自动管理内存 |
| **简单易用** | GLib 标准库，API 简洁 |
| **不影响现有逻辑** | 只在 friend_list_add 中增加查找 |

---

## 🔮 未来扩展

### 持久化存储
```c
// 保存到文件（程序退出时）
save_local_nicks_to_file(win->friend_local_nicks, 
                         "~/.config/toxic-gtk/local_nicks.json");

// 从文件加载（程序启动时）
win->friend_local_nicks = load_local_nicks_from_file(
    "~/.config/toxic-gtk/local_nicks.json");
```

### 批量操作
```c
// 导出所有本地昵称
void export_local_nicks(MainWindow* win);

// 导入本地昵称
void import_local_nicks(MainWindow* win, const char* file_path);
```

### 昵称管理界面
```
设置 → 昵称管理
┌─────────────────────────────┐
│ 好友昵称列表                 │
├─────────────────────────────┤
│ 7883...  →  张三  [编辑] [删除] │
│ 4579...  →  李四  [编辑] [删除] │
│ ...                         │
└─────────────────────────────┘
[添加] [导出] [导入]
```

---

## ✅ 测试检查清单

- [x] 保存昵称到哈希表
- [x] 刷新时使用本地昵称
- [x] 哈希表正确初始化
- [x] 哈希表正确释放
- [x] 无内存泄漏
- [ ] 持久化存储（待实现）
- [ ] 昵称管理界面（待实现）

---

**文档版本**: v1.0  
**创建时间**: 2026-03-15  
**状态**: ✅ 已实现
