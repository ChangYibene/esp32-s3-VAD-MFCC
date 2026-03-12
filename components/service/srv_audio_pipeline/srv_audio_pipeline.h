#ifndef _SRV_AUDIO_PIPELINE_H_
#define _SRV_AUDIO_PIPELINE_H_

#include <stdint.h>
#include <stdbool.h>

// 初始化音频流水线
void srv_audio_pipeline_init(void);

// 供消费端 (VAD/MFCC) 读取音频数据的接口
// 返回实际读取到的字节数
int srv_audio_pipeline_read(void *buffer, uint32_t req_bytes, uint32_t timeout_ms);

#endif