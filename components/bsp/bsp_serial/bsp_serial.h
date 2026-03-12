#ifndef _BSP_SERIAL_H_
#define _BSP_SERIAL_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief 初始化外设串口 (UART1)
 * @param baud_rate 波特率 (如 115200)
 */
void bsp_serial_init(uint32_t baud_rate);

/**
 * @brief 通过串口发送数据
 * @param data 数据指针
 * @param len 发送长度
 */
void bsp_serial_write(const uint8_t *data, uint32_t len);

/**
 * @brief 从串口接收数据
 * @param buffer 接收缓存区
 * @param max_len 最大允许接收长度
 * @param timeout_ms 超时时间
 * @return 实际接收到的字节数
 */
int bsp_serial_read(uint8_t *buffer, uint32_t max_len, uint32_t timeout_ms);

#endif