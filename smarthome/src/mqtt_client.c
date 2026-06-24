#include "mqtt_client.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

static MQTTClient mqttClient;
static int mqtt_connected = 0;

static void mqtt_connection_lost(void *context, char *cause) {
    fprintf(stderr, "MQTT连接丢失，原因: %s\n", cause);
    mqtt_connected = 0;
}

static int mqtt_msg_arrived(void *context, char *topicName, int topicLen, MQTTClient_message *message) {
    printf("收到MQTT消息 [%s]: %.*s\n", 
        topicName, 
        message->payloadlen, 
        (char*)message->payload
    );
    MQTTClient_freeMessage(&message);
    MQTTClient_free(topicName);
    return 1;
}

// 发送MQTT消息（内部函数）
static int mqtt_publish(const char* topic, const char* payload, int qos) {
    MQTTClient_message pubmsg = MQTTClient_message_initializer;
    pubmsg.payload = (void*)payload;
    pubmsg.payloadlen = (int)strlen(payload);
    pubmsg.qos = qos;
    pubmsg.retained = 0;

    MQTTClient_deliveryToken token;
    int rc = MQTTClient_publishMessage(mqttClient, topic, &pubmsg, &token);
    if (rc != MQTTCLIENT_SUCCESS) {
        fprintf(stderr, "MQTT消息发送失败，错误码: %d\n", rc);
        return rc;
    }
    
    // 等待消息确认（超时1秒）
    rc = MQTTClient_waitForCompletion(mqttClient, token, 1000L);
    if (rc != MQTTCLIENT_SUCCESS) {
        fprintf(stderr, "消息确认超时，错误码: %d\n", rc);
    }
    
    return rc;
}

// 发送设备上线信息（分三类发送）
static void send_online_message(void) {
    char online_msg[512];
    int rc;
    
    // 发送环境数据类上线信息
    snprintf(online_msg, sizeof(online_msg),
        "{"
        "\"deviceId\":\"%s\","
        "\"furnitureType\":%d,"
        "\"furnitureStatus\":1,"
        "\"powers\":["
            "{\"n\":\"temperature\",\"v\":0,\"u\":\"℃\",\"t\":2,\"c\":\"1\"},"
            "{\"n\":\"humidity\",\"v\":0,\"u\":\"%%\",\"t\":2,\"c\":\"2\"}"
        "]"
        "}",
        DEVICE_ID, FURNITURE_TYPE);
    
    printf("发送环境数据类上线信息: %s\n", online_msg);
    rc = mqtt_publish(ONLINE_TOPIC, online_msg, 1);
    if (rc == MQTTCLIENT_SUCCESS) {
        printf("环境数据类上线信息发送成功！\n");
    } else {
        fprintf(stderr, "环境数据类上线信息发送失败，错误码: %d\n", rc);
    }
    
    // 发送报警设备类上线信息
    snprintf(online_msg, sizeof(online_msg),
        "{"
        "\"deviceId\":\"%s\","
        "\"furnitureType\":%d,"
        "\"furnitureStatus\":1,"
        "\"powers\":["
            "{\"n\":\"flame_alarm\",\"v\":0,\"u\":\"\",\"t\":2,\"c\":\"3\"},"
            "{\"n\":\"gas_alarm\",\"v\":0,\"u\":\"\",\"t\":2,\"c\":\"4\"}"
        "]"
        "}",
        DEVICE_ID, FURNITURE_TYPE);
    
    printf("发送报警设备类上线信息: %s\n", online_msg);
    rc = mqtt_publish(ONLINE_TOPIC, online_msg, 1);
    if (rc == MQTTCLIENT_SUCCESS) {
        printf("报警设备类上线信息发送成功！\n");
    } else {
        fprintf(stderr, "报警设备类上线信息发送失败，错误码: %d\n", rc);
    }
    
    // 发送家电设备类上线信息
    snprintf(online_msg, sizeof(online_msg),
        "{"
        "\"deviceId\":\"%s\","
        "\"furnitureType\":%d,"
        "\"furnitureStatus\":1,"
        "\"powers\":["
            "{\"n\":\"light1\",\"v\":0,\"u\":\"\",\"t\":1,\"c\":\"5\"},"
            "{\"n\":\"light2\",\"v\":0,\"u\":\"\",\"t\":1,\"c\":\"6\"},"
            "{\"n\":\"light3\",\"v\":0,\"u\":\"\",\"t\":1,\"c\":\"7\"},"
            "{\"n\":\"door_lock\",\"v\":0,\"u\":\"\",\"t\":1,\"c\":\"8\"},"
            "{\"n\":\"fan\",\"v\":0,\"u\":\"\",\"t\":1,\"c\":\"9\"}"
        "]"
        "}",
        DEVICE_ID, FURNITURE_TYPE);
    
    printf("发送家电设备类上线信息: %s\n", online_msg);
    rc = mqtt_publish(ONLINE_TOPIC, online_msg, 1);
    if (rc == MQTTCLIENT_SUCCESS) {
        printf("家电设备类上线信息发送成功！\n");
    } else {
        fprintf(stderr, "家电设备类上线信息发送失败，错误码: %d\n", rc);
    }
}

