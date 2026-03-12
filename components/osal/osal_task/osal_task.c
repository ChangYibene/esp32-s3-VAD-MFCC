#include "osal_task.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

osal_task_handle_t osal_task_create(const char *name, uint32_t stack_size, uint32_t priority, osal_task_func_t task_func, void *arg) 
{
    TaskHandle_t xHandle = NULL;
    // ESP-IDF 中 stack 单位是字节
    BaseType_t xReturned = xTaskCreate(task_func, name, stack_size, arg, priority, &xHandle);
    return (xReturned == pdPASS) ? (osal_task_handle_t)xHandle : NULL;
}

void osal_task_delay(uint32_t ms) 
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

void osal_task_delete_self(void) 
{
    vTaskDelete(NULL);
}