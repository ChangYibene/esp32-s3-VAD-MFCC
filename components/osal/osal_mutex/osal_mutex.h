#ifndef _OSAL_MUTEX_H_
#define _OSAL_MUTEX_H_

#include <stdbool.h>
#include <stdint.h>

// 使用 void* 隐藏 FreeRTOS 的 SemaphoreHandle_t
typedef void* osal_mutex_handle_t;

/**
 * @brief 创建互斥锁
 * @return 互斥锁句柄，失败返回 NULL
 */
osal_mutex_handle_t osal_mutex_create(void);

/**
 * @brief 获取（阻塞等待）互斥锁
 * @param mutex 互斥锁句柄
 * @param timeout_ms 超时时间（毫秒），0xFFFFFFFF 为死等
 * @return true 成功获取, false 超时或失败
 */
bool osal_mutex_lock(osal_mutex_handle_t mutex, uint32_t timeout_ms);

/**
 * @brief 释放互斥锁
 * @param mutex 互斥锁句柄
 */
void osal_mutex_unlock(osal_mutex_handle_t mutex);

/**
 * @brief 删除互斥锁
 */
void osal_mutex_delete(osal_mutex_handle_t mutex);

#endif