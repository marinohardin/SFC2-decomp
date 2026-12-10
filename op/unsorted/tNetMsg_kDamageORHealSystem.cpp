#include "Source/network/NetMsgClass.h"

// HYPOTHESIS: two four-byte fields, from the 12 bytes the map at 0x00840ad4 has before the next data; names and types unknown.
struct tNetMsg_kDamageORHealSystem: public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;
	int field_0x4;
	int field_0x8;
};

// FUNCTION: STARFLEETOP 0x00442f22
const tNetMsg::tMapItem *tNetMsg_kDamageORHealSystem::mGetMap(void) const
{
	static tNetMsg::tMapItem map[] =
	{
		MAKE_NMMI(tNetMsg_kDamageORHealSystem, field_0x4),
		MAKE_NMMI(tNetMsg_kDamageORHealSystem, field_0x8),
		{	0, 0	}	// Terminator
	};
	return(map);
}
