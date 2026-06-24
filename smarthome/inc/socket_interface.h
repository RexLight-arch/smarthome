#ifndef ___SOCKET_INTERFACE_H___
#define ___SOCKET_INTERFACE_H___
#include "control.h"
#define LED1_PIN  2
#define LED1_MODE OUTPUT
#define LED2_PIN  5
#define LED2_MODE OUTPUT
#define FAN_PIN  7
#define FAN_MODE OUTPUT
#define LED3_PIN  13
#define LED3_MODE OUTPUT
struct control *add_tcpsocket_to_ctrl_list(struct control *phead);
#endif