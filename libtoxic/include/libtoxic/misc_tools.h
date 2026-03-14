/**
 * @file misc_tools.h
 * @brief libtoxic 通用工具函数
 */

#ifndef TOXIC_MISC_TOOLS_H
#define TOXIC_MISC_TOOLS_H

#include <tox/tox.h>  // 提供 TOX_ADDRESS_SIZE 和 TOX_PUBLIC_KEY_SIZE
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 将 Tox ID 格式化为字符串
 * 
 * @param id Tox ID 二进制数据（TOX_PUBLIC_KEY_SIZE 字节）
 * @param buffer 输出缓冲区（至少 TOX_ADDRESS_SIZE * 2 + 1 字节）
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_format_id(const uint8_t *id, char *buffer, size_t bufsize);

/**
 * @brief 解析 Tox ID 字符串
 * 
 * @param id_str Tox ID 字符串（十六进制）
 * @param id 输出缓冲区（TOX_PUBLIC_KEY_SIZE 字节）
 * @return 0 成功，-1 失败
 */
int toxic_parse_id(const char *id_str, uint8_t *id);

/**
 * @brief 获取当前时间戳（秒）
 * 
 * @return 时间戳
 */
time_t toxic_get_time(void);

/**
 * @brief 获取当前时间戳（毫秒）
 * 
 * @return 毫秒时间戳
 */
uint64_t toxic_get_time_ms(void);

/**
 * @brief 格式化时间戳为可读字符串
 * 
 * @param timestamp 时间戳
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @param format 格式字符串（strftime 格式）
 * @return 0 成功，-1 失败
 */
int toxic_format_time(time_t timestamp, char *buffer, size_t bufsize, 
                      const char *format);

/**
 * @brief 检查字符串是否为空或只包含空白字符
 * 
 * @param str 输入字符串
 * @return true 空或空白
 */
bool toxic_str_is_empty(const char *str);

/**
 * @brief 去除字符串两端空白
 * 
 * @param str 输入字符串（原地修改）
 * @return 处理后的字符串指针
 */
char *toxic_str_trim(char *str);

/**
 * @brief 复制字符串（自动分配内存）
 * 
 * @param str 源字符串
 * @return 新分配的字符串（需要 free()）
 */
char *toxic_str_dup(const char *str);

/**
 * @brief 安全复制字符串
 * 
 * @param dest 目标缓冲区
 * @param src 源字符串
 * @param size 目标缓冲区大小
 * @return 实际复制的字符数
 */
size_t toxic_str_copy(char *dest, const char *src, size_t size);

/**
 * @brief 生成随机数
 * 
 * @param max 最大值（不包含）
 * @return 随机数 [0, max)
 */
uint32_t toxic_random_uint32(uint32_t max);

/**
 * @brief 生成随机字节
 * 
 * @param buffer 输出缓冲区
 * @param size 字节数
 * @return 0 成功，-1 失败
 */
int toxic_random_bytes(uint8_t *buffer, size_t size);

/**
 * @brief 计算字符串的哈希值（简单哈希）
 * 
 * @param str 输入字符串
 * @return 哈希值
 */
uint32_t toxic_hash_string(const char *str);

/**
 * @brief 比较两个 Tox 公钥
 * 
 * @param pk1 公钥 1
 * @param pk2 公钥 2
 * @return 0 相同，非 0 不同
 */
int toxic_pk_cmp(const uint8_t *pk1, const uint8_t *pk2);

/**
 * @brief 检查 Tox 公钥是否有效（全零无效）
 * 
 * @param pk 公钥
 * @return true 有效
 */
bool toxic_pk_is_valid(const uint8_t *pk);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_MISC_TOOLS_H
