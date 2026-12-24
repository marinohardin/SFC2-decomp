//	tNetMsg_kQUERRYREQUEST_HEALTH.h: tNetMsg_kQUERRYREQUEST_HEALTH, a network message.
// Evidence:  class (original file unknown)

#ifndef tNetMsg_kQUERRYREQUEST_HEALTH_h
#define tNetMsg_kQUERRYREQUEST_HEALTH_h 1

#include "Source/network/NetMsgClass.h"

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

#endif	// tNetMsg_kQUERRYREQUEST_HEALTH_h
