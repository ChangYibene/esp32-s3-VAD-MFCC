#ifndef _BSP_AUDIO_H_
#define _BSP_AUDIO_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 初始化音频硬件 (I2S 麦克风配置)
 * @return true 成功, false 失败
 */
bool bsp_audio_init(void);

/**
 * @brief 从麦克风读取原始 PCM 音频数据
 * @param buffer 存放音频数据的缓存区
 * @param length 需要读取的字节数
 * @param timeout_ms 超时时间
 * @return 实际读取到的字节数
 */
int bsp_audio_read(void *buffer, uint32_t length, uint32_t timeout_ms);

#endif // _BSP_AUDIO_H_