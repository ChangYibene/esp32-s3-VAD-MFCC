#include "bsp_gpio.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "BSP_GPIO";

#define PIN_LIGHT   GPIO_NUM_10
#define PIN_CURTAIN GPIO_NUM_11

void bsp_gpio_init(void) 
{
    // 配置引脚为输出模式
    gpio_reset_pin(PIN_LIGHT);
    gpio_set_direction(PIN_LIGHT, GPIO_MODE_OUTPUT);
    gpio_set_level(PIN_LIGHT, 0); // 默认关灯

    gpio_reset_pin(PIN_CURTAIN);
    gpio_set_direction(PIN_CURTAIN, GPIO_MODE_OUTPUT);
    gpio_set_level(PIN_CURTAIN, 0);

    ESP_LOGI(TAG, "GPIO Init Success");
}

void bsp_gpio_set_light(bool on) 
{
    gpio_set_level(PIN_LIGHT, on ? 1 : 0);
    ESP_LOGI(TAG, "Light is %s", on ? "ON" : "OFF");
}

void bsp_gpio_set_curtain(bool open) 
{
    gpio_set_level(PIN_CURTAIN, open ? 1 : 0);
    ESP_LOGI(TAG, "Curtain is %s", open ? "OPEN" : "CLOSED");
}