#include "app_smart_control.h"
#include "bsp_gpio.h"
// #include "bsp_audio.h" // 未来可以引入音频播报 "好的，已开灯"

void app_smart_control_execute(intent_type_t intent) 
{
    switch (intent) {
        case INTENT_LIGHT_ON:
            bsp_gpio_set_light(true);
            break;
        case INTENT_LIGHT_OFF:
            bsp_gpio_set_light(false);
            break;
        case INTENT_CURTAIN_OPEN:
            bsp_gpio_set_curtain(true);
            break;
        case INTENT_UNKNOWN:
            // 播报错误提示音：滴滴两声
            break;
        default:
            break;
    }
}