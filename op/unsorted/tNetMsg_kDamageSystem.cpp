#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two four-byte fields, as the map at 0x00840a9c has room for; names and types unknown.
struct tNetMsg_kDamageSystem: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
};

// FUNCTION: STARFLEETOP 0x00442eaf
const tNetMsg::tMapItem *tNetMsg_kDamageSystem::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kDamageSystem, field_0x4),
		MAKE_NMMI(tNetMsg_kDamageSystem, field_0x8),
		{	0, 0	}	// Terminator
	};
	return(map);
}
