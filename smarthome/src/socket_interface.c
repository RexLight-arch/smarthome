#include <stdio.h>
#include <pthread.h>
#include <wiringPi.h>
#include "socket.h"
#include "control.h"
#include "global.h"
#include "socket_interface.h"
#include "msg_queue.h"


static int s_fd = -1;

static int tcpsocket_init(void)
{
    s_fd = socket_init(IPADDR,IPPORT);
    pinMode(LED1_PIN ,LED1_MODE);
    pinMode(LED2_PIN,LED2_MODE);
    pinMode(FAN_PIN,FAN_MODE);
    pinMode(LED1_PIN ,LED3_MODE);
    return -1;
}

static void tcpsocket_final(void)
{
    close(s_fd);
    s_fd = -1;
}

static void *tcpsocket_get(void *arg)
{
    int c_fd = -1;
    int ret = -1;
    struct sockaddr_in c_addr;
    unsigned char buffer[BUF_SIZE];
    mqd_t mqd = -1;
    ctrl_info_t *ctrl_info= NULL;
    int keepalive = 1; 
    int keepidle = 10; 
    int keepinterval = 5; 
    int keepcount = 3; 

    pthread_detach(pthread_self());


    if (-1 == s_fd)
    {
        s_fd = tcpsocket_init();
        if (-1 == s_fd)
        {
            printf("tcpsocket_init failed\n");
            pthread_exit(0);
        }
    }

    if (NULL != arg)
        ctrl_info = (ctrl_info_t *)arg;
    
    if(NULL != ctrl_info)
    {
        mqd =  ctrl_info->mqd;
      
    }

    if ((mqd_t)-1 == mqd)
    {
        pthread_exit(0);
    }
 
    memset(&c_addr,0,sizeof(struct sockaddr_in));

     //4. accept
    int clen = sizeof(struct sockaddr_in);
    printf("%s thread start\n", __func__);
    while (1)
    {
        c_fd = accept(s_fd,(struct sockaddr *)&c_addr,&clen);  
        if (-1 == c_fd)
        {
            continue;
        }
        ret = setsockopt(c_fd, SOL_SOCKET, SO_KEEPALIVE, &keepalive, sizeof(keepalive)); 
        if (ret == -1) { 
            perror("setsockopt");
            break;
        }
        ret = setsockopt(c_fd, IPPROTO_TCP, TCP_KEEPIDLE, &keepidle, sizeof(keepidle)); 
        if (ret == -1) {
            perror("setsockopt");
            break;
        }
        ret = setsockopt(c_fd, IPPROTO_TCP, TCP_KEEPINTVL, &keepinterval, sizeof(keepinterval)); 
        if (ret == -1) { 
            perror("setsockopt");
            break;
        }
        ret = setsockopt(c_fd, IPPROTO_TCP, TCP_KEEPCNT, &keepcount, sizeof(keepcount));
        if (ret == -1) { 
            perror("setsockopt");
            break;
        }
        
        printf("Accepted a connection from %s:%d\n", inet_ntoa(c_addr.sin_addr), ntohs(c_addr.sin_port)); 

    

        while (1) 
        {
            memset(buffer, 0, BUF_SIZE);
            ret = recv(c_fd, buffer, BUF_SIZE, 0);
            if (ret > 0)
            {
                
                if(buffer[0] == 0x34 && buffer[1] == 0x31 && buffer[3] == 0x30 && buffer[4] == 0x31)
                {
                   digitalWrite(LED1_PIN,0);
                }
                else if(buffer[0] == 0x34 && buffer[1] == 0x31 && buffer[3] == 0x30 && buffer[4] == 0x30)
                {
                   digitalWrite(LED1_PIN,1);
                }
                else if(buffer[0] == 0x34 && buffer[1] == 0x32 && buffer[3] == 0x30 && buffer[4] == 0x31)
                {
                   digitalWrite(LED2_PIN,0);
                }
                else if(buffer[0] == 0x34 && buffer[1] == 0x32 && buffer[3] == 0x30 && buffer[4] == 0x30)
                {
                   digitalWrite(LED2_PIN,1);
                }
                else if(buffer[0] == 0x34 && buffer[1] == 0x33 && buffer[3] == 0x30 && buffer[4] == 0x31)
                {
                   digitalWrite(FAN_PIN,0);
                }
                else if(buffer[0] == 0x34 && buffer[1] == 0x33 && buffer[3] == 0x30 && buffer[4] == 0x30)
                {
                   digitalWrite(FAN_PIN,1);
                }
                else if(buffer[0] == 0x34 && buffer[1] == 0x38 && buffer[3] == 0x30 && buffer[4] == 0x31)
                {
                   digitalWrite(LED3_PIN,0);
                }
                else if(buffer[0] == 0x34 && buffer[1] == 0x38 && buffer[3] == 0x30 && buffer[4] == 0x30)
                {
                   digitalWrite(LED3_PIN,1);
                }
                else if(buffer[0] == 0xAA && buffer[1] == 0x55 && buffer[5] == 0xAA && buffer[4] == 0x55)
                {
                    mq_send(mqd, buffer, ret,0);
                }
                
            }
                else if ( -1 == ret || 0 == ret)
                {
                    break;
                }
        }

    }

    pthread_exit(0);

 }


struct control tcpsocket_control = {
    .control_name = "tcpsocket",
    .init = tcpsocket_init,
    .final = tcpsocket_final,
    .get = tcpsocket_get,
    .set = NULL,
    .next = NULL
};

struct control *add_tcpsocket_to_ctrl_list(struct control *phead)
 {
    return add_interface_to_ctrl_list(phead, &tcpsocket_control);
 };