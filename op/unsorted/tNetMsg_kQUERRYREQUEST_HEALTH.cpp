#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: three four-byte fields, as the map at 0x00840b0c lists them; names and types unknown.
struct tNetMsg_kQUERRYREQUEST_HEALTH: public tNetMsg
{
	// HYPOTHESIS: the symbol table calls 0x00443e9e this class's destructor, but it takes three
	// arguments and queues a message of this class with command 0x5c or 0x5d.
	void fn_00443e9e(int a, int b, bool e);
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
	int field_0xc;
};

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
