#include "osal_mutex.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

osal_mutex_handle_t osal_mutex_create(void) 
{
    SemaphoreHandle_t mutex = xSemaphoreCreateMutex();
    return (osal_mutex_handle_t)mutex;
}

bool osal_mutex_lock(osal_mutex_handle_t mutex, uint32_t timeout_ms) 
{
    if (!mutex) return false;
    TickType_t ticks = (timeout_ms == 0xFFFFFFFF) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    return (xSemaphoreTake((SemaphoreHandle_t)mutex, ticks) == pdTRUE);
}

void osal_mutex_unlock(osal_mutex_handle_t mutex) 
{
    if (mutex) {
        xSemaphoreGive((SemaphoreHandle_t)mutex);
    }
}

void osal_mutex_delete(osal_mutex_handle_t mutex) 
{
    if (mutex) {
        vSemaphoreDelete((SemaphoreHandle_t)mutex);
    }
}