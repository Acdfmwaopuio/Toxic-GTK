/**
 * @file file_transfer.h
 * @brief libtoxic 文件传输
 * 
 * 参考 toxic/src/file_transfers.h 简化实现
 */

#ifndef TOXIC_FILE_TRANSFER_H
#define TOXIC_FILE_TRANSFER_H

#include <tox/tox.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

#define KiB (uint32_t)1024
#define MiB (uint32_t)(1024 << 10)
#define GiB (uint32_t)(1024 << 20)

/**
 * @brief 文件传输状态
 */
typedef enum {
    FILE_TRANSFER_INACTIVE = 0,
    FILE_TRANSFER_PAUSED = 1,
    FILE_TRANSFER_PENDING = 2,
    FILE_TRANSFER_STARTED = 3,
    FILE_TRANSFER_COMPLETED = 4,
    FILE_TRANSFER_CANCELLED = 5,
} FileTransferState;

/**
 * @brief 文件传输方向
 */
typedef enum {
    FILE_TRANSFER_SEND = 0,
    FILE_TRANSFER_RECV = 1,
} FileTransferDirection;

/**
 * @brief 文件类型
 */
typedef enum {
    FILE_TYPE_NORMAL = 0,
    FILE_TYPE_AVATAR = 1,
    FILE_TYPE_THUMBNAIL = 2,
} FileTransferType;

/**
 * @brief 文件传输结构
 */
typedef struct {
    /// 文件指针
    FILE *file;
    
    /// 状态
    FileTransferState state;
    
    /// 类型
    FileTransferType type;
    
    /// 文件名
    char file_name[TOX_MAX_FILENAME_LENGTH + 1];
    
    /// 文件路径（接收方使用）
    char file_path[512];
    
    /// 传输速度（字节/秒）
    double bps;
    
    /// 好友编号
    uint32_t friend_number;
    
    /// 文件编号
    uint32_t file_number;
    
    /// 文件大小
    uint64_t file_size;
    
    /// 已传输位置
    uint64_t position;
    
    /// 文件 ID
    uint8_t file_id[TOX_FILE_ID_LENGTH];
    
    /// 开始时间
    time_t start_time;
    
    /// 最后更新时间
    time_t last_update;
    
    /// 是否已接受
    bool accepted;
    
} FileTransfer;

/**
 * @brief 文件传输回调
 */
typedef void (*FileTransferCallback)(uint32_t friend_number, uint32_t file_number, 
                                      FileTransferState state, void *user_data);

/**
 * @brief 文件传输管理器
 */
typedef struct {
    /// 发送队列
    FileTransfer *send_queue;
    
    /// 接收队列
    FileTransfer *recv_queue;
    
    /// 发送队列大小
    size_t send_capacity;
    
    /// 接收队列大小
    size_t recv_capacity;
    
    /// 回调
    FileTransferCallback callback;
    
    /// 用户数据
    void *user_data;
    
} FileTransferManager;

/**
 * @brief 创建文件传输管理器
 */
FileTransferManager *file_transfer_manager_new(size_t capacity);

/**
 * @brief 释放文件传输管理器
 */
void file_transfer_manager_free(FileTransferManager *manager);

/**
 * @brief 开始发送文件
 */
int file_transfer_send(FileTransferManager *manager, uint32_t friend_number,
                       const char *file_path, FileTransferType type);

/**
 * @brief 接受文件传输
 */
int file_transfer_accept(FileTransferManager *manager, uint32_t friend_number,
                         uint32_t file_number, const char *save_path);

/**
 * @brief 取消文件传输
 */
int file_transfer_cancel(FileTransferManager *manager, uint32_t friend_number,
                         uint32_t file_number);

/**
 * @brief 暂停文件传输
 */
int file_transfer_pause(FileTransferManager *manager, uint32_t friend_number,
                        uint32_t file_number);

/**
 * @brief 恢复文件传输
 */
int file_transfer_resume(FileTransferManager *manager, uint32_t friend_number,
                         uint32_t file_number);

/**
 * @brief 获取文件传输状态
 */
FileTransfer *file_transfer_get(FileTransferManager *manager, uint32_t friend_number,
                                 uint32_t file_number, FileTransferDirection direction);

/**
 * @brief 获取传输进度（0.0-1.0）
 */
double file_transfer_get_progress(FileTransfer *ft);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_FILE_TRANSFER_H
