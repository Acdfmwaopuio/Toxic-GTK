/**
 * @file version.c
 * @brief libtoxic 版本信息
 */

#include "libtoxic/toxic.h"
#include "libtoxic/misc_tools.h"

/**
 * @brief 获取版本字符串
 */
const char *toxic_version(void) {
    return LIBTOXIC_VERSION;
}

/**
 * @brief 获取版本号
 */
void toxic_version_number(int *major, int *minor, int *patch) {
    if (major) *major = LIBTOXIC_VERSION_MAJOR;
    if (minor) *minor = LIBTOXIC_VERSION_MINOR;
    if (patch) *patch = LIBTOXIC_VERSION_PATCH;
}
