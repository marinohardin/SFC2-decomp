#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"

#include "unsorted/tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT.h"
// The class is in that header; empty lines keep the line numbers.












// FUNCTION: STARFLEETOP 0x00442acd
void tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT::fn_00442acd(int a, int b, int c, int d, bool e)
{
	tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT msg;

	msg.field_0x4 = a;
	msg.field_0x8 = b;
	msg.field_0xc = c;
	msg.field_0x10 = field_0x4;
	msg.field_0x14 = d;
	if (e)
		gNetControl.mQueueMsg(&msg, 0x69, gNetControl.fn_004324ab(), -1, -1.0);
	else
		gNetControl.mQueueMsg(&msg, 0x68, gNetControl.fn_004324ab(), -1, -1.0);
}

// FUNCTION: STARFLEETOP 0x00442b35
const tNetMsg::tMapItem *tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT, field_0x4),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT, field_0x8),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT, field_0xc),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT, field_0x10),
		MAKE_NMMI(tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT, field_0x14),
		{	0, 0	}	// Terminator
	};
	return(map);
}
