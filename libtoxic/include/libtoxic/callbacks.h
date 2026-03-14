/**
 * @file callbacks.h
 * @brief libtoxic 回调系统
 * 
 * 所有事件通过回调通知应用层。
 */

#ifndef TOXIC_CALLBACKS_H
#define TOXIC_CALLBACKS_H

#include <tox/tox.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

// 前向声明
typedef struct ToxicInstance ToxicInstance;

/**
 * @brief 连接状态变化回调
 * 
 * @param instance 实例指针
 * @param status 新的连接状态 (0=断开，1=TCP, 2=UDP)
 * @param user_data 用户数据
 */
typedef void (*ToxicOnConnection)(ToxicInstance *instance, 
                                   int status, 
                                   void *user_data);

/**
 * @brief 好友请求回调
 * 
 * @param instance 实例指针
 * @param public_key 好友公钥（TOX_PUBLIC_KEY_SIZE 字节）
 * @param message 好友请求消息
 * @param user_data 用户数据
 * @return true 接受请求，false 拒绝
 */
typedef bool (*ToxicOnFriendRequest)(ToxicInstance *instance,
                                      const uint8_t *public_key,
                                      const char *message,
                                      void *user_data);

/**
 * @brief 收到好友消息回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param message_type 消息类型（0=普通，1=动作）
 * @param message 消息内容
 * @param timestamp 时间戳
 * @param user_data 用户数据
 */
typedef void (*ToxicOnFriendMessage)(ToxicInstance *instance,
                                      uint32_t friend_number,
                                      int message_type,
                                      const char *message,
                                      time_t timestamp,
                                      void *user_data);

/**
 * @brief 好友状态变化回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param status 新的状态（0=离线，1=在线，2=离开，3=忙碌）
 * @param user_data 用户数据
 */
typedef void (*ToxicOnFriendStatus)(ToxicInstance *instance,
                                     uint32_t friend_number,
                                     int status,
                                     void *user_data);

/**
 * @brief 好友连接状态变化回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param connection_status 连接状态（0=断开，1=TCP, 2=UDP）
 * @param user_data 用户数据
 */
typedef void (*ToxicOnFriendConnection)(ToxicInstance *instance,
                                         uint32_t friend_number,
                                         int connection_status,
                                         void *user_data);

/**
 * @brief 收到文件传输请求回调
 * 
 * @param instance 实例指针
 * @param friend_number 好友编号
 * @param file_number 文件编号
 * @param kind 文件类型（0=普通，1=头像，2=缩略图）
 * @param filename 文件名
 * @param filesize 文件大小（字节）
 * @param user_data 用户数据
 * @return true 接受传输，false 拒绝
 */
typedef bool (*ToxicOnFileRecv)(ToxicInstance *instance,
                                 uint32_t friend_number,
                                 uint32_t file_number,
                                 int kind,
                                 const char *filename,
                                 uint64_t filesize,
                                 void *user_data);

/**
 * @brief 群组邀请回调
 * 
 * @param instance 实例指针
 * @param friend_number 邀请人编号
 * @param group_type 群组类型（0=文本，1=语音）
 * @param cookie 加入群组所需的 cookie
 * @param cookie_length cookie 长度
 * @param user_data 用户数据
 */
typedef void (*ToxicOnGroupInvite)(ToxicInstance *instance,
                                    uint32_t friend_number,
                                    int group_type,
                                    const uint8_t *cookie,
                                    size_t cookie_length,
                                    void *user_data);

/**
 * @brief 回调函数集合
 */
typedef struct ToxicCallbacks {
    // 必需回调
    ToxicOnConnection on_connection;
    ToxicOnFriendRequest on_friend_request;
    ToxicOnFriendMessage on_friend_message;
    ToxicOnFriendStatus on_friend_status;
    ToxicOnFriendConnection on_friend_connection;
    
    // 可选回调
    ToxicOnFileRecv on_file_recv;
    ToxicOnGroupInvite on_group_invite;
    
    // 用户数据（传递给所有回调）
    void *user_data;
    
} ToxicCallbacks;

/**
 * @brief 设置回调函数
 * 
 * @param instance 实例指针
 * @param callbacks 回调函数集合
 * @return 0 成功，-1 失败
 */
int toxic_set_callbacks(ToxicInstance *instance, 
                        const ToxicCallbacks *callbacks);

/**
 * @brief 获取当前回调集合
 * 
 * @param instance 实例指针
 * @return 回调集合指针（不要释放）
 */
const ToxicCallbacks *toxic_get_callbacks(ToxicInstance *instance);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_CALLBACKS_H
