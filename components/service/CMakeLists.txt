idf_component_register(
    SRCS "srv_audio_pipeline/srv_audio_pipeline.c"
         "srv_intent_engine/srv_intent_engine.c"
         "srv_vad_mfcc/srv_vad_mfcc.c"
         "srv_wifi/srv_wifi.c"
    INCLUDE_DIRS "srv_audio_pipeline"
                 "srv_intent_engine"
                 "srv_vad_mfcc"
                 "srv_wifi"
    # 下面这行是救命的关键！
    # bsp 和 osal 是你自定义的层
    # esp_wifi, esp_event, nvs_flash, esp_ringbuf 是 ESP-IDF 的官方库
    REQUIRES bsp osal esp_wifi esp_event nvs_flash esp_ringbuf log
)