#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"

#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH.h"











// FUNCTION: STARFLEETOP 0x00443e9e
void tNetMsg_kQUERRYREQUEST_HEALTH::fn_00443e9e(int a, int b, bool e)
{
	tNetMsg_kQUERRYREQUEST_HEALTH msg;

	msg.field_0x8 = b;
	msg.field_0x4 = a;
	msg.field_0xc = field_0x4;
	if (e)
		gNetControl.mQueueMsg(&msg, 0x5d, gNetControl.fn_004324ab(), -1, -1.0);
	else
		gNetControl.mQueueMsg(&msg, 0x5c, gNetControl.fn_004324ab(), -1, -1.0);
}

// FUNCTION: STARFLEETOP 0x00443efa
const tNetMsg::tMapItem *tNetMsg_kQUERRYREQUEST_HEALTH::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_HEALTH, field_0x4),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_HEALTH, field_0x8),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_HEALTH, field_0xc),
		{	0, 0	}	// Terminator
	};
	return(map);
}
