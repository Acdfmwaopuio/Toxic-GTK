/**
 * @file friendlist.c
 * @brief libtoxic 好友列表管理实现
 * 
 * 参考 toxic/src/friendlist.c 简化实现（移除 UI 依赖）
 */

#include "libtoxic/friendlist.h"
#include "libtoxic/misc_tools.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 * @brief 创建好友列表
 */
FriendList *friendlist_new(size_t initial_capacity) {
    if (initial_capacity == 0) {
        initial_capacity = 16;  // 默认容量
    }
    
    FriendList *list = (FriendList *)calloc(1, sizeof(FriendList));
    if (!list) {
        return NULL;
    }
    
    list->friends = (ToxicFriend *)calloc(initial_capacity, sizeof(ToxicFriend));
    if (!list->friends) {
        free(list);
        return NULL;
    }
    
    list->capacity = initial_capacity;
    list->count = 0;
    list->online_count = 0;
    
    return list;
}

/**
 * @brief 释放好友列表
 */
void friendlist_free(FriendList *list) {
    if (!list) {
        return;
    }
    
    if (list->friends) {
        free(list->friends);
    }
    
    free(list);
}

/**
 * @brief 扩容好友列表
 */
static int friendlist_expand(FriendList *list) {
    size_t new_capacity = list->capacity * 2;
    ToxicFriend *new_friends = (ToxicFriend *)realloc(list->friends, 
                                                        new_capacity * sizeof(ToxicFriend));
    if (!new_friends) {
        return -1;
    }
    
    list->friends = new_friends;
    list->capacity = new_capacity;
    
    // 初始化新空间
    for (size_t i = list->count; i < new_capacity; i++) {
        memset(&list->friends[i], 0, sizeof(ToxicFriend));
        list->friends[i].active = false;
    }
    
    return 0;
}

/**
 * @brief 添加好友到列表
 */
int friendlist_add(FriendList *list, uint32_t friend_number, const uint8_t *public_key) {
    if (!list || !public_key) {
        return -1;
    }
    
    // 检查是否已存在
    for (size_t i = 0; i < list->count; i++) {
        if (list->friends[i].active && 
            list->friends[i].friend_number == friend_number) {
            return 0;  // 已存在
        }
    }
    
    // 容量不足时扩容
    if (list->count >= list->capacity) {
        if (friendlist_expand(list) != 0) {
            return -1;
        }
    }
    
    // 找到空闲位置
    size_t idx = list->count;
    for (size_t i = 0; i < list->capacity; i++) {
        if (!list->friends[i].active) {
            idx = i;
            break;
        }
    }
    
    // 初始化好友数据
    ToxicFriend *friend = &list->friends[idx];
    memset(friend, 0, sizeof(ToxicFriend));
    
    friend->friend_number = friend_number;
    memcpy(friend->public_key, public_key, TOX_PUBLIC_KEY_SIZE);
    friend->active = true;
    friend->connection_status = TOX_CONNECTION_NONE;
    friend->user_status = TOX_USER_STATUS_NONE;
    friend->added_time = toxic_get_time();
    friend->last_online = 0;
    
    list->count++;
    
    return 0;
}

/**
 * @brief 从列表中删除好友
 */
int friendlist_remove(FriendList *list, uint32_t friend_number) {
    if (!list) {
        return -1;
    }
    
    for (size_t i = 0; i < list->count; i++) {
        if (list->friends[i].active && 
            list->friends[i].friend_number == friend_number) {
            
            // 标记为非激活
            list->friends[i].active = false;
            
            // 清空数据
            memset(&list->friends[i], 0, sizeof(ToxicFriend));
            
            list->count--;
            
            // 更新在线计数
            if (list->online_count > 0) {
                list->online_count--;
            }
            
            return 0;
        }
    }
    
    return -1;  // 未找到
}

/**
 * @brief 获取好友指针
 */
ToxicFriend *friendlist_get(FriendList *list, uint32_t friend_number) {
    if (!list) {
        return NULL;
    }
    
    for (size_t i = 0; i < list->count; i++) {
        if (list->friends[i].active && 
            list->friends[i].friend_number == friend_number) {
            return &list->friends[i];
        }
    }
    
    return NULL;
}

/**
 * @brief 更新好友连接状态
 */
void friendlist_update_connection(FriendList *list, uint32_t friend_number, 
                                   Tox_Connection status) {
    if (!list) {
        return;
    }
    
    ToxicFriend *friend = friendlist_get(list, friend_number);
    if (!friend) {
        return;
    }
    
    // 更新在线计数
    if (friend->connection_status == TOX_CONNECTION_NONE && 
        status != TOX_CONNECTION_NONE) {
        list->online_count++;
        friend->last_online = toxic_get_time();
    } else if (friend->connection_status != TOX_CONNECTION_NONE && 
               status == TOX_CONNECTION_NONE) {
        if (list->online_count > 0) {
            list->online_count--;
        }
    }
    
    friend->connection_status = status;
}

/**
 * @brief 更新好友用户状态
 */
void friendlist_update_status(FriendList *list, uint32_t friend_number, 
                               Tox_User_Status status) {
    if (!list) {
        return;
    }
    
    ToxicFriend *friend = friendlist_get(list, friend_number);
    if (!friend) {
        return;
    }
    
    friend->user_status = status;
}

/**
 * @brief 更新好友昵称
 */
void friendlist_update_name(FriendList *list, uint32_t friend_number,
                             const char *name, size_t length) {
    if (!list || !name) {
        return;
    }
    
    ToxicFriend *friend = friendlist_get(list, friend_number);
    if (!friend) {
        return;
    }
    
    if (length >= sizeof(friend->name)) {
        length = sizeof(friend->name) - 1;
    }
    
    memcpy(friend->name, name, length);
    friend->name[length] = '\0';
    friend->name_length = (uint16_t)length;
}

/**
 * @brief 更新好友状态消息
 */
void friendlist_update_status_message(FriendList *list, uint32_t friend_number,
                                       const char *message, size_t length) {
    if (!list || !message) {
        return;
    }
    
    ToxicFriend *friend = friendlist_get(list, friend_number);
    if (!friend) {
        return;
    }
    
    if (length >= sizeof(friend->status_message)) {
        length = sizeof(friend->status_message) - 1;
    }
    
    memcpy(friend->status_message, message, length);
    friend->status_message[length] = '\0';
    friend->status_message_length = length;
}

/**
 * @brief 获取好友数量
 */
size_t friendlist_count(FriendList *list) {
    if (!list) {
        return 0;
    }
    return list->count;
}

/**
 * @brief 获取在线好友数量
 */
size_t friendlist_online_count(FriendList *list) {
    if (!list) {
        return 0;
    }
    return list->online_count;
}

/**
 * @brief 遍历好友列表
 */
void friendlist_foreach(FriendList *list, FriendListCallback callback, void *user_data) {
    if (!list || !callback) {
        return;
    }
    
    for (size_t i = 0; i < list->count; i++) {
        if (list->friends[i].active) {
            if (!callback(&list->friends[i], user_data)) {
                break;  // 回调返回 false 时停止遍历
            }
        }
    }
}
