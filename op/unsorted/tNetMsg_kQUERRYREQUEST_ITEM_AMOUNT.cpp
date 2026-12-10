#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: five four-byte fields, as the map at 0x0084094c lists them; names and types unknown.
struct tNetMsg_kQUERRYREQUEST_ITEM_AMOUNT: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
	int field_0xc;
	int field_0x10;
	int field_0x14;
};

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
