// main/main.c
#include <stdio.h>
#include "esp_log.h"
#include "nvs_flash.h"
#include "osal_task.h"

/* --- 引入各个层的头文件 --- */
// 1. BSP 层 (硬件驱动)
#include "bsp_serial.h"
#include "bsp_gpio.h"
#include "bsp_audio.h"

// 2. Service 层 (核心服务)
#include "srv_audio_pipeline.h"
#include "srv_vad_mfcc.h"
#include "srv_intent_engine.h"
#include "srv_wifi.h"

// 3. App 层 (业务逻辑)
#include "app_voice_companion.h"

static const char *TAG = "MAIN_BOOT";

void app_main(void) 
{
    ESP_LOGI(TAG, "=========================================");
    ESP_LOGI(TAG, "   ESP32-S3 AI Companion System Booting  ");
    ESP_LOGI(TAG, "=========================================");

    /* * 0. 初始化 NVS (非易失性存储)
     * 这是启动 WiFi 和许多底层组件的先决条件
     */
    ESP_LOGI(TAG, "[0] Initializing NVS Flash...");
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);


    /* * 1. 初始化 BSP 层 (最底层硬件资源)
     * 必须最先就位，后续的服务才能调用它们
     */
    ESP_LOGI(TAG, "[1] Initializing BSP Layer...");
    bsp_serial_init(115200);  // 初始化 UART1 通信
    bsp_gpio_init();          // 初始化继电器/控制引脚
    bsp_audio_init();         // 初始化 I2S 麦克风


    /* * 2. 初始化 Service 层 (数据流与算法)
     * 注意启动顺序：先建缓冲池，再建消费者，最后建意图引擎和网络
     */
    ESP_LOGI(TAG, "[2] Initializing Service Layer...");
    srv_audio_pipeline_init(); // 建立录音任务和环形缓冲区
    srv_vad_mfcc_init();       // 启动 VAD 监测与特征提取任务
    srv_intent_engine_init();  // 启动意图分类机任务
    
    // 可选：后台异步连接 WiFi
    // srv_wifi_connect("Your_SSID", "Your_Password"); 


    /* * 3. 启动 App 层 (最高层状态机)
     * 开始监听底层报上来的事件并执行控制逻辑
     */
    ESP_LOGI(TAG, "[3] Starting Application Layer...");
    app_voice_companion_start();


    ESP_LOGI(TAG, "=========================================");
    ESP_LOGI(TAG, "        System Boot Completed!           ");
    ESP_LOGI(TAG, "=========================================");

    /*
     * 主任务退化为系统心跳监控
     * 此时所有的业务都已经交给了 OSAL 创建的各个 FreeRTOS 任务去并发执行了
     */
    while (1) {
        osal_task_delay(10000); // 每 10 秒打印一次心跳
        // 后续可以在这里加入系统级看门狗 (Watchdog) 喂狗操作，或者监控各任务的内存剩余情况
        ESP_LOGD(TAG, "System Heartbeat..."); 
    }
}