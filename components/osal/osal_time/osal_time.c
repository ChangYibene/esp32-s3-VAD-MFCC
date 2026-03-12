#include "osal_time.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

uint32_t osal_get_time_ms(void) 
{
    // 获取 FreeRTOS 的 Tick 数并转换为毫秒
    return (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
}