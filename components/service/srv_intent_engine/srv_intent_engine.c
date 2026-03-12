#include "srv_intent_engine.h"
#include <stddef.h>      // 解决 NULL 未定义的报错
#include "osal_task.h"   // 解决 osal_task_delay 等函数隐式声明的报错
#include "osal_queue.h"  // 解决 osal_queue_create 等函数隐式声明的报错
#include "esp_log.h"

static const char *TAG = "SRV_INTENT";
static osal_queue_handle_t intent_queue = NULL;

// 模拟模型推理的任务
static void intent_inference_task(void *arg) 
{
    while(1) {
        // TODO: 1. 从 srv_vad_mfcc 获取特征数据
        // TODO: 2. 喂给模型进行推理 (TFLite Invoke / MultiNet)
        
        // 【模拟测试】每隔 10 秒钟，模拟识别到一个“开灯”指令
        osal_task_delay(10000); 
        intent_type_t mock_intent = INTENT_LIGHT_ON;
        
        // 将识别结果发送到队列中
        osal_queue_send(intent_queue, &mock_intent, 0);
        ESP_LOGI(TAG, "Intent Recognized: %d", mock_intent);
    }
}

void srv_intent_engine_init(void) 
{
    // 创建一个能容纳 5 个意图消息的队列
    intent_queue = osal_queue_create(5, sizeof(intent_type_t));
    
    // 启动推理引擎后台任务 (分配较大的栈空间供模型运行)
    osal_task_create("intent_task", 8192, 5, intent_inference_task, NULL);
    ESP_LOGI(TAG, "Intent Engine Init Success");
}

intent_type_t srv_intent_engine_get_result(void) 
{
    intent_type_t result = INTENT_NONE;
    // 阻塞等待队列中的意图结果 (0xFFFFFFFF 为死等)
    osal_queue_receive(intent_queue, &result, 0xFFFFFFFF);
    return result;
}