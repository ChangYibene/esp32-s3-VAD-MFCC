#ifndef _OSAL_TASK_H_
#define _OSAL_TASK_H_

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>  // 必须包含，用于识别 NULL 和 size_t

/* 任务句柄抽象 */
typedef void* osal_task_handle_t;

/* 任务函数原型声明 */
typedef void (*osal_task_func_t)(void *arg);

/**
 * @brief 创建任务
 */
osal_task_handle_t osal_task_create(const char *name, uint32_t stack_size, uint32_t priority, osal_task_func_t task_func, void *arg);

/**
 * @brief 任务延时 (ms)
 */
void osal_task_delay(uint32_t ms);

/**
 * @brief 删除当前任务
 */
void osal_task_delete_self(void);

#endif