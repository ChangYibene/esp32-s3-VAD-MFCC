#include "bsp_serial.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"

static const char *TAG = "BSP_SERIAL";

// 定义 UART1 的引脚 (根据你的实际硬件连线修改)
#define UART_NUM        UART_NUM_1
#define UART_TX_PIN     GPIO_NUM_17
#define UART_RX_PIN     GPIO_NUM_18
#define BUF_SIZE        (1024)

void bsp_serial_init(uint32_t baud_rate) 
{
    uart_config_t uart_config = {
        .baud_rate = baud_rate,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    // 1. 配置 UART 参数
    ESP_ERROR_CHECK(uart_param_config(UART_NUM, &uart_config));
    
    // 2. 设置引脚
    ESP_ERROR_CHECK(uart_set_pin(UART_NUM, UART_TX_PIN, UART_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    
    // 3. 安装 UART 驱动，分配接收/发送环形缓冲区，不使用事件队列
    ESP_ERROR_CHECK(uart_driver_install(UART_NUM, BUF_SIZE * 2, BUF_SIZE * 2, 0, NULL, 0));

    ESP_LOGI(TAG, "Serial (UART1) Init Success, Baudrate: %lu", baud_rate);
}

void bsp_serial_write(const uint8_t *data, uint32_t len) 
{
    if (data && len > 0) {
        uart_write_bytes(UART_NUM, (const char *)data, len);
    }
}

int bsp_serial_read(uint8_t *buffer, uint32_t max_len, uint32_t timeout_ms) 
{
    if (!buffer || max_len == 0) return 0;
    
    // pdMS_TO_TICKS 在 OSAL 之外的 BSP 层直接调用 FreeRTOS 宏是可以接受的，
    // 因为 BSP 本身就属于底层实现。
    int length = uart_read_bytes(UART_NUM, buffer, max_len, pdMS_TO_TICKS(timeout_ms));
    return length > 0 ? length : 0;
}