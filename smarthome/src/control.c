#include "control.h"
//头插法
struct control *add_interface_to_ctrl_list(struct control *phead, struct control *control_interface)
{
	struct control *pcontrol;
	if(NULL == phead){
		pcontrol = control_interface;
		return pcontrol;
	}else{
		control_interface->next = phead;
		phead = control_interface;
		return phead;
	}
}
