#ifndef _OSAL_TIME_H_
#define _OSAL_TIME_H_

#include <stdint.h>

/**
 * @brief 获取系统启动以来的毫秒数
 * @return 系统运行时间 (ms)
 */
uint32_t osal_get_time_ms(void);

#endif