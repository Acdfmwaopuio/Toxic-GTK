/**
 * @file callbacks.c
 * @brief libtoxic 回调系统实现
 */

#include "libtoxic/callbacks.h"
#include "libtoxic/instance.h"

#include <string.h>

/**
 * @brief 设置回调函数
 */
int toxic_set_callbacks(ToxicInstance *instance, const ToxicCallbacks *callbacks) {
    if (!instance) {
        return -1;
    }
    
    // 加锁保护
    toxic_instance_lock(instance);
    
    // 复制回调
    if (callbacks) {
        memcpy(&instance->callbacks, callbacks, sizeof(ToxicCallbacks));
    } else {
        // 清空回调
        memset(&instance->callbacks, 0, sizeof(ToxicCallbacks));
    }
    
    toxic_instance_unlock(instance);
    
    return 0;
}

/**
 * @brief 获取当前回调集合
 */
const ToxicCallbacks *toxic_get_callbacks(ToxicInstance *instance) {
    if (!instance) {
        return NULL;
    }
    return &instance->callbacks;
}
