/**
 * @file paths.c
 * @brief libtoxic 路径管理实现
 * 
 * 基于 toxic/src/paths.c 重构，移除 ncurses 依赖。
 */

#include "libtoxic/paths.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

#ifdef _WIN32
#include <shlobj.h>
#include <windows.h>
#else
#include <pwd.h>
#include <unistd.h>
#include <libgen.h>
#endif

/**
 * @brief 获取用户主目录
 */
static const char *get_home_dir(void) {
#ifdef _WIN32
    return getenv("USERPROFILE");
#else
    return getenv("HOME");
#endif
}

/**
 * @brief 获取用户数据目录
 */
int toxic_paths_get_data_dir(char *buffer, size_t bufsize) {
    const char *home = get_home_dir();
    if (!home) {
        return -1;
    }

#ifdef _WIN32
    // Windows: %APPDATA%/toxic/
    const char *appdata = getenv("APPDATA");
    if (appdata) {
        snprintf(buffer, bufsize, "%s\\toxic\\", appdata);
        return 0;
    }
    snprintf(buffer, bufsize, "%s\\toxic\\", home);
#else
    // Linux/macOS: ~/.local/share/toxic/
    const char *xdg_data = getenv("XDG_DATA_HOME");
    if (xdg_data) {
        snprintf(buffer, bufsize, "%s/toxic/", xdg_data);
        return 0;
    }
    snprintf(buffer, bufsize, "%s/.local/share/toxic/", home);
#endif

    return 0;
}

/**
 * @brief 获取用户配置目录
 */
int toxic_paths_get_config_dir(char *buffer, size_t bufsize) {
    const char *home = get_home_dir();
    if (!home) {
        return -1;
    }

#ifdef _WIN32
    // Windows: %APPDATA%/toxic/
    const char *appdata = getenv("APPDATA");
    if (appdata) {
        snprintf(buffer, bufsize, "%s\\toxic\\", appdata);
        return 0;
    }
    snprintf(buffer, bufsize, "%s\\toxic\\", home);
#else
    // Linux/macOS: ~/.config/toxic/
    const char *xdg_config = getenv("XDG_CONFIG_HOME");
    if (xdg_config) {
        snprintf(buffer, bufsize, "%s/toxic/", xdg_config);
        return 0;
    }
    snprintf(buffer, bufsize, "%s/.config/toxic/", home);
#endif

    return 0;
}

/**
 * @brief 获取缓存目录
 */
int toxic_paths_get_cache_dir(char *buffer, size_t bufsize) {
    const char *home = get_home_dir();
    if (!home) {
        return -1;
    }

#ifdef _WIN32
    // Windows: %LOCALAPPDATA%/toxic/Cache/
    const char *localappdata = getenv("LOCALAPPDATA");
    if (localappdata) {
        snprintf(buffer, bufsize, "%s\\toxic\\Cache\\", localappdata);
        return 0;
    }
    snprintf(buffer, bufsize, "%s\\toxic\\Cache\\", home);
#else
    // Linux/macOS: ~/.cache/toxic/
    const char *xdg_cache = getenv("XDG_CACHE_HOME");
    if (xdg_cache) {
        snprintf(buffer, bufsize, "%s/toxic/", xdg_cache);
        return 0;
    }
    snprintf(buffer, bufsize, "%s/.cache/toxic/", home);
#endif

    return 0;
}

/**
 * @brief 创建目录（包括父目录）
 */
int toxic_paths_mkdir_recursive(const char *path, int mode) {
    if (!path || strlen(path) == 0) {
        return -1;
    }

    char tmp[1024];
    char *p = NULL;
    size_t len;

    snprintf(tmp, sizeof(tmp), "%s", path);
    len = strlen(tmp);

    // 移除末尾的斜杠
    if (tmp[len - 1] == '/') {
        tmp[len - 1] = '\0';
    }

    // 逐层创建目录
    for (p = tmp + 1; *p; p++) {
        if (*p == '/') {
            *p = '\0';
            
#ifdef _WIN32
            if (CreateDirectoryA(tmp, NULL) == 0) {
                if (GetLastError() != ERROR_ALREADY_EXISTS) {
                    return -1;
                }
            }
#else
            if (mkdir(tmp, mode) != 0) {
                if (errno != EEXIST) {
                    return -1;
                }
            }
#endif
            *p = '/';
        }
    }

    // 创建最后一级目录
#ifdef _WIN32
    if (CreateDirectoryA(tmp, NULL) == 0) {
        if (GetLastError() != ERROR_ALREADY_EXISTS) {
            return -1;
        }
    }
#else
    if (mkdir(tmp, mode) != 0) {
        if (errno != EEXIST) {
            return -1;
        }
    }
#endif

    return 0;
}

