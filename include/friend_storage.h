/**
 * friend_storage.h - 好友别名持久化存储
 * 
 * 使用纯文本格式存储好友别名，无需额外依赖。
 * 文件格式：alias <toxid>=<别名>
 * 存储位置：~/.local/share/toxic-gtk/aliases.conf
 */

#ifndef FRIEND_STORAGE_H
#define FRIEND_STORAGE_H

#include <glib.h>
#include <stdbool.h>

/**
 * 加载别名
 * @return GHashTable* (public_key → alias)，需要手动释放
 */
GHashTable* friend_storage_load(void);

/**
 * 保存别名
 * @param aliases GHashTable (public_key → alias)
 * @return TRUE 成功，FALSE 失败
 */
gboolean friend_storage_save(GHashTable* aliases);

/**
 * 设置好友别名
 * @param aliases 别名哈希表
 * @param public_key 好友公钥（16 进制字符串）
 * @param alias 自定义别名
 * @return TRUE 成功，FALSE 失败
 */
gboolean friend_storage_set_alias(GHashTable* aliases, const gchar* public_key, 
                                   const gchar* alias);

/**
 * 获取好友别名
 * @param aliases 别名哈希表
 * @param public_key 好友公钥
 * @return 别名字符串（由哈希表管理，不要手动释放），不存在返回 NULL
 */
const gchar* friend_storage_get_alias(GHashTable* aliases, const gchar* public_key);

/**
 * 删除好友别名
 * @param aliases 别名哈希表
 * @param public_key 好友公钥
 * @return TRUE 成功，FALSE 失败
 */
gboolean friend_storage_remove(GHashTable* aliases, const gchar* public_key);

#endif // FRIEND_STORAGE_H
