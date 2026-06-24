#include <stdio.h>
#include <pthread.h>
#include <wiringPi.h>

#include "control.h"
#include "global.h"
#include "smoke_interface.h"
#include "msg_queue.h"
#include <stdint.h>
uint8_t gas_alarm =0;
static int smoke_init(void)
{
    pinMode(SMOKE_PIN,SMOKE_MODE);
    pinMode(FIRE_PIN,FIRE_MODE);
    return -1;
}


static void *smoke_get(void *arg)
{
    unsigned char buffer[6] = {0xAA,0x55,0x00,0x00,0x55,0xAA};
    ctrl_info_t *ctrl_info = NULL;
    mqd_t mqd = -1;
    int smoke_signal = 0;
    int fire_signal = 0;
    int status = HIGH;
    int fire_status = HIGH;
    int sendsize = -1;

    pthread_detach(pthread_self());
    printf("%s thread start\n", __func__);

    if(arg != NULL)
    {
        ctrl_info = (ctrl_info_t *)arg;
    }

    if(NULL != ctrl_info)
    {
        mqd =  ctrl_info->mqd;  
    }

    if ((mqd_t)-1 == mqd)
    {
        pthread_exit(0);
    }

    while(1)
    {
        fire_status = digitalRead(FIRE_PIN);
        status = digitalRead(SMOKE_PIN);
        if(status == LOW)
        {
            smoke_signal = 1;
            buffer[2] = 0x45;
            buffer[3] = 0x00;
            sendsize = mq_send(mqd,buffer,6,0);
            gas_alarm=1;
            if(sendsize == -1)
            {
                continue;
            }
        }
        else if(status == HIGH && smoke_signal == 1)
        {
            smoke_signal = 0;
            buffer[2] = 0x45;
            buffer[3] = 0x01;
            gas_alarm=0;
            sendsize = mq_send(mqd,buffer,6,0);
            if(sendsize == -1)
            {
                continue;
            }
        }
        else if(fire_status == LOW)
        {
            fire_signal = 1;
            buffer[2] = 0x50;
            buffer[3] = 0x00;
            sendsize = mq_send(mqd,buffer,6,0);
            if(sendsize == -1)
            {
                continue;
            }
        }
        else if(fire_status == HIGH && fire_signal == 1)
        {
            fire_signal = 0;
            buffer[2] = 0x50;
            buffer[3] = 0x01;
            sendsize = mq_send(mqd,buffer,6,0);
            if(sendsize == -1)
            {
                continue;
            }
        }
        sleep(5);
    }
    pthread_exit(0);
}







struct control smoke_control = {
    .control_name = "smoke",
    .init = smoke_init,
    .final = NULL,
    .get = smoke_get,
    .set = NULL,
    .next = NULL
};

struct control *add_smoke_to_ctrl_list(struct control *phead)
 {
    return add_interface_to_ctrl_list(phead, &smoke_control);
 };