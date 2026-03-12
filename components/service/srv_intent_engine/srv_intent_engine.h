#ifndef _SRV_INTENT_ENGINE_H_
#define _SRV_INTENT_ENGINE_H_

// 定义系统支持的所有意图（指令枚举）
typedef enum {
    INTENT_NONE = 0,
    INTENT_WAKE_UP,      // 被唤醒
    INTENT_LIGHT_ON,     // 开灯
    INTENT_LIGHT_OFF,    // 关灯
    INTENT_CURTAIN_OPEN, // 拉窗帘
    INTENT_UNKNOWN       // 拒识/听不懂
} intent_type_t;

// 初始化意图引擎模型 (如加载 TFLite 或 MultiNet)
void srv_intent_engine_init(void);

// 获取最新的意图识别结果 (供 App 层调用)
// 这是一个阻塞函数，直到有新的意图产生才会返回
intent_type_t srv_intent_engine_get_result(void);

#endif