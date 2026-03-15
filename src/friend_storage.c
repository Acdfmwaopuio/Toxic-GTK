/**
 * friend_storage.c - 好友别名持久化存储（纯文本格式）
 * 
 * 文件格式：每行一个别名
 * 格式：alias <toxid>=<别名>
 * 
 * 示例：
 * alias 7883381616117332B3A0B8D3427C1CC8711AB7AD52253707D69A55B6F2A3E3475F326BE075FE=张三
 * alias 457982B0E9A832FEE1E5DFA44C2B13984790689DA79C63A46FA60BB406D8975F1D915F12214E=李四
 * 
 * 存储位置：~/.local/share/toxic-gtk/aliases.conf
 */

#include "friend_storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glib/gstdio.h>

#define ALIASES_FILE "aliases.conf"

/**
 * 获取别名配置文件路径
 */
static char* get_aliases_path(void) {
    const gchar* data_dir = g_get_user_data_dir();
    gchar* toxic_dir = g_build_filename(data_dir, "toxic-gtk", NULL);
    
    // 创建目录
    g_mkdir_with_parents(toxic_dir, 0755);
    
    char* path = g_build_filename(toxic_dir, ALIASES_FILE, NULL);
    g_free(toxic_dir);
    
    return path;
}

/**
 * 加载别名
 * @return GHashTable* (public_key → alias)，需要手动释放
 */
GHashTable* friend_storage_load(void) {
    GHashTable* aliases = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
    
    char* path = get_aliases_path();
    
    // 检查文件是否存在
    if (!g_file_test(path, G_FILE_TEST_EXISTS)) {
        g_free(path);
        return aliases;  // 返回空表
    }
    
    // 打开文件
    FILE* f = fopen(path, "r");
    if (!f) {
        fprintf(stderr, "无法打开别名文件：%s\n", path);
        g_free(path);
        return aliases;
    }
    
    char line[1024];
    int count = 0;
    
    while (fgets(line, sizeof(line), f)) {
        // 去除末尾换行符
        line[strcspn(line, "\n")] = 0;
        
        // 跳过空行和注释
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        
        // 解析格式：alias <toxid>=<别名>
        if (strncmp(line, "alias ", 6) != 0) {
            continue;
        }
        
        // 找到等号位置
        char* eq = strchr(line + 6, '=');
        if (!eq) {
            continue;
        }
        
        // 提取公钥
        *eq = '\0';
        char* public_key = line + 6;
        
        // 提取别名
        char* alias = eq + 1;
        
        // 去除前后空格
        while (*public_key == ' ') public_key++;
        char* end = public_key + strlen(public_key) - 1;
        while (end > public_key && *end == ' ') *end-- = '\0';
        
        // 添加到哈希表
        g_hash_table_insert(aliases, g_strdup(public_key), g_strdup(alias));
        count++;
    }
    
    fclose(f);
    g_free(path);
    
    printf("📂 已加载 %d 个好友别名\n", count);
    return aliases;
}

/**
 * 保存别名
 * @param aliases GHashTable (public_key → alias)
 * @return TRUE 成功，FALSE 失败
 */
gboolean friend_storage_save(GHashTable* aliases) {
    if (!aliases) return FALSE;
    
    char* path = get_aliases_path();
    
    // 打开文件（写入模式）
    FILE* f = fopen(path, "w");
    if (!f) {
        fprintf(stderr, "无法写入别名文件：%s\n", path);
        g_free(path);
        return FALSE;
    }
    
    // 写入文件头注释
    fprintf(f, "# Toxic-GTK 好友别名配置文件\n");
    fprintf(f, "# 格式：alias <toxid>=<别名>\n");
    fprintf(f, "# 示例：alias 7883381616117332B3A0...=张三\n");
    fprintf(f, "\n");
    
    // 遍历所有别名
    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, aliases);
    
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        const gchar* public_key = (const gchar*)key;
        const gchar* alias = (const gchar*)value;
        
        // 只保存非空别名
        if (alias && strlen(alias) > 0) {
            fprintf(f, "alias %s=%s\n", public_key, alias);
        }
    }
    
    fclose(f);
    g_free(path);
    
    printf("💾 已保存 %d 个好友别名\n", g_hash_table_size(aliases));
    return TRUE;
}

/**
 * 设置好友别名
 * @param aliases 别名哈希表
 * @param public_key 好友公钥（16 进制字符串）
 * @param alias 自定义别名
 * @return TRUE 成功，FALSE 失败
 */
gboolean friend_storage_set_alias(GHashTable* aliases, const gchar* public_key, 
                                   const gchar* alias) {
    if (!aliases || !public_key) return FALSE;
    
    // 更新哈希表
    gchar* key_copy = g_strdup(public_key);
    gchar* alias_copy = alias ? g_strdup(alias) : NULL;
    
    // 如果别名为空，删除条目
    if (!alias || strlen(alias) == 0) {
        g_hash_table_remove(aliases, public_key);
    } else {
        g_hash_table_insert(aliases, key_copy, alias_copy);
    }
    
    // 保存到文件
    return friend_storage_save(aliases);
}

/**
 * 获取好友别名
 * @param aliases 别名哈希表
 * @param public_key 好友公钥
 * @return 别名字符串（由哈希表管理，不要手动释放），不存在返回 NULL
 */
const gchar* friend_storage_get_alias(GHashTable* aliases, const gchar* public_key) {
    if (!aliases || !public_key) return NULL;
    
    return (const gchar*)g_hash_table_lookup(aliases, public_key);
}

/**
 * 删除好友别名
 * @param aliases 别名哈希表
 * @param public_key 好友公钥
 * @return TRUE 成功，FALSE 失败
 */
gboolean friend_storage_remove(GHashTable* aliases, const gchar* public_key) {
    if (!aliases || !public_key) return FALSE;
    
    gboolean removed = g_hash_table_remove(aliases, public_key);
    
    if (removed) {
        friend_storage_save(aliases);
    }
    
    return removed;
}
