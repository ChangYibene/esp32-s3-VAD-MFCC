#include "srv_vad_mfcc.h"
#include "srv_audio_pipeline.h"
#include <stddef.h>
#include <stdlib.h>      // 解决 abs() 函数可能报错的问题
#include "osal_task.h"   // 解决 osal_task_delay 和 osal_task_create 报错
#include "esp_log.h"
#include <math.h>

// ... 保持下面的代码不变 ...
static const char *TAG = "SRV_VAD";

// 极简版 VAD 能量阈值
#define VAD_ENERGY_THRESHOLD 50000 

// 模拟 MFCC 提取过程
static void extract_mfcc(int16_t *audio_data, int samples) {
    ESP_LOGI(TAG, ">>> Extracting MFCC for %d samples... <<<", samples);
    // TODO: 接入真正的 FFT 和 DCT 算法
    osal_task_delay(50); // 模拟算法耗时
}

// 消费者任务：分析音频
static void vad_mfcc_task(void *arg) 
{
    // 每次处理 30ms 音频 (16kHz * 16bit * 0.03s = 960 字节 = 480 个采样点)
    #define FRAME_BYTES 960 
    int16_t frame_buf[FRAME_BYTES / 2]; 

    while(1) {
        // 1. 从流水线读取一帧音频流
        int bytes = srv_audio_pipeline_read(frame_buf, FRAME_BYTES, 100);
        
        if (bytes == FRAME_BYTES) {
            // 2. 极简 VAD 计算：计算这一帧的绝对能量和
            int32_t frame_energy = 0;
            for (int i = 0; i < (FRAME_BYTES / 2); i++) {
                frame_energy += abs(frame_buf[i]);
            }

            // 3. 判断是否为人声
            if (frame_energy > VAD_ENERGY_THRESHOLD) {
                ESP_LOGW(TAG, "Speech Detected! Energy: %ld", frame_energy);
                // 触发 MFCC 提取
                extract_mfcc(frame_buf, FRAME_BYTES / 2);
                
                // TODO: 提取完特征后，应该在这里调用 osal_queue_send 把特征丢给 srv_intent_engine
            }
        } else {
            osal_task_delay(10);
        }
    }
}

void srv_vad_mfcc_init(void) 
{
    // 启动 VAD 任务 (优先级比录音任务略低)
    osal_task_create("vad_mfcc_task", 8192, 5, vad_mfcc_task, NULL);
    ESP_LOGI(TAG, "VAD & MFCC Service Init Success");
}