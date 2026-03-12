#include "app_voice_companion.h"
#include "srv_intent_engine.h"
#include "app_smart_control.h"
#include "osal_task.h"
#include "esp_log.h"

static const char *TAG = "APP_MAIN";

// 主业务线程
static void companion_main_task(void *arg) 
{
    ESP_LOGI(TAG, "Voice Companion App Started, waiting for commands...");
    
    while(1) {
        // 1. 阻塞等待：听从 Service 层发来的意图解析结果
        intent_type_t current_intent = srv_intent_engine_get_result();
        
        // 2. 状态机流转：收到意图后，交给控制模块去执行
        if (current_intent != INTENT_NONE) {
            ESP_LOGI(TAG, "Executing intent ID: %d", current_intent);
            app_smart_control_execute(current_intent);
        }
    }
}

void app_voice_companion_start(void) 
{
    // 创建主控任务
    osal_task_create("app_main_task", 4096, 3, companion_main_task, NULL);
}