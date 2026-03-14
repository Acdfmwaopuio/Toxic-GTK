/**
 * @file toxic.h
 * @brief libtoxic 主头文件
 * 
 * 包含所有公共 API 的便捷头文件。
 */

#ifndef TOXIC_H
#define TOXIC_H

// 版本信息
#define LIBTOXIC_VERSION_MAJOR 0
#define LIBTOXIC_VERSION_MINOR 1
#define LIBTOXIC_VERSION_PATCH 0
#define LIBTOXIC_VERSION "0.1.0"

// 核心头文件
#include "libtoxic/config.h"
#include "libtoxic/paths.h"
#include "libtoxic/misc_tools.h"
#include "libtoxic/instance.h"
#include "libtoxic/callbacks.h"
#include "libtoxic/friends.h"
#include "libtoxic/friendlist.h"
#include "libtoxic/message_queue.h"
#include "libtoxic/file_transfer.h"
#include "libtoxic/group_chat.h"
// #include "libtoxic/message.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 获取 libtoxic 版本字符串
 * 
 * @return 版本字符串（静态分配，不要释放）
 */
const char *toxic_version(void);

/**
 * @brief 获取 libtoxic 版本号
 * 
 * @param major 主版本号（可选）
 * @param minor 次版本号（可选）
 * @param patch 补丁版本号（可选）
 */
void toxic_version_number(int *major, int *minor, int *patch);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_H
