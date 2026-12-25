//	tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE.h: tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE, a network message.

#ifndef tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE_h
#define tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE_h 1

#include "Source/network/NetMsgClass.h"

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

#endif	// tNetMsg_kQUERRYREQUEST_HEALTH_PERCENTAGE_h
