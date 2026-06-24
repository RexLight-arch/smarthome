 #include <stdio.h>
 #include <stdlib.h>
 #include "voice_interface.h"
 #include "control.h"
 #include "face.h"
 #include "global.h"
 #include "myoled.h"
 #include "socket.h"
 #include "msg_queue.h"
 #include "uartTool.h"
 #include "gdevice.h"
#include <pthread.h>
#include <mqueue.h>
#include "socket_interface.h"
#include <wiringPi.h>
#include "smoke_interface.h"
#include "receive_interface.h"
#include "mqtt_client.h"
#define DHTPIN 16  // DHT11 传感器连接的 GPIO 引脚
extern char oled_msg[512];
extern uint8_t gas_alarm ;

uint8_t temp, humi;

void DHT11_Rst(void)
{
    wiringPiSetup();
    pinMode(DHTPIN, OUTPUT);  //SET OUTPUT

    digitalWrite(DHTPIN, LOW); //拉低DQ
    delay(20);     //拉低至少18ms
    digitalWrite(DHTPIN, HIGH); //DQ=1
    delayMicroseconds(35);     //主机拉高20~40us
}
//等待DHT11的回应
//返回1:未检测到DHT11的存在
//返回0:存在
uint8_t DHT11_Check(void)
{
    uint8_t retry = 0;
    pinMode(DHTPIN, INPUT);                    //SET INPUT
    while (digitalRead(DHTPIN) && retry < 100) //DHT11会拉低40~80us
    {
        retry++;
        delayMicroseconds(1);
    };
    if (retry >= 100)
        return 1;
    else
        retry = 0;

    while (!digitalRead(DHTPIN) && retry < 100) //DHT11拉低后会再次拉高40~80us
    {
        retry++;
        delayMicroseconds(1);
    };
    if (retry >= 100)
        return 1;
    return 0;
}
//从DHT11读取一个位
//返回值：1/0
uint8_t DHT11_Read_Bit(void)
{
    uint8_t retry = 0;
    pinMode(DHTPIN, INPUT);
    
    while (digitalRead(DHTPIN) && retry < 100) //等待变为低电平
    {
        retry++;
        delayMicroseconds(1);
    }
    retry = 0;
    while (!digitalRead(DHTPIN) && retry < 100) //等待变高电平
    {
        retry++;
        delayMicroseconds(1);
    }
    delayMicroseconds(40); //等待40us
    if (digitalRead(DHTPIN))
        return 1;
    else
        return 0;
}
//从DHT11读取一个字节
//返回值：读到的数据
uint8_t DHT11_Read_Byte(void)
{
    uint8_t i, dat;
    dat = 0;
    for (i = 0; i < 8; i++)
    {
        dat <<= 1;
        dat |= DHT11_Read_Bit();
    }
    return dat;
}
//从DHT11读取一次数据
//temp:温度值(范围:0~50°)
//humi:湿度值(范围:20%~90%)
//返回值：0,正常;1,读取失败
uint8_t DHT11_Read_Data(uint8_t *temp, uint8_t *humi)
{
    uint8_t buf[5];
    uint8_t i;
    DHT11_Rst();
    if (DHT11_Check() == 0)
    {
        for (i = 0; i < 5; i++) //读取40位数据
        {
            buf[i] = DHT11_Read_Byte();
        }
        if ((buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
        {
            *humi = buf[0];
            *temp = buf[2];
        }else{

         return 0;

        }
    }
    else
        return 1;
    return 0;
}

// 温湿度检测线程函数
void *temperature_humidity_thread(void *arg) {
    char temp1[32];
    char humi1[32];
    while (1) {
        if (DHT11_Read_Data(&temp, &humi) == 0) {
            //----------------------------new--------------------------
            bool flame_alarm = (digitalRead(FIRE_PIN) == LOW);
            bool light1_status = (digitalRead(LED1_PIN) == LOW);
            bool light2_status = (digitalRead(LED2_PIN) == LOW);
            bool light3_status = (digitalRead(LED3_PIN) == LOW);
            bool door_locked = !get_device_status(0x44); // 0x44对应[lock]
            bool fan_running = get_device_status(0x43);  // 0x43对应[fan]

            // 发送数据
            mqtt_send_data(
                temp,
                humi,
                flame_alarm ,
                gas_alarm,
                light1_status,
                light2_status,
                light3_status,
                door_locked ,
                fan_running  
             );

            //myoled_clear();
            memset(temp1, 0, sizeof(temp));
            sprintf(temp1, "%s:%.2d", "Temp", temp);
            memset(humi1, 0, sizeof(humi));
            sprintf(humi1, "%s:%.2d", "Humi", humi);
            oled_show(temp1, 30);
            oled_show(humi1, 50);
            oled_show(oled_msg, 10);
        } else {
            printf("Failed to read from DHT11 sensor\n");
        }
        delay(1000);  // 加入延迟，避免过于频繁的读取
    }
    pthread_exit(NULL);
}


int main(int argc, char *argv[])
{
    printf("            *****************\n");
    printf("            ***  智护云家 ***\n");
    printf("            *****************\n");
    pthread_t thread_id;
    struct control *control_phead = NULL;
    struct control *pointer = NULL;
    
    ctrl_info_t *ctrl_info = NULL;
    ctrl_info = (ctrl_info_t*)malloc(sizeof(ctrl_info_t));
    ctrl_info->mqd =-1;
    ctrl_info->ctrl_phead = NULL;
    int node_num = 0;

    if(-1==wiringPiSetup())
    {
        return -1;
    }
    mqtt_init();//初始化MQTT

    ctrl_info->mqd = msg_queue_create(); //创建消息队列
    if(ctrl_info->mqd == -1)
    {
        printf("%s|%s|%d,ctrl_info->mqd=%d\n",__FILE__,__func__,__LINE__,ctrl_info->mqd);
        return -1;
    }

    ctrl_info->ctrl_phead = add_voice_to_ctrl_list(ctrl_info->ctrl_phead);
    ctrl_info->ctrl_phead = add_tcpsocket_to_ctrl_list(ctrl_info->ctrl_phead);
    ctrl_info->ctrl_phead = add_smoke_to_ctrl_list(ctrl_info->ctrl_phead);
    ctrl_info->ctrl_phead = add_receive_to_ctrl_list(ctrl_info->ctrl_phead);
    pointer = ctrl_info->ctrl_phead;
    while(pointer != NULL)
    {
        if(NULL != pointer->init)
        {
            pointer->init();
        }
        pointer = pointer->next;
        node_num++;
    }
    pthread_t *tid = malloc(node_num * sizeof(int));
    int i =0;
    pointer = ctrl_info->ctrl_phead;
    if (pthread_create(&thread_id, NULL, temperature_humidity_thread, NULL) != 0) {
        fprintf(stderr, "Failed to create thread\n");
        return 1;
    }
    for(i=0; i<node_num; i++)
    {
        if(NULL != pointer->get)
        {
           pthread_create(&tid[i], NULL, (void*)pointer->get, (void*)ctrl_info);
        }
        pointer = pointer->next;
    }
    
    for(i=0; i<node_num; i++)
    {
        pthread_join(tid[i], NULL);
       
    }
    pthread_join(thread_id, NULL);  // 等待子线程结束
    for(i=0; i<node_num; i++)
    {
        if(NULL != pointer->final)
        {
            pointer->final();
        }
        pointer = pointer->next;
    }
    msg_queue_final(ctrl_info->mqd); //销毁消息队列
    if(NULL != ctrl_info)
    {
        free(ctrl_info);
    }
    if(NULL != tid)
    {
        free(tid);
    }
    mqtt_cleanup();
    return 0;
}