// 初始化MQTT连接
void mqtt_init(void) {
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;
    conn_opts.username = MQTT_USERNAME;
    conn_opts.password = MQTT_PASSWORD;

    // 创建MQTT客户端
    MQTTClient_create(
        &mqttClient,
        MQTT_ADDRESS,
        MQTT_CLIENTID,
        MQTTCLIENT_PERSISTENCE_NONE,
        NULL
    );
    MQTTClient_setCallbacks(
        mqttClient, 
        NULL, 
        mqtt_connection_lost, 
        mqtt_msg_arrived, 
        NULL
    );
    // 尝试连接
    int rc = MQTTClient_connect(mqttClient, &conn_opts);
    if (rc != MQTTCLIENT_SUCCESS) {
        fprintf(stderr, "MQTT连接失败，错误码: %d\n", rc);
        mqtt_connected = 0;
    } else {
        printf("MQTT连接成功！\n");
        mqtt_connected = 1;
        
        // 连接成功后发送设备上线信息（三类）
        send_online_message();
    }
}

// 发送单个能力点数据
static void send_power_data(const char* powerName, int value, int powerType) {
    char payload[256];
    snprintf(payload, sizeof(payload),
        "{"
        "\"deviceId\":\"%s\","
        "\"powerName\":\"%s\","
        "\"value\":%d,"
        "\"powerType\":%d"
        "}",
        DEVICE_ID, powerName, value, powerType
    );
    
    int rc = mqtt_publish(MQTT_TOPIC, payload, 1);
    if (rc == MQTTCLIENT_SUCCESS) {
        printf("能力点数据已发送: %s\n", payload);
    } else {
        fprintf(stderr, "能力点数据发送失败，错误码: %d\n", rc);
    }
}

// 发送传感器数据（保持原格式）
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
) {
    if (!mqtt_connected) {
        fprintf(stderr, "MQTT未连接，跳过数据发送\n");
        return;
    }

    // 发送所有能力点数据（每个能力点单独发送）
    // 环境数据类
    send_power_data("temperature", temp, POWER_TYPE_MONITORING);
    send_power_data("humidity", humi, POWER_TYPE_MONITORING);
    
    // 报警设备类
    send_power_data("flame_alarm", flame_alarm ? 1 : 0, POWER_TYPE_MONITORING);
    send_power_data("gas_alarm", gas_alarm ? 1 : 0, POWER_TYPE_MONITORING);
    
    // 家电设备类
    send_power_data("light1", light1_status ? 1 : 0, POWER_TYPE_CONTROL);
    send_power_data("light2", light2_status ? 1 : 0, POWER_TYPE_CONTROL);
    send_power_data("light3", light3_status ? 1 : 0, POWER_TYPE_CONTROL);
    send_power_data("door_lock", door_lock ? 1 : 0, POWER_TYPE_CONTROL);
    send_power_data("fan", fan_status ? 1 : 0, POWER_TYPE_CONTROL);
}

// 清理MQTT资源
void mqtt_cleanup(void) {
    if (mqtt_connected) {
        MQTTClient_disconnect(mqttClient, 1000); // 1秒超时断开
        MQTTClient_destroy(&mqttClient);
        printf("MQTT连接已关闭\n");
    }
}