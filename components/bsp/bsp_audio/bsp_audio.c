#include "bsp_audio.h"
#include "driver/i2s_std.h" // ESP-IDF 底层驱动
#include "esp_log.h"

static const char *TAG = "BSP_AUDIO";
static i2s_chan_handle_t rx_chan; // I2S 接收通道句柄

// 这里定义 INMP441 的管脚，如果以后换硬件，只改这里
#define I2S_BCK_IO 41
#define I2S_WS_IO  42
#define I2S_DO_IO  -1  // 只录音不播放
#define I2S_DI_IO  2

bool bsp_audio_init(void) 
{
    // 1. 配置 I2S 通道和时钟 (16kHz采样率, 16bit位宽)
    // 具体 ESP-IDF I2S 初始化代码...
    
    ESP_LOGI(TAG, "I2S Microphone Init Success!");
    return true;
}

int bsp_audio_read(void *buffer, uint32_t length, uint32_t timeout_ms) 
{
    size_t bytes_read = 0;
    // 调用 ESP-IDF 的读取函数
    // i2s_channel_read(rx_chan, buffer, length, &bytes_read, timeout_ms);
    return bytes_read;
}