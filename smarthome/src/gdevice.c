#include "gdevice.h"


// 全局设备链表头
struct gdevice *device_head = NULL;

// 获取设备状态（调试版）
bool get_device_status(uint8_t device_id) {
    struct gdevice *p = device_head;
    while (p != NULL) {
        if (p->key == device_id) {
            // 确保GPIO模式已配置
            if (p->gpio_mode != INPUT && p->gpio_mode != OUTPUT) {
                fprintf(stderr, "设备 %s 的GPIO模式未配置！\n", p->dev_name);
                return false;
            }
            pinMode(p->gpio_pin, p->gpio_mode); // 强制初始化
            return (digitalRead(p->gpio_pin) == HIGH);
        }
        p = p->next;
    }
    return false;
}


struct gdevice *find_device_by_key(struct gdevice *pgdevhead, int key)
{
    struct gdevice *p = NULL;

    if (NULL == pgdevhead)
    {
        return NULL;
    }

    p = pgdevhead;

    while (NULL != p)
    {
        if (p->key == key)
        {
            return p;
        }
        p = p->next;
    }
    
    return NULL;
}


int set_gpio_gdevice_status(struct gdevice *pgdev)
{
    if (NULL == pgdev)
    {
        return -1;
    }

    if(-1 != pgdev->gpio_pin)
    {
        if(-1 != pgdev->gpio_mode)
        {
            pinMode(pgdev->gpio_pin, pgdev->gpio_mode); 
        }

        if (-1 != pgdev->gpio_status)
        {
            digitalWrite(pgdev->gpio_pin, pgdev->gpio_status);
        }
    }  

    return 0;
}

