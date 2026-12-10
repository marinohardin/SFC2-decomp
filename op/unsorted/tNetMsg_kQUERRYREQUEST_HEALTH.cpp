#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: three four-byte fields, as the map at 0x00840b0c lists them; names and types unknown.
struct tNetMsg_kQUERRYREQUEST_HEALTH: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
	int field_0xc;
};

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
