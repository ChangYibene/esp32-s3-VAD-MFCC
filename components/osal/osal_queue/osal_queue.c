#include "osal_queue.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

osal_queue_handle_t osal_queue_create(uint32_t length, uint32_t item_size) 
{
    QueueHandle_t xQueue = xQueueCreate(length, item_size);
    return (osal_queue_handle_t)xQueue;
}

bool osal_queue_send(osal_queue_handle_t queue, const void *item, uint32_t timeout_ms) 
{
    if (queue == NULL || item == NULL) return false;
    TickType_t xTicks = (timeout_ms == 0xFFFFFFFF) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    return (xQueueSend((QueueHandle_t)queue, item, xTicks) == pdTRUE);
}

bool osal_queue_receive(osal_queue_handle_t queue, void *item, uint32_t timeout_ms) 
{
    if (queue == NULL || item == NULL) return false;
    TickType_t xTicks = (timeout_ms == 0xFFFFFFFF) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    return (xQueueReceive((QueueHandle_t)queue, item, xTicks) == pdTRUE);
}