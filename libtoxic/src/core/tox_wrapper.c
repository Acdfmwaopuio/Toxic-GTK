/**
 * @file tox_wrapper.c
 * @brief libtoxic Tox API 包装层
 * 
 * 提供更高级的 Tox API 封装，简化使用。
 */

#include "libtoxic/instance.h"
#include "libtoxic/misc_tools.h"
#include "libtoxic/friendlist.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief 添加好友
 */
int toxic_friend_add(ToxicInstance *instance, const char *tox_id, const char *message) {
    if (!instance || !instance->tox || !tox_id) {
        return -1;
    }
    
    // 解析 Tox ID
    uint8_t pk[TOX_PUBLIC_KEY_SIZE];
    if (toxic_parse_id(tox_id, pk) != 0) {
        return -1;
    }
    
    // 添加好友
    Tox_Err_Friend_Add err;
    const char *msg = message ? message : "Please add me as a friend";
    uint32_t friend_num = tox_friend_add(instance->tox, 
                                          pk,
                                          (const uint8_t *)msg, 
                                          strlen(msg),
                                          &err);
    
    if (err != TOX_ERR_FRIEND_ADD_OK) {
        return -1;
    }
    
    // 添加到好友列表
    friendlist_add(instance->friends, friend_num, pk);
    
    return (int)friend_num;
}

/**
 * @brief 删除好友
 */
int toxic_friend_delete(ToxicInstance *instance, uint32_t friend_number) {
    if (!instance || !instance->tox) {
        return -1;
    }
    
    Tox_Err_Friend_Delete err;
    bool ret = tox_friend_delete(instance->tox, friend_number, &err);
    
    // 从好友列表中删除
    if (ret) {
        friendlist_remove(instance->friends, friend_number);
    }
    
    return ret ? 0 : -1;
}

/**
 * @brief 获取好友数量
 */
size_t toxic_friend_count(ToxicInstance *instance) {
    if (!instance || !instance->tox) {
        return 0;
    }
    return tox_self_get_friend_list_size(instance->tox);
}

/**
 * @brief 获取好友列表
 * 
 * @param instance 实例指针
 * @param buffer 输出缓冲区（uint32_t 数组）
 * @param bufsize 缓冲区大小（元素个数）
 * @return 实际好友数量
 */
size_t toxic_friend_get_list(ToxicInstance *instance, uint32_t *buffer, size_t bufsize) {
    if (!instance || !instance->tox || !buffer) {
        return 0;
    }
    
    size_t count = tox_self_get_friend_list_size(instance->tox);
    if (count > bufsize) {
        count = bufsize;
    }
    
    tox_self_get_friend_list(instance->tox, buffer);
    
    return count;
}

/**
 * @brief 发送消息
 */
int toxic_friend_send_message(ToxicInstance *instance, uint32_t friend_number, 
                               const char *message) {
    if (!instance || !instance->tox || !message) {
        return -1;
    }
    
    Tox_Err_Friend_Send_Message err;
    tox_friend_send_message(instance->tox,
                             friend_number,
                             TOX_MESSAGE_TYPE_NORMAL,
                             (const uint8_t *)message,
                             strlen(message),
                             &err);
    
    if (err != TOX_ERR_FRIEND_SEND_MESSAGE_OK) {
        return -1;
    }
    
    return 0;
}

/**
 * @brief 获取好友 Tox ID
 */
int toxic_friend_get_pk(ToxicInstance *instance, uint32_t friend_number, 
                        uint8_t *pk, size_t pk_size) {
    if (!instance || !instance->tox || !pk) {
        return -1;
    }
    
    if (pk_size < TOX_PUBLIC_KEY_SIZE) {
        return -1;
    }
    
    Tox_Err_Friend_Get_Public_Key err;
    tox_friend_get_public_key(instance->tox, friend_number, pk, &err);
    
    if (err != TOX_ERR_FRIEND_GET_PUBLIC_KEY_OK) {
        return -1;
    }
    
    return 0;
}

/**
 * @brief 获取好友昵称
 */
int toxic_friend_get_nick(ToxicInstance *instance, uint32_t friend_number,
                          char *buffer, size_t bufsize) {
    if (!instance || !instance->tox || !buffer) {
        return -1;
    }
    
    Tox_Err_Friend_Query err;
    size_t size = tox_friend_get_name_size(instance->tox, friend_number, &err);
    if (err != TOX_ERR_FRIEND_QUERY_OK) {
        return -1;
    }
    
    if (size >= bufsize) {
        size = bufsize - 1;
    }
    
    tox_friend_get_name(instance->tox, friend_number, (uint8_t *)buffer, &err);
    
    if (err != TOX_ERR_FRIEND_QUERY_OK) {
        return -1;
    }
    
    buffer[size] = '\0';
    return 0;
}

/**
 * @brief 获取好友连接状态
 */
int toxic_friend_get_connection_status(ToxicInstance *instance, uint32_t friend_number) {
    if (!instance || !instance->tox) {
        return -1;
    }
    
    Tox_Err_Friend_Query err;
    Tox_Connection status = tox_friend_get_connection_status(instance->tox, friend_number, &err);
    
    if (err != TOX_ERR_FRIEND_QUERY_OK) {
        return -1;
    }
    
    return (int)status;
}

/**
 * @brief 获取好友用户状态
 */
int toxic_friend_get_status(ToxicInstance *instance, uint32_t friend_number) {
    if (!instance || !instance->tox) {
        return -1;
    }
    
    Tox_Err_Friend_Query err;
    Tox_User_Status status = tox_friend_get_status(instance->tox, friend_number, &err);
    
    if (err != TOX_ERR_FRIEND_QUERY_OK) {
        return -1;
    }
    
    return (int)status;
}

/**
 * @brief 检查好友是否存在
 */
bool toxic_friend_exists(ToxicInstance *instance, uint32_t friend_number) {
    if (!instance || !instance->tox) {
        return false;
    }
    return tox_friend_exists(instance->tox, friend_number);
}
