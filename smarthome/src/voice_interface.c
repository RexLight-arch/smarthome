
#include <pthread.h>
#include <stdio.h>

#include "voice_interface.h"
#include "uartTool.h"
#include "msg_queue.h"
#include "global.h"


static int serial_fd  = -1;

static int voice_init(void)
{
    serial_fd = myserialOpen (SERIAL_DEV, BAUD);

    return serial_fd;

}

static void voice_final(void)
{
    if (-1 != serial_fd)
    {
        close(serial_fd);
        serial_fd = -1;
    }
}


static void *voice_get(void *arg)  
{
    unsigned char buffer[6] = {0x00, 0x00, 0x00, 0x00, 0X00, 0x00};
    int len = 0;
    mqd_t mqd = -1;
    ctrl_info_t *ctrl_info= NULL;
     if (NULL != arg)
        ctrl_info = (ctrl_info_t *)arg;

    if (-1 == serial_fd)
    {
        serial_fd = voice_init();
        if (-1 == serial_fd)
        {
            pthread_exit(0);
        }
    }
     
    if(NULL != ctrl_info)
    {
        mqd =  ctrl_info->mqd;
    }
 
   if ((mqd_t)-1 == mqd)
   {
        pthread_exit(0);
   }
 
    pthread_detach(pthread_self());


    while(1)
    {
        len = serialGetstring(serial_fd, buffer);
        if (len > 0)
        {
            if(buffer[0] == 0xAA && buffer[1] == 0x55
             && buffer[5] == 0xAA && buffer[4] == 0x55)
             {
               send_message(mqd, buffer, len);
             }
             memset(buffer, 0, sizeof(buffer));
        }
    }

    pthread_exit(0);
}



static void *voice_set(void *arg)
{
    pthread_detach(pthread_self());
    unsigned char *buffer = (unsigned char *)arg;
    
    if (-1 == serial_fd)
    {
        serial_fd = voice_init();
        if (-1 == serial_fd)
        {
            pthread_exit(0);
        }
    }
    
    if (NULL != buffer)
    {
        serialSendstring(serial_fd, buffer, 6);
    }

    pthread_exit(0); 
}

struct control voice_control = {
    .control_name = "voice",
    .init = voice_init,
    .final = voice_final,
    .get = voice_get,
    .set = voice_set,
    .next = NULL
};

struct control *add_voice_to_ctrl_list(struct control *phead)
{

  return add_interface_to_ctrl_list(phead, &voice_control);

};