/**
 * @file friendlist.h
 * @brief libtoxic 好友列表管理
 * 
 * 参考 toxic/src/friendlist.h 简化实现
 */

#ifndef TOXIC_FRIENDLIST_H
#define TOXIC_FRIENDLIST_H

#include <tox/tox.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 好友数据结构
 */
typedef struct {
    /// 昵称
    char name[TOX_MAX_NAME_LENGTH + 1];
    
    /// 昵称长度
    uint16_t name_length;
    
    /// 状态消息
    char status_message[TOX_MAX_STATUS_MESSAGE_LENGTH + 1];
    
    /// 状态消息长度
    size_t status_message_length;
    
    /// 公钥
    uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
    
    /// 好友编号
    uint32_t friend_number;
    
    /// 是否激活
    bool active;
    
    /// 连接状态
    Tox_Connection connection_status;
    
    /// 用户状态（在线/离开/忙碌）
    Tox_User_Status user_status;
    
    /// 是否正在输入
    bool is_typing;
    
    /// 最后在线时间
    time_t last_online;
    
    /// 添加到好友列表的时间
    time_t added_time;
    
} ToxicFriend;

/**
 * @brief 好友列表结构
 */
typedef struct {
    /// 好友数组
    ToxicFriend *friends;
    
    /// 好友数量
    size_t count;
    
    /// 在线好友数量
    size_t online_count;
    
    /// 最大容量
    size_t capacity;
    
} FriendList;

/**
 * @brief 创建好友列表
 * 
 * @param initial_capacity 初始容量
 * @return 好友列表指针，失败返回 NULL
 */
FriendList *friendlist_new(size_t initial_capacity);

/**
 * @brief 释放好友列表
 * 
 * @param list 好友列表指针
 */
void friendlist_free(FriendList *list);

/**
 * @brief 添加好友到列表
 * 
 * @param list 好友列表
 * @param friend_number 好友编号
 * @param public_key 公钥
 * @return 0 成功，-1 失败
 */
int friendlist_add(FriendList *list, uint32_t friend_number, const uint8_t *public_key);

/**
 * @brief 从列表中删除好友
 * 
 * @param list 好友列表
 * @param friend_number 好友编号
 * @return 0 成功，-1 失败
 */
int friendlist_remove(FriendList *list, uint32_t friend_number);

/**
 * @brief 获取好友指针
 * 
 * @param list 好友列表
 * @param friend_number 好友编号
 * @return 好友指针，不存在返回 NULL
 */
ToxicFriend *friendlist_get(FriendList *list, uint32_t friend_number);

/**
 * @brief 更新好友连接状态
 * 
 * @param list 好友列表
 * @param friend_number 好友编号
 * @param status 连接状态
 */
void friendlist_update_connection(FriendList *list, uint32_t friend_number, 
                                   Tox_Connection status);

/**
 * @brief 更新好友用户状态
 * 
 * @param list 好友列表
 * @param friend_number 好友编号
 * @param status 用户状态
 */
void friendlist_update_status(FriendList *list, uint32_t friend_number, 
                               Tox_User_Status status);

/**
 * @brief 更新好友昵称
 * 
 * @param list 好友列表
 * @param friend_number 好友编号
 * @param name 新昵称
 * @param length 昵称长度
 */
void friendlist_update_name(FriendList *list, uint32_t friend_number,
                             const char *name, size_t length);

/**
 * @brief 更新好友状态消息
 * 
 * @param list 好友列表
 * @param friend_number 好友编号
 * @param message 新状态消息
 * @param length 消息长度
 */
void friendlist_update_status_message(FriendList *list, uint32_t friend_number,
                                       const char *message, size_t length);

/**
 * @brief 获取好友数量
 * 
 * @param list 好友列表
 * @return 好友数量
 */
size_t friendlist_count(FriendList *list);

/**
 * @brief 获取在线好友数量
 * 
 * @param list 好友列表
 * @return 在线好友数量
 */
size_t friendlist_online_count(FriendList *list);

/**
 * @brief 遍历好友列表
 * 
 * @param list 好友列表
 * @param callback 回调函数（返回 false 停止遍历）
 * @param user_data 用户数据
 */
typedef bool (*FriendListCallback)(ToxicFriend *friend, void *user_data);
void friendlist_foreach(FriendList *list, FriendListCallback callback, void *user_data);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_FRIENDLIST_H
