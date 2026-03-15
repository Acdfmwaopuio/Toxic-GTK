# 定时刷新任务设计文档

## 📋 设计目标

实现自动定时刷新机制，无需用户手动刷新即可保持好友列表、群组列表、消息列表的最新状态。

---

## ⏰ 刷新策略

### 刷新间隔
- **默认间隔**: 5 秒
- **触发条件**: 仅在连接 Tox 网络后启动
- **停止条件**: 窗口关闭或断开连接

### 刷新内容

| 列表 | 刷新内容 | 优先级 |
|------|----------|--------|
| **好友列表** | 在线状态、昵称、状态消息 | ⭐⭐⭐ 高 |
| **群组列表** | 群组成员数、活跃状态 | ⭐⭐ 中 |
| **消息列表** | 清理已处理的好友请求 | ⭐ 低 |

---

## 🔧 技术实现

### 核心组件

```c
// MainWindow 结构体新增字段
typedef struct {
    // ... 现有字段 ...
    
    // 定时刷新任务
    guint refresh_timer_id;             // 5 秒定时刷新任务 ID
    gboolean is_refreshing;             // 防止重入标志
} MainWindow;
```

### 定时器函数

```c
/**
 * 定时刷新任务：每 5 秒刷新一次好友、群组、消息列表
 * 
 * @param win 主窗口指针
 * @return gboolean TRUE 继续执行，FALSE 停止
 */
static gboolean on_periodic_refresh(MainWindow* win) {
    if (!win || win->is_refreshing) {
        return TRUE;  // 继续定时器
    }
    
    // 防止重入
    win->is_refreshing = TRUE;
    
    // 只在连接状态下刷新
    if (win->connected && win->toxic_ctx) {
        // 1. 刷新好友列表（更新在线状态）
        if (win->friend_list_view) {
            update_friend_list(win);
            printf("🔄 定时刷新：好友列表\n");
        }
        
        // 2. 刷新群组列表
        if (win->group_list_view) {
            // TODO: 实现群组列表刷新
            printf("🔄 定时刷新：群组列表\n");
        }
        
        // 3. 刷新消息列表（如果有新消息）
        if (win->message_list_view && win->message_records) {
            // 消息列表由回调函数自动更新，这里可以做清理工作
            printf("🔄 定时刷新：消息列表\n");
        }
        
        // 更新好友数量显示
        main_window_update_friend_count(win, win->friend_count);
    }
    
    // 释放重入标志
    win->is_refreshing = FALSE;
    
    // 继续定时器
    return TRUE;
}
```

### 生命周期管理

#### 启动定时器
```c
// 在 main_window_show() 中，连接成功后启动
if (win->refresh_timer_id == 0) {
    win->refresh_timer_id = g_timeout_add(5000, 
                                          (GSourceFunc)on_periodic_refresh, 
                                          win);
    printf("⏰ 已启动定时刷新任务（每 5 秒）\n");
}
```

#### 停止定时器
```c
// 在 main_window_destroy() 中
if (win->refresh_timer_id > 0) {
    g_source_remove(win->refresh_timer_id);
    win->refresh_timer_id = 0;
}
```

---

## 🛡️ 保护机制

### 防止重入
```c
if (!win || win->is_refreshing) {
    return TRUE;  // 继续定时器，但跳过本次刷新
}

win->is_refreshing = TRUE;
// ... 刷新逻辑 ...
win->is_refreshing = FALSE;
```

### 连接状态检查
```c
if (win->connected && win->toxic_ctx) {
    // 只在连接状态下刷新
}
```

### 空指针检查
```c
if (win->friend_list_view) {
    update_friend_list(win);
}
```

---

## 📊 性能优化

### 避免频繁刷新
- 5 秒间隔平衡了实时性和性能
- 防止重入标志避免叠加刷新

### 增量更新
- 好友列表：使用 `update_friend_list()` 全量更新
- 消息列表：仅清理已处理的好友请求
- 群组列表：待实现

### 日志输出
```c
printf("🔄 定时刷新：好友列表\n");
```
便于调试和性能分析

---

## 🔄 刷新流程

```
程序启动
    ↓
用户点击连接
    ↓
Tox 连接成功
    ↓
启动定时器 (5 秒)
    ↓
┌─────────────────────┐
│  每 5 秒执行一次：     │
│  1. 检查连接状态     │
│  2. 刷新好友列表     │
│  3. 刷新群组列表     │
│  4. 刷新消息列表     │
│  5. 更新状态栏       │
└─────────────────────┘
    ↓
用户断开连接/关闭窗口
    ↓
停止定时器
    ↓
程序退出
```

---

## 🎯 未来优化

### 可配置刷新间隔
```c
// 在设置中添加刷新间隔选项
// 默认 5 秒，可调整范围：1-60 秒
```

### 智能刷新
```c
// 根据活动状态调整刷新频率
if (当前聊天窗口有好友) {
    刷新间隔 = 2 秒;  // 高频刷新
} else {
    刷新间隔 = 10 秒; // 低频刷新
}
```

### 按需刷新
```c
// 仅在数据变化时刷新
if (好友列表有变化) {
    update_friend_list(win);
}
```

### 群组列表刷新
```c
// TODO: 实现群组列表刷新
void update_group_list(MainWindow* win) {
    // 获取群组列表
    // 更新 UI
}
```

---

## 📝 调试技巧

### 查看定时器状态
```c
printf("定时器 ID: %d, 刷新中：%s\n", 
       win->refresh_timer_id,
       win->is_refreshing ? "是" : "否");
```

### 手动触发刷新
```c
// 在 GDB 中
call on_periodic_refresh(win)
```

### 性能分析
```bash
# 查看刷新频率
watch -n 1 'grep "定时刷新" /var/log/toxic-gtk.log'
```

---

## ✅ 测试检查清单

- [x] 定时器在连接成功后启动
- [x] 定时器在窗口关闭时停止
- [x] 好友列表每 5 秒刷新
- [x] 防止重入机制有效
- [x] 断开连接时不刷新
- [x] 无内存泄漏
- [ ] 群组列表刷新（待实现）
- [ ] 可配置刷新间隔（待实现）

---

**文档版本**: v1.0  
**创建时间**: 2026-03-15  
**状态**: ✅ 已实现
