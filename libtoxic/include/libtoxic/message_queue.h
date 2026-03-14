/**
 * @file message_queue.h
 * @brief libtoxic 消息队列
 * 
 * 参考 toxic/src/message_queue.c 简化实现
 */

#ifndef TOXIC_MESSAGE_QUEUE_H
#define TOXIC_MESSAGE_QUEUE_H

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 消息类型
 */
typedef enum {
    MESSAGE_TYPE_NORMAL = 0,    // 普通消息
    MESSAGE_TYPE_ACTION = 1,    // 动作消息
    MESSAGE_TYPE_OUTGOING = 2,  // 发出的消息
    MESSAGE_TYPE_INCOMING = 3,  // 接收的消息
} MessageType;

/**
 * @brief 队列消息结构
 */
typedef struct QueuedMessage {
    /// 消息内容
    char *message;
    
    /// 消息长度
    size_t length;
    
    /// 好友编号
    uint32_t friend_number;
    
    /// 消息类型
    MessageType type;
    
    /// 时间戳
    time_t timestamp;
    
    /// Tox 消息回执（用于确认发送）
    uint64_t receipt;
    
    /// 是否已读
    bool is_read;
    
    /// 下一条消息
    struct QueuedMessage *next;
    
    /// 上一条消息
    struct QueuedMessage *prev;
    
} QueuedMessage;

/**
 * @brief 消息队列结构
 */
typedef struct {
    /// 队列头部
    QueuedMessage *head;
    
    /// 队列尾部
    QueuedMessage *tail;
    
    /// 消息数量
    size_t count;
    
    /// 最大消息数（0 表示无限制）
    size_t max_messages;
    
} MessageQueue;

/**
 * @brief 创建消息队列
 * 
 * @param max_messages 最大消息数（0 表示无限制）
 * @return 消息队列指针，失败返回 NULL
 */
MessageQueue *message_queue_new(size_t max_messages);

/**
 * @brief 释放消息队列
 * 
 * @param queue 消息队列指针
 */
void message_queue_free(MessageQueue *queue);

/**
 * @brief 添加消息到队列
 * 
 * @param queue 消息队列
 * @param friend_number 好友编号
 * @param message 消息内容
 * @param length 消息长度
 * @param type 消息类型
 * @return 0 成功，-1 失败
 */
int message_queue_push(MessageQueue *queue, uint32_t friend_number,
                       const char *message, size_t length, MessageType type);

/**
 * @brief 从队列弹出消息
 * 
 * @param queue 消息队列
 * @return 消息指针（需要调用者释放），队列为空返回 NULL
 */
QueuedMessage *message_queue_pop(MessageQueue *queue);

/**
 * @brief 获取队列头部消息（不弹出）
 * 
 * @param queue 消息队列
 * @return 消息指针（不要释放），队列为空返回 NULL
 */
QueuedMessage *message_queue_peek(MessageQueue *queue);

/**
 * @brief 根据回执号查找消息
 * 
 * @param queue 消息队列
 * @param receipt 回执号
 * @return 消息指针，未找到返回 NULL
 */
QueuedMessage *message_queue_find_by_receipt(MessageQueue *queue, uint64_t receipt);

/**
 * @brief 删除消息
 * 
 * @param queue 消息队列
 * @param msg 要删除的消息
 */
void message_queue_remove(MessageQueue *queue, QueuedMessage *msg);

/**
 * @brief 清空队列
 * 
 * @param queue 消息队列
 */
void message_queue_clear(MessageQueue *queue);

/**
 * @brief 获取队列消息数量
 * 
 * @param queue 消息队列
 * @return 消息数量
 */
size_t message_queue_count(MessageQueue *queue);

/**
 * @brief 遍历队列
 * 
 * @param queue 消息队列
 * @param callback 回调函数
 * @param user_data 用户数据
 */
typedef bool (*MessageQueueCallback)(QueuedMessage *msg, void *user_data);
void message_queue_foreach(MessageQueue *queue, MessageQueueCallback callback, void *user_data);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_MESSAGE_QUEUE_H
