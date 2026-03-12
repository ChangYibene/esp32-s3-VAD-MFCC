#ifndef _OSAL_QUEUE_H_
#define _OSAL_QUEUE_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* 队列句柄抽象 */
typedef void* osal_queue_handle_t;

/**
 * @brief 创建消息队列
 */
osal_queue_handle_t osal_queue_create(uint32_t length, uint32_t item_size);

/**
 * @brief 发送消息到队列
 * @param timeout_ms 0xFFFFFFFF 为死等
 */
bool osal_queue_send(osal_queue_handle_t queue, const void *item, uint32_t timeout_ms);

/**
 * @brief 从队列接收消息
 */
bool osal_queue_receive(osal_queue_handle_t queue, void *item, uint32_t timeout_ms);

#endif