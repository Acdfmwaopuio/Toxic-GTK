/**
 * @file misc_tools.c
 * @brief libtoxic 通用工具函数实现
 * 
 * 基于 toxic/src/misc_tools.c 重构，移除 ncurses 依赖。
 */

#include "libtoxic/misc_tools.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>

#ifdef __linux__
#include <sys/random.h>
#endif

/**
 * @brief 将 Tox ID 格式化为字符串
 */
int toxic_format_id(const uint8_t *id, char *buffer, size_t bufsize) {
    if (!id || !buffer || bufsize < TOX_ADDRESS_SIZE * 2 + 1) {
        return -1;
    }

    for (size_t i = 0; i < TOX_ADDRESS_SIZE; i++) {
        sprintf(&buffer[i * 2], "%02X", id[i]);
    }
    buffer[TOX_ADDRESS_SIZE * 2] = '\0';

    return 0;
}

/**
 * @brief 解析 Tox ID 字符串
 */
int toxic_parse_id(const char *id_str, uint8_t *id) {
    if (!id_str || !id) {
        return -1;
    }

    size_t len = strlen(id_str);
    if (len < TOX_ADDRESS_SIZE * 2) {
        return -1;
    }

    for (size_t i = 0; i < TOX_ADDRESS_SIZE; i++) {
        unsigned int byte;
        if (sscanf(&id_str[i * 2], "%2x", &byte) != 1) {
            return -1;
        }
        id[i] = (uint8_t)byte;
    }

    return 0;
}

/**
 * @brief 获取当前时间戳（秒）
 */
time_t toxic_get_time(void) {
    return time(NULL);
}

/**
 * @brief 获取当前时间戳（毫秒）
 */
uint64_t toxic_get_time_ms(void) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

/**
 * @brief 格式化时间戳为可读字符串
 */
int toxic_format_time(time_t timestamp, char *buffer, size_t bufsize,
                      const char *format) {
    if (!buffer || bufsize == 0) {
        return -1;
    }

    struct tm *tm_info = localtime(&timestamp);
    if (!tm_info) {
        return -1;
    }

    const char *fmt = format ? format : "%Y-%m-%d %H:%M:%S";
    strftime(buffer, bufsize, fmt, tm_info);

    return 0;
}

/**
 * @brief 检查字符串是否为空或只包含空白字符
 */
bool toxic_str_is_empty(const char *str) {
    if (!str) {
        return true;
    }

    while (*str) {
        if (!isspace((unsigned char)*str)) {
            return false;
        }
        str++;
    }
    return true;
}

/**
 * @brief 去除字符串两端空白
 */
char *toxic_str_trim(char *str) {
    if (!str) {
        return NULL;
    }

    // 去除前端空白
    while (isspace((unsigned char)*str)) {
        str++;
    }

    if (*str == '\0') {
        return str;
    }

    // 去除后端空白
    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        end--;
    }
    end[1] = '\0';

    return str;
}

/**
 * @brief 复制字符串（自动分配内存）
 */
char *toxic_str_dup(const char *str) {
    if (!str) {
        return NULL;
    }

    size_t len = strlen(str) + 1;
    char *dup = (char *)malloc(len);
    if (dup) {
        memcpy(dup, str, len);
    }
    return dup;
}

/**
 * @brief 安全复制字符串
 */
size_t toxic_str_copy(char *dest, const char *src, size_t size) {
    if (!dest || !src || size == 0) {
        return 0;
    }

    size_t i;
    for (i = 0; i < size - 1 && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';

    return i;
}

/**
 * @brief 生成随机数
 */
uint32_t toxic_random_uint32(uint32_t max) {
    if (max == 0) {
        return 0;
    }
    return (uint32_t)rand() % max;
}

/**
 * @brief 生成随机字节
 */
int toxic_random_bytes(uint8_t *buffer, size_t size) {
    if (!buffer || size == 0) {
        return -1;
    }

#ifdef __linux__
    // 尝试使用 getrandom
    ssize_t ret = getrandom(buffer, size, 0);
    if (ret == (ssize_t)size) {
        return 0;
    }
#endif

    // 降级到 /dev/urandom
    FILE *f = fopen("/dev/urandom", "rb");
    if (f) {
        size_t ret = fread(buffer, 1, size, f);
        fclose(f);
        if (ret == size) {
            return 0;
        }
    }

    // 最后降级到 rand()
    for (size_t i = 0; i < size; i++) {
        buffer[i] = (uint8_t)(rand() % 256);
    }

    return 0;
}

/**
 * @brief 计算字符串的哈希值（简单哈希）
 */
uint32_t toxic_hash_string(const char *str) {
    if (!str) {
        return 0;
    }

    uint32_t hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash;
}

/**
 * @brief 比较两个 Tox 公钥
 */
int toxic_pk_cmp(const uint8_t *pk1, const uint8_t *pk2) {
    if (!pk1 || !pk2) {
        return -1;
    }
    return memcmp(pk1, pk2, TOX_PUBLIC_KEY_SIZE);
}

/**
 * @brief 检查 Tox 公钥是否有效
 */
bool toxic_pk_is_valid(const uint8_t *pk) {
    if (!pk) {
        return false;
    }

    // 检查是否全为零
    for (size_t i = 0; i < TOX_PUBLIC_KEY_SIZE; i++) {
        if (pk[i] != 0) {
            return true;
        }
    }
    return false;
}
