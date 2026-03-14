/**
 * @file group_chat.h
 * @brief libtoxic 群组聊天
 * 
 * 参考 toxic/src/groupchats.h 简化实现
 */

#ifndef TOXIC_GROUP_CHAT_H
#define TOXIC_GROUP_CHAT_H

#include <tox/tox.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_GROUP_PEERS 100

/**
 * @brief 群组成员状态
 */
typedef struct {
    /// 公钥
    uint8_t public_key[TOX_PUBLIC_KEY_SIZE];
    
    /// 昵称
    char name[TOX_MAX_NAME_LENGTH + 1];
    
    /// 昵称长度
    uint16_t name_length;
    
    /// 是否在线
    bool active;
    
    /// 最后活跃时间
    time_t last_active;
    
} GroupPeer;

/**
 * @brief 群组聊天结构
 */
typedef struct {
    /// 群组编号
    uint32_t group_number;
    
    /// 是否激活
    bool active;
    
    /// 群组类型
    Tox_Conference_Type type;
    
    /// 成员列表
    GroupPeer peers[MAX_GROUP_PEERS];
    
    /// 成员数量
    size_t peer_count;
    
    /// 群组名称
    char name[TOX_MAX_NAME_LENGTH + 1];
    
    /// 群组名称长度
    uint16_t name_length;
    
    /// 创建时间
    time_t created_time;
    
    /// 最后消息时间
    time_t last_message_time;
    
} GroupChat;

/**
 * @brief 群组聊天管理器
 */
typedef struct {
    /// 群组列表
    GroupChat *groups;
    
    /// 群组数量
    size_t count;
    
    /// 最大群组数
    size_t capacity;
    
} GroupChatManager;

/**
 * @brief 创建群组聊天管理器
 */
GroupChatManager *group_chat_manager_new(size_t capacity);

/**
 * @brief 释放群组聊天管理器
 */
void group_chat_manager_free(GroupChatManager *manager);

/**
 * @brief 创建新群组
 */
int group_chat_create(GroupChatManager *manager, Tox *tox, Tox_Conference_Type type);

/**
 * @brief 加入群组
 */
int group_chat_join(GroupChatManager *manager, Tox *tox, uint32_t friend_number,
                    const uint8_t *cookie, size_t cookie_length);

/**
 * @brief 离开群组
 */
int group_chat_leave(GroupChatManager *manager, Tox *tox, uint32_t group_number);

/**
 * @brief 邀请好友加入群组
 */
int group_chat_invite(GroupChatManager *manager, Tox *tox, uint32_t group_number,
                      uint32_t friend_number);

/**
 * @brief 发送群组消息
 */
int group_chat_send_message(GroupChatManager *manager, Tox *tox, uint32_t group_number,
                            const char *message);

/**
 * @brief 获取群组指针
 */
GroupChat *group_chat_get(GroupChatManager *manager, uint32_t group_number);

/**
 * @brief 获取群组数量
 */
size_t group_chat_count(GroupChatManager *manager);

/**
 * @brief 更新群组成员列表
 */
int group_chat_update_peers(GroupChatManager *manager, Tox *tox, uint32_t group_number);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_GROUP_CHAT_H
