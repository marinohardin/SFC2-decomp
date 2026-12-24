//	tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT.h: tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT, a network message.
// Evidence:  class (its map at 0x0084094c; original file unknown)

#ifndef tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT_h
#define tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT_h 1

#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: five four-byte fields, as the map at 0x0084094c lists them; names and types unknown.
struct tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT: public tNetMsg
{
	// HYPOTHESIS: the symbol table calls 0x00442acd this class's destructor, but it takes five
	// arguments and queues a message of this class with command 0x68 or 0x69.
	void fn_00442acd(int a, int b, int c, int d, bool e);
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	int field_0x10;
	int field_0x14;
};

#endif	// tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT_h
