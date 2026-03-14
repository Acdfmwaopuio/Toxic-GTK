/**
 * @file group_chat.c
 * @brief libtoxic 群组聊天实现
 * 
 * 参考 toxic/src/groupchats.c 简化实现
 */

#include "libtoxic/group_chat.h"
#include "libtoxic/misc_tools.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 * @brief 创建群组聊天管理器
 */
GroupChatManager *group_chat_manager_new(size_t capacity) {
    GroupChatManager *manager = (GroupChatManager *)calloc(1, sizeof(GroupChatManager));
    if (!manager) {
        return NULL;
    }
    
    manager->groups = (GroupChat *)calloc(capacity, sizeof(GroupChat));
    if (!manager->groups) {
        free(manager);
        return NULL;
    }
    
    manager->capacity = capacity;
    manager->count = 0;
    
    return manager;
}

/**
 * @brief 释放群组聊天管理器
 */
void group_chat_manager_free(GroupChatManager *manager) {
    if (!manager) {
        return;
    }
    
    free(manager->groups);
    free(manager);
}

/**
 * @brief 查找空闲的群组槽位
 */
static int find_free_group_slot(GroupChatManager *manager) {
    for (size_t i = 0; i < manager->capacity; i++) {
        if (!manager->groups[i].active) {
            return (int)i;
        }
    }
    return -1;
}

/**
 * @brief 创建新群组
 */
int group_chat_create(GroupChatManager *manager, Tox *tox, Tox_Conference_Type type) {
    if (!manager || !tox) {
        return -1;
    }
    
    int idx = find_free_group_slot(manager);
    if (idx < 0) {
        return -2;  // 群组数量已达上限
    }
    
    // 创建 Tox 群组
    Tox_Err_Conference_New err;
    uint32_t group_number = tox_conference_new(tox, &err);
    
    if (err != TOX_ERR_CONFERENCE_NEW_OK) {
        return -3;
    }
    
    // 初始化群组结构
    GroupChat *group = &manager->groups[idx];
    memset(group, 0, sizeof(GroupChat));
    
    group->group_number = group_number;
    group->active = true;
    group->type = type;
    group->peer_count = 1;  // 创建者自己
    group->created_time = toxic_get_time();
    
    // 设置默认名称
    snprintf(group->name, sizeof(group->name), "Group %u", group_number);
    group->name_length = strlen(group->name);
    
    manager->count++;
    
    return (int)group_number;
}

/**
 * @brief 加入群组
 */
int group_chat_join(GroupChatManager *manager, Tox *tox, uint32_t friend_number,
                    const uint8_t *cookie, size_t cookie_length) {
    if (!manager || !tox || !cookie) {
        return -1;
    }
    
    int idx = find_free_group_slot(manager);
    if (idx < 0) {
        return -2;
    }
    
    // 加入 Tox 群组
    Tox_Err_Conference_Join err;
    uint32_t group_number = tox_conference_join(tox, friend_number, cookie, cookie_length, &err);
    
    if (err != TOX_ERR_CONFERENCE_JOIN_OK) {
        return -3;
    }
    
    // 初始化群组结构
    GroupChat *group = &manager->groups[idx];
    memset(group, 0, sizeof(GroupChat));
    
    group->group_number = group_number;
    group->active = true;
    group->type = TOX_CONFERENCE_TYPE_TEXT;  // 默认文本群组
    group->created_time = toxic_get_time();
    
    manager->count++;
    
    return (int)group_number;
}

/**
 * @brief 离开群组
 */
int group_chat_leave(GroupChatManager *manager, Tox *tox, uint32_t group_number) {
    if (!manager || !tox) {
        return -1;
    }
    
    // 查找群组
    GroupChat *group = group_chat_get(manager, group_number);
    if (!group) {
        return -2;
    }
    
    // 离开 Tox 群组
    Tox_Err_Conference_Delete err;
    tox_conference_delete(tox, group_number, &err);
    
    // 清空群组结构
    memset(group, 0, sizeof(GroupChat));
    manager->count--;
    
    return 0;
}

/**
 * @brief 邀请好友加入群组
 */
int group_chat_invite(GroupChatManager *manager, Tox *tox, uint32_t group_number,
                      uint32_t friend_number) {
    if (!manager || !tox) {
        return -1;
    }
    
    GroupChat *group = group_chat_get(manager, group_number);
    if (!group) {
        return -2;
    }
    
    Tox_Err_Conference_Invite err;
    tox_conference_invite(tox, friend_number, group_number, &err);
    
    if (err != TOX_ERR_CONFERENCE_INVITE_OK) {
        return -3;
    }
    
    return 0;
}

/**
 * @brief 发送群组消息
 */
int group_chat_send_message(GroupChatManager *manager, Tox *tox, uint32_t group_number,
                            const char *message) {
    if (!manager || !tox || !message) {
        return -1;
    }
    
    GroupChat *group = group_chat_get(manager, group_number);
    if (!group) {
        return -2;
    }
    
    Tox_Err_Conference_Send_Message err;
    tox_conference_send_message(tox, group_number, TOX_MESSAGE_TYPE_NORMAL,
                                 (const uint8_t *)message, strlen(message), &err);
    
    if (err != TOX_ERR_CONFERENCE_SEND_MESSAGE_OK) {
        return -3;
    }
    
    group->last_message_time = toxic_get_time();
    
    return 0;
}

/**
 * @brief 获取群组指针
 */
GroupChat *group_chat_get(GroupChatManager *manager, uint32_t group_number) {
    if (!manager) {
        return NULL;
    }
    
    for (size_t i = 0; i < manager->capacity; i++) {
        if (manager->groups[i].active && 
            manager->groups[i].group_number == group_number) {
            return &manager->groups[i];
        }
    }
    
    return NULL;
}

/**
 * @brief 获取群组数量
 */
size_t group_chat_count(GroupChatManager *manager) {
    if (!manager) {
        return 0;
    }
    return manager->count;
}

/**
 * @brief 更新群组成员列表
 */
int group_chat_update_peers(GroupChatManager *manager, Tox *tox, uint32_t group_number) {
    if (!manager || !tox) {
        return -1;
    }
    
    GroupChat *group = group_chat_get(manager, group_number);
    if (!group) {
        return -2;
    }
    
    // 获取成员数量
    Tox_Err_Conference_Peer_Query err;
    size_t peer_count = tox_conference_peer_count(tox, group_number, &err);
    
    if (err != TOX_ERR_CONFERENCE_PEER_QUERY_OK) {
        return -3;
    }
    
    if (peer_count > MAX_GROUP_PEERS) {
        peer_count = MAX_GROUP_PEERS;
    }
    
    group->peer_count = peer_count;
    
    // 获取成员信息
    for (size_t i = 0; i < peer_count; i++) {
        GroupPeer *peer = &group->peers[i];
        
        // 获取公钥
        tox_conference_peer_get_public_key(tox, group_number, i, peer->public_key, &err);
        
        // 获取昵称
        err = TOX_ERR_CONFERENCE_PEER_QUERY_OK;
        size_t name_len = tox_conference_peer_get_name_size(tox, group_number, i, &err);
        
        if (err == TOX_ERR_CONFERENCE_PEER_QUERY_OK && name_len > 0) {
            if (name_len >= sizeof(peer->name)) {
                name_len = sizeof(peer->name) - 1;
            }
            tox_conference_peer_get_name(tox, group_number, i, (uint8_t *)peer->name, &err);
            peer->name[name_len] = '\0';
            peer->name_length = (uint16_t)name_len;
        }
        
        peer->active = true;
        peer->last_active = toxic_get_time();
    }
    
    return 0;
}
