#include "srv_audio_pipeline.h"
#include "bsp_audio.h"
#include "osal_task.h"
#include "freertos/FreeRTOS.h"
#include "freertos/ringbuf.h"
#include "esp_log.h"

static const char *TAG = "SRV_PIPELINE";

// 定义环形缓冲区大小为 16KB (足够缓冲约 0.5 秒的 16kHz 16bit 单声道音频)
#define RINGBUF_SIZE (16 * 1024)
static RingbufHandle_t audio_ringbuf = NULL;

// 生产者任务：不断从 I2S 读取数据并压入环形缓冲区
static void audio_record_task(void *arg) 
{
    uint8_t pcm_buf[1024]; // 每次从底层读取 1KB

    while(1) {
        // 1. 从 BSP 层获取原始麦克风数据
        int bytes_read = bsp_audio_read(pcm_buf, sizeof(pcm_buf), 100);
        
        if (bytes_read > 0 && audio_ringbuf != NULL) {
            // 2. 将数据送入环形缓冲区 (阻塞时间设为 10ms)
            xRingbufferSend(audio_ringbuf, pcm_buf, bytes_read, pdMS_TO_TICKS(10));
        } else {
            osal_task_delay(10); // 没读到数据稍微让出 CPU
        }
    }
}

void srv_audio_pipeline_init(void) 
{
    // 创建字节流模式的环形缓冲区
    audio_ringbuf = xRingbufferCreate(RINGBUF_SIZE, RINGBUF_TYPE_BYTEBUF);
    if (audio_ringbuf == NULL) {
        ESP_LOGE(TAG, "Failed to create ring buffer");
        return;
    }

    // 启动录音生产者任务 (高优先级，确保音频不丢帧)
    osal_task_create("audio_record_task", 4096, 6, audio_record_task, NULL);
    ESP_LOGI(TAG, "Audio Pipeline Init Success");
}

int srv_audio_pipeline_read(void *buffer, uint32_t req_bytes, uint32_t timeout_ms) 
{
    if (audio_ringbuf == NULL || buffer == NULL) return 0;

    size_t item_size = 0;
    // 从环形缓冲区获取数据
    void *item = xRingbufferReceiveUpTo(audio_ringbuf, &item_size, pdMS_TO_TICKS(timeout_ms), req_bytes);
    
    if (item != NULL) {
        memcpy(buffer, item, item_size);
        vRingbufferReturnItem(audio_ringbuf, item); // 必须归还内存
        return item_size;
    }
    return 0;
}