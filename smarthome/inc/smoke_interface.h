#ifndef ___SMOKE_INTERFACE_H___
#define ___SMOKE_INTERFACE_H___
#include "control.h"
#define SMOKE_PIN  6
#define SMOKE_MODE INPUT
#define FIRE_PIN  10
#define FIRE_MODE INPUT
struct control *add_smoke_to_ctrl_list(struct control *phead);
#endif