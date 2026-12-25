#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE.h"
// The class is in that header; empty lines keep the line numbers.











// FUNCTION: STARFLEETOP 0x00443f00
void tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::fn_00443f00(int a, int b)
{
	tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE msg;

	msg.field_0x8 = b;
	msg.field_0x4 = a;
	msg.field_0xc = field_0x4;
	gNetControl.mQueueMsg(&msg, 0x5e, gNetControl.fn_004324ab(), -1, -1.0);
}

// FUNCTION: STARFLEETOP 0x00443f4c
const tNetMsg::tMapItem *tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE, field_0x4),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE, field_0x8),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE, field_0xc),
		{	0, 0	}	// Terminator
	};
	return(map);
}
