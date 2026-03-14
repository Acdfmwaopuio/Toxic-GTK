/**
 * @file friends.h
 * @brief libtoxic 好友管理 API
 */

#ifndef TOXIC_FRIENDS_H
#define TOXIC_FRIENDS_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// 前向声明
typedef struct ToxicInstance ToxicInstance;

/**
 * @brief 添加好友
 * 
 * @param instance 实例指针
 * @param tox_id 好友 Tox ID（十六进制字符串）
 * @param message 好友请求消息
 * @return 好友编号（>=0）成功，-1 失败
 */
int toxic_friend_add(ToxicInstance *instance, const char *tox_id, const char *message);

/**
 * @brief 删除好友
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @return 0 成功，-1 失败
 */
int toxic_friend_delete(ToxicInstance *instance, uint32_t friend_number);

/**
 * @brief 获取好友数量
 * 
 * @param instance 实例指针
 * @return 好友数量
 */
size_t toxic_friend_count(ToxicInstance *instance);

/**
 * @brief 获取好友列表
 * 
 * @param instance 实例指针
 * @param buffer 输出缓冲区（uint32_t 数组）
 * @param bufsize 缓冲区大小（元素个数）
 * @return 实际好友数量
 */
size_t toxic_friend_get_list(ToxicInstance *instance, uint32_t *buffer, size_t bufsize);

/**
 * @brief 发送消息
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param message 消息内容
 * @return 0 成功，-1 失败
 */
int toxic_friend_send_message(ToxicInstance *instance, uint32_t friend_number, 
                               const char *message);

/**
 * @brief 获取好友公钥
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param pk 输出缓冲区（TOX_PUBLIC_KEY_SIZE 字节）
 * @param pk_size 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_friend_get_pk(ToxicInstance *instance, uint32_t friend_number, 
                        uint8_t *pk, size_t pk_size);

/**
 * @brief 获取好友昵称
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_friend_get_nick(ToxicInstance *instance, uint32_t friend_number,
                          char *buffer, size_t bufsize);

/**
 * @brief 获取好友连接状态
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @return 连接状态（0=断开，1=TCP, 2=UDP），-1 错误
 */
int toxic_friend_get_connection_status(ToxicInstance *instance, uint32_t friend_number);

/**
 * @brief 获取好友用户状态
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @return 用户状态（0=离线，1=在线，2=离开，3=忙碌），-1 错误
 */
int toxic_friend_get_status(ToxicInstance *instance, uint32_t friend_number);

/**
 * @brief 检查好友是否存在
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @return true 存在
 */
bool toxic_friend_exists(ToxicInstance *instance, uint32_t friend_number);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_FRIENDS_H
