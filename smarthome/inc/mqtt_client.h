#ifndef __MQTT_CLIENT_H__
#define __MQTT_CLIENT_H__

#include <stdbool.h>      // 支持bool类型
#include <MQTTClient.h>   // Paho MQTT库

// MQTT服务器配置（需替换为实际值）
#define MQTT_ADDRESS      "tcp://47.120.65.85:1883"
#define MQTT_CLIENTID     "orange_pi_zero2"
#define MQTT_TOPIC        "CHome/sub/test1"
#define MQTT_USERNAME     "user"   // 若EMQX开启认证
#define MQTT_PASSWORD     "pass"

// 设备信息
#define DEVICE_ID         "home"  // 设备ID
#define FURNITURE_TYPE    1         // 设备类型
#define ONLINE_TOPIC      "CHome/sub/furniture/online" // 设备上线主题

// 能力点类型定义
#define POWER_TYPE_CONTROL     1   // 控制类
#define POWER_TYPE_MONITORING  2   // 环境监测类

// 函数声明
void mqtt_init(void);    // 初始化MQTT
void mqtt_send_data(
    int temp, 
    int humi,
    bool flame_alarm,
    bool gas_alarm,
    bool light1_status,
    bool light2_status,
    bool light3_status,
    bool door_lock,
    bool fan_status
);
void mqtt_cleanup(void); // 清理资源

#endif