/**
 * @file file_transfer.c
 * @brief libtoxic 文件传输实现
 * 
 * 参考 toxic/src/file_transfers.c 简化实现
 */

#include "libtoxic/file_transfer.h"
#include "libtoxic/misc_tools.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/**
 * @brief 创建文件传输管理器
 */
FileTransferManager *file_transfer_manager_new(size_t capacity) {
    FileTransferManager *manager = (FileTransferManager *)calloc(1, sizeof(FileTransferManager));
    if (!manager) {
        return NULL;
    }
    
    manager->send_queue = (FileTransfer *)calloc(capacity, sizeof(FileTransfer));
    manager->recv_queue = (FileTransfer *)calloc(capacity, sizeof(FileTransfer));
    
    if (!manager->send_queue || !manager->recv_queue) {
        free(manager->send_queue);
        free(manager->recv_queue);
        free(manager);
        return NULL;
    }
    
    manager->send_capacity = capacity;
    manager->recv_capacity = capacity;
    
    return manager;
}

/**
 * @brief 释放文件传输管理器
 */
void file_transfer_manager_free(FileTransferManager *manager) {
    if (!manager) {
        return;
    }
    
    // 关闭所有打开的文件
    for (size_t i = 0; i < manager->send_capacity; i++) {
        if (manager->send_queue[i].file) {
            fclose(manager->send_queue[i].file);
        }
    }
    
    for (size_t i = 0; i < manager->recv_capacity; i++) {
        if (manager->recv_queue[i].file) {
            fclose(manager->recv_queue[i].file);
        }
    }
    
    free(manager->send_queue);
    free(manager->recv_queue);
    free(manager);
}

/**
 * @brief 查找空闲的文件传输槽位
 */
static int find_free_slot(FileTransfer *queue, size_t capacity) {
    for (size_t i = 0; i < capacity; i++) {
        if (queue[i].state == FILE_TRANSFER_INACTIVE) {
            return (int)i;
        }
    }
    return -1;
}

/**
 * @brief 开始发送文件
 */
int file_transfer_send(FileTransferManager *manager, uint32_t friend_number,
                       const char *file_path, FileTransferType type) {
    if (!manager || !file_path) {
        return -1;
    }
    
    // 查找空闲槽位
    int idx = find_free_slot(manager->send_queue, manager->send_capacity);
    if (idx < 0) {
        return -2;  // 队列已满
    }
    
    // 打开文件
    FILE *file = fopen(file_path, "rb");
    if (!file) {
        return -3;  // 文件打开失败
    }
    
    // 获取文件大小
    fseek(file, 0, SEEK_END);
    uint64_t file_size = (uint64_t)ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // 初始化文件传输结构
    FileTransfer *ft = &manager->send_queue[idx];
    memset(ft, 0, sizeof(FileTransfer));
    
    ft->file = file;
    ft->state = FILE_TRANSFER_PENDING;
    ft->type = type;
    ft->friend_number = friend_number;
    ft->file_size = file_size;
    ft->position = 0;
    ft->accepted = false;
    ft->start_time = toxic_get_time();
    
    // 复制文件路径和名称
    const char *filename = strrchr(file_path, '/');
    if (!filename) {
        filename = strrchr(file_path, '\\');
    }
    filename = filename ? filename + 1 : file_path;
    
    strncpy(ft->file_name, filename, sizeof(ft->file_name) - 1);
    strncpy(ft->file_path, file_path, sizeof(ft->file_path) - 1);
    
    return idx;
}

/**
 * @brief 接受文件传输
 */
int file_transfer_accept(FileTransferManager *manager, uint32_t friend_number,
                         uint32_t file_number, const char *save_path) {
    if (!manager || !save_path) {
        return -1;
    }
    
    // 查找对应的文件传输
    FileTransfer *ft = NULL;
    for (size_t i = 0; i < manager->recv_capacity; i++) {
        if (manager->recv_queue[i].friend_number == friend_number &&
            manager->recv_queue[i].file_number == file_number &&
            manager->recv_queue[i].state == FILE_TRANSFER_PENDING) {
            ft = &manager->recv_queue[i];
            break;
        }
    }
    
    if (!ft) {
        return -2;  // 未找到
    }
    
    // 创建文件
    FILE *file = fopen(save_path, "wb");
    if (!file) {
        return -3;
    }
    
    ft->file = file;
    ft->state = FILE_TRANSFER_STARTED;
    ft->accepted = true;
    
    strncpy(ft->file_path, save_path, sizeof(ft->file_path) - 1);
    
    return 0;
}

