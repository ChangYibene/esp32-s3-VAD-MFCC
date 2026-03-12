#ifndef _BSP_GPIO_H_
#define _BSP_GPIO_H_

#include <stdbool.h>

// 初始化所有的控制引脚
void bsp_gpio_init(void);

// 具体的硬件控制接口（对上层隐藏引脚号）
void bsp_gpio_set_light(bool on);
void bsp_gpio_set_curtain(bool open);

#endif