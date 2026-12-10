#include "Source/network/NetMsgClass.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: three four-byte fields, as the map at 0x00840b58 lists them; names and types unknown.
struct tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE: public tNetMsg
{
	// HYPOTHESIS: the symbol table calls 0x00443f00 this class's destructor, but it queues a
	// message of this class.
	void fn_00443f00(int a, int b);
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
	int field_0xc;
};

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
