/**
 * @file paths.h
 * @brief libtoxic 路径管理
 * 
 * 提供跨平台的文件路径处理功能。
 */

#ifndef TOXIC_PATHS_H
#define TOXIC_PATHS_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 获取用户数据目录
 * 
 * 返回适合存储应用数据的目录路径：
 * - Linux: ~/.local/share/toxic/
 * - macOS: ~/Library/Application Support/toxic/
 * - Windows: %APPDATA%/toxic/
 * 
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_paths_get_data_dir(char *buffer, size_t bufsize);

/**
 * @brief 获取用户配置目录
 * 
 * 返回适合存储配置文件的目录路径：
 * - Linux: ~/.config/toxic/
 * - macOS: ~/Library/Preferences/toxic/
 * - Windows: %APPDATA%/toxic/
 * 
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_paths_get_config_dir(char *buffer, size_t bufsize);

/**
 * @brief 获取缓存目录
 * 
 * 返回适合存储缓存文件的目录路径：
 * - Linux: ~/.cache/toxic/
 * - macOS: ~/Library/Caches/toxic/
 * - Windows: %LOCALAPPDATA%/toxic/Cache/
 * 
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_paths_get_cache_dir(char *buffer, size_t bufsize);

/**
 * @brief 创建目录（包括父目录）
 * 
 * @param path 目录路径
 * @param mode 权限模式（如 0755）
 * @return 0 成功，-1 失败
 */
int toxic_paths_mkdir_recursive(const char *path, int mode);

/**
 * @brief 检查路径是否存在
 * 
 * @param path 文件路径
 * @return 1 存在，0 不存在，-1 错误
 */
int toxic_paths_exists(const char *path);

/**
 * @brief 检查路径是否为文件
 * 
 * @param path 文件路径
 * @return 1 是文件，0 不是，-1 错误
 */
int toxic_paths_is_file(const char *path);

/**
 * @brief 检查路径是否为目录
 * 
 * @param path 目录路径
 * @return 1 是目录，0 不是，-1 错误
 */
int toxic_paths_is_dir(const char *path);

/**
 * @brief 获取路径的父目录
 * 
 * @param path 输入路径
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_paths_get_parent(const char *path, char *buffer, size_t bufsize);

/**
 * @brief 连接两个路径
 * 
 * @param base 基础路径
 * @param relative 相对路径
 * @param buffer 输出缓冲区
 * @param bufsize 缓冲区大小
 * @return 0 成功，-1 失败
 */
int toxic_paths_join(const char *base, const char *relative, 
                     char *buffer, size_t bufsize);

/**
 * @brief 获取文件名（不含路径）
 * 
 * @param path 完整路径
 * @return 文件名指针（静态存储，不要释放）
 */
const char *toxic_paths_get_filename(const char *path);

/**
 * @brief 获取文件扩展名
 * 
 * @param path 文件路径
 * @return 扩展名指针（包含点号，如 ".txt"）
 */
const char *toxic_paths_get_extension(const char *path);

#ifdef __cplusplus
}
#endif

#endif // TOXIC_PATHS_H
