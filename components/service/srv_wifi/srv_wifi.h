#ifndef _SRV_WIFI_H_
#define _SRV_WIFI_H_

#include <stdbool.h>

/**
 * @brief 初始化并连接 WiFi
 * @param ssid 路由器名称
 * @param password 路由器密码
 * @return true 连接成功, false 连接失败
 */
bool srv_wifi_connect(const char *ssid, const char *password);

#endif