/**
 * @brief 检查路径是否存在
 */
int toxic_paths_exists(const char *path) {
    if (!path) {
        return -1;
    }

#ifdef _WIN32
    DWORD attrs = GetFileAttributesA(path);
    return (attrs != INVALID_FILE_ATTRIBUTES) ? 1 : 0;
#else
    struct stat st;
    return (stat(path, &st) == 0) ? 1 : 0;
#endif
}

/**
 * @brief 检查路径是否为文件
 */
int toxic_paths_is_file(const char *path) {
    if (!path) {
        return -1;
    }

#ifdef _WIN32
    DWORD attrs = GetFileAttributesA(path);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return 0;
    }
    return (attrs & FILE_ATTRIBUTE_DIRECTORY) ? 0 : 1;
#else
    struct stat st;
    if (stat(path, &st) != 0) {
        return -1;
    }
    return S_ISREG(st.st_mode) ? 1 : 0;
#endif
}

/**
 * @brief 检查路径是否为目录
 */
int toxic_paths_is_dir(const char *path) {
    if (!path) {
        return -1;
    }

#ifdef _WIN32
    DWORD attrs = GetFileAttributesA(path);
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return 0;
    }
    return (attrs & FILE_ATTRIBUTE_DIRECTORY) ? 1 : 0;
#else
    struct stat st;
    if (stat(path, &st) != 0) {
        return -1;
    }
    return S_ISDIR(st.st_mode) ? 1 : 0;
#endif
}

/**
 * @brief 获取路径的父目录
 */
int toxic_paths_get_parent(const char *path, char *buffer, size_t bufsize) {
    if (!path || !buffer || bufsize == 0) {
        return -1;
    }

    strncpy(buffer, path, bufsize - 1);
    buffer[bufsize - 1] = '\0';

#ifdef _WIN32
    // Windows 实现
    char *last_backslash = strrchr(buffer, '\\');
    char *last_slash = strrchr(buffer, '/');
    char *sep = last_backslash > last_slash ? last_backslash : last_slash;
    
    if (sep) {
        *sep = '\0';
    } else {
        buffer[0] = '\0';
    }
#else
    // Linux/macOS 使用 dirname
    char *dir = dirname(buffer);
    if (dir != buffer) {
        memmove(buffer, dir, strlen(dir) + 1);
    }
#endif

    return 0;
}

/**
 * @brief 连接两个路径
 */
int toxic_paths_join(const char *base, const char *relative,
                     char *buffer, size_t bufsize) {
    if (!base || !relative || !buffer || bufsize == 0) {
        return -1;
    }

#ifdef _WIN32
    snprintf(buffer, bufsize, "%s\\%s", base, relative);
#else
    snprintf(buffer, bufsize, "%s/%s", base, relative);
#endif

    return 0;
}

/**
 * @brief 获取文件名（不含路径）
 */
const char *toxic_paths_get_filename(const char *path) {
    if (!path) {
        return NULL;
    }

#ifdef _WIN32
    const char *last_backslash = strrchr(path, '\\');
    const char *last_slash = strrchr(path, '/');
    const char *sep = last_backslash > last_slash ? last_backslash : last_slash;
    return sep ? sep + 1 : path;
#else
    const char *last_slash = strrchr(path, '/');
    return last_slash ? last_slash + 1 : path;
#endif
}

/**
 * @brief 获取文件扩展名
 */
const char *toxic_paths_get_extension(const char *path) {
    if (!path) {
        return NULL;
    }

    const char *filename = toxic_paths_get_filename(path);
    if (!filename) {
        return NULL;
    }

    const char *dot = strrchr(filename, '.');
    return dot ? dot : "";
}
