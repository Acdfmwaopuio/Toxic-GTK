/**
 * @file message_queue.c
 * @brief libtoxic 消息队列实现
 * 
 * 参考 toxic/src/message_queue.c 简化实现（移除 UI 依赖）
 */

#include "libtoxic/message_queue.h"
#include "libtoxic/misc_tools.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 * @brief 创建消息队列
 */
MessageQueue *message_queue_new(size_t max_messages) {
    MessageQueue *queue = (MessageQueue *)calloc(1, sizeof(MessageQueue));
    if (!queue) {
        return NULL;
    }
    
    queue->max_messages = max_messages;
    queue->count = 0;
    queue->head = NULL;
    queue->tail = NULL;
    
    return queue;
}

/**
 * @brief 释放消息队列
 */
void message_queue_free(MessageQueue *queue) {
    if (!queue) {
        return;
    }
    
    message_queue_clear(queue);
    free(queue);
}

/**
 * @brief 创建队列消息
 */
static QueuedMessage *create_queued_message(uint32_t friend_number,
                                             const char *message, size_t length,
                                             MessageType type) {
    QueuedMessage *msg = (QueuedMessage *)calloc(1, sizeof(QueuedMessage));
    if (!msg) {
        return NULL;
    }
    
    msg->message = (char *)malloc(length + 1);
    if (!msg->message) {
        free(msg);
        return NULL;
    }
    
    memcpy(msg->message, message, length);
    msg->message[length] = '\0';
    
    msg->length = length;
    msg->friend_number = friend_number;
    msg->type = type;
    msg->timestamp = toxic_get_time();
    msg->receipt = -1;
    msg->is_read = false;
    msg->next = NULL;
    msg->prev = NULL;
    
    return msg;
}

/**
 * @brief 添加消息到队列
 */
int message_queue_push(MessageQueue *queue, uint32_t friend_number,
                       const char *message, size_t length, MessageType type) {
    if (!queue || !message) {
        return -1;
    }
    
    // 检查是否超过最大消息数
    if (queue->max_messages > 0 && queue->count >= queue->max_messages) {
        // 删除最旧的消息
        QueuedMessage *old = message_queue_pop(queue);
        if (old) {
            free(old->message);
            free(old);
        }
    }
    
    // 创建新消息
    QueuedMessage *msg = create_queued_message(friend_number, message, length, type);
    if (!msg) {
        return -1;
    }
    
    // 添加到队列尾部
    if (queue->tail) {
        queue->tail->next = msg;
        msg->prev = queue->tail;
    }
    queue->tail = msg;
    
    if (!queue->head) {
        queue->head = msg;
    }
    
    queue->count++;
    
    return 0;
}

/**
 * @brief 从队列弹出消息
 */
QueuedMessage *message_queue_pop(MessageQueue *queue) {
    if (!queue || !queue->head) {
        return NULL;
    }
    
    QueuedMessage *msg = queue->head;
    queue->head = msg->next;
    
    if (queue->head) {
        queue->head->prev = NULL;
    } else {
        queue->tail = NULL;
    }
    
    msg->next = NULL;
    msg->prev = NULL;
    queue->count--;
    
    return msg;
}

/**
 * @brief 获取队列头部消息
 */
QueuedMessage *message_queue_peek(MessageQueue *queue) {
    if (!queue) {
        return NULL;
    }
    return queue->head;
}

/**
 * @brief 根据回执号查找消息
 */
QueuedMessage *message_queue_find_by_receipt(MessageQueue *queue, uint64_t receipt) {
    if (!queue) {
        return NULL;
    }
    
    QueuedMessage *current = queue->head;
    while (current) {
        if (current->receipt == receipt) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

/**
 * @brief 删除消息
 */
void message_queue_remove(MessageQueue *queue, QueuedMessage *msg) {
    if (!queue || !msg) {
        return;
    }
    
    // 更新前驱指针
    if (msg->prev) {
        msg->prev->next = msg->next;
    } else {
        queue->head = msg->next;
    }
    
    // 更新后继指针
    if (msg->next) {
        msg->next->prev = msg->prev;
    } else {
        queue->tail = msg->prev;
    }
    
    queue->count--;
    
    // 释放消息内存
    free(msg->message);
    free(msg);
}

/**
 * @brief 清空队列
 */
void message_queue_clear(MessageQueue *queue) {
    if (!queue) {
        return;
    }
    
    while (queue->head) {
        QueuedMessage *msg = queue->head;
        queue->head = msg->next;
        
        free(msg->message);
        free(msg);
    }
    
    queue->tail = NULL;
    queue->count = 0;
}

/**
 * @brief 获取队列消息数量
 */
size_t message_queue_count(MessageQueue *queue) {
    if (!queue) {
        return 0;
    }
    return queue->count;
}

/**
 * @brief 遍历队列
 */
void message_queue_foreach(MessageQueue *queue, MessageQueueCallback callback, void *user_data) {
    if (!queue || !callback) {
        return;
    }
    
    QueuedMessage *current = queue->head;
    while (current) {
        if (!callback(current, user_data)) {
            break;
        }
        current = current->next;
    }
}