/**
 * @brief 取消文件传输
 */
int file_transfer_cancel(FileTransferManager *manager, uint32_t friend_number,
                         uint32_t file_number) {
    if (!manager) {
        return -1;
    }
    
    // 查找发送队列
    for (size_t i = 0; i < manager->send_capacity; i++) {
        FileTransfer *ft = &manager->send_queue[i];
        if (ft->friend_number == friend_number && 
            ft->file_number == file_number &&
            ft->state != FILE_TRANSFER_INACTIVE) {
            
            if (ft->file) {
                fclose(ft->file);
                ft->file = NULL;
            }
            ft->state = FILE_TRANSFER_CANCELLED;
            return 0;
        }
    }
    
    // 查找接收队列
    for (size_t i = 0; i < manager->recv_capacity; i++) {
        FileTransfer *ft = &manager->recv_queue[i];
        if (ft->friend_number == friend_number && 
            ft->file_number == file_number &&
            ft->state != FILE_TRANSFER_INACTIVE) {
            
            if (ft->file) {
                fclose(ft->file);
                ft->file = NULL;
            }
            ft->state = FILE_TRANSFER_CANCELLED;
            return 0;
        }
    }
    
    return -2;  // 未找到
}

/**
 * @brief 暂停文件传输
 */
int file_transfer_pause(FileTransferManager *manager, uint32_t friend_number,
                        uint32_t file_number) {
    if (!manager) {
        return -1;
    }
    
    for (size_t i = 0; i < manager->send_capacity + manager->recv_capacity; i++) {
        FileTransfer *ft = (i < manager->send_capacity) ? 
                           &manager->send_queue[i] : 
                           &manager->recv_queue[i - manager->send_capacity];
        
        if (ft->friend_number == friend_number && 
            ft->file_number == file_number &&
            ft->state == FILE_TRANSFER_STARTED) {
            ft->state = FILE_TRANSFER_PAUSED;
            return 0;
        }
    }
    
    return -2;
}

/**
 * @brief 恢复文件传输
 */
int file_transfer_resume(FileTransferManager *manager, uint32_t friend_number,
                         uint32_t file_number) {
    if (!manager) {
        return -1;
    }
    
    for (size_t i = 0; i < manager->send_capacity + manager->recv_capacity; i++) {
        FileTransfer *ft = (i < manager->send_capacity) ? 
                           &manager->send_queue[i] : 
                           &manager->recv_queue[i - manager->send_capacity];
        
        if (ft->friend_number == friend_number && 
            ft->file_number == file_number &&
            ft->state == FILE_TRANSFER_PAUSED) {
            ft->state = FILE_TRANSFER_STARTED;
            return 0;
        }
    }
    
    return -2;
}

/**
 * @brief 获取文件传输状态
 */
FileTransfer *file_transfer_get(FileTransferManager *manager, uint32_t friend_number,
                                 uint32_t file_number, FileTransferDirection direction) {
    if (!manager) {
        return NULL;
    }
    
    FileTransfer *queue = (direction == FILE_TRANSFER_SEND) ? 
                          manager->send_queue : manager->recv_queue;
    size_t capacity = (direction == FILE_TRANSFER_SEND) ? 
                      manager->send_capacity : manager->recv_capacity;
    
    for (size_t i = 0; i < capacity; i++) {
        FileTransfer *ft = &queue[i];
        if (ft->friend_number == friend_number && 
            ft->file_number == file_number &&
            ft->state != FILE_TRANSFER_INACTIVE) {
            return ft;
        }
    }
    
    return NULL;
}

/**
 * @brief 获取传输进度
 */
double file_transfer_get_progress(FileTransfer *ft) {
    if (!ft || ft->file_size == 0) {
        return 0.0;
    }
    return (double)ft->position / (double)ft->file_size;
